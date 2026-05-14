#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <sstream>
#include <memory>
#include <bit>
#include <array>

extern "C" {
#include "sqlite3.h"
}
#include "sqlite.hpp"
#include "serial.hpp"

// TODO; file needs some serious cleanup...
//       i don't want to ignore it, but i kinda just wanna get my app
//       config stuff set up and want to stop worrying about config things
//       all the time...

namespace sqlite::interface {

enum class QueryResult {
    kSUCCESS = 0,
    kFAILURE = 1
};

struct Datum {
    std::vector<uint8_t> byte_data;

    std::vector<uint8_t>
    SerializeString(const int64_t& val) {
        std::array<uint8_t, sizeof(int64_t)> bytes =
            std::bit_cast<std::array<uint8_t, sizeof(int64_t)>>(val);
        return { bytes.begin(), bytes.end() };
    }

    std::vector<uint8_t>
    SerializeDouble(const double& val) {
        // this initializes the list to have 1 item with the number 8
        // std::vector<uint8_t> buf{8}; that is why you need parenthesis
        std::vector<uint8_t> buf(8);
        std::memcpy(buf.data(), &val, sizeof(double));
        return buf;
    }

    std::vector<uint8_t>
    SerializeString(const std::string& s) {
        return std::vector<uint8_t>(s.begin(), s.end());
    }

    int64_t
    DeserializeInt(const std::vector<uint8_t>& v) {
        if (v.size() != sizeof(int64_t)) {
            return -1;
        }
        std::array<uint8_t, sizeof(int64_t)> bytes;
        std::copy(v.begin(), v.end(), bytes.begin());
        return std::bit_cast<int64_t>(bytes);
    }

    double
    DeserializeDouble(const std::vector<uint8_t>& serialized_double) {
        double val;
        std::memcpy(&val, serialized_double.data(), sizeof(double));
        return val;
    }

    std::string
    DeserializeString(const std::vector<uint8_t>& serialized_string) {
        return std::string(serialized_string.begin(), serialized_string.end());
    }
};

class Row {
private:
    std::unordered_map<std::string, Datum> row_;
public:
    std::unordered_map<std::string, Datum>&
    row() {
        return this->row_;
    }
};

struct Column {
    std::string Name;
    std::string Type;
    int SqliteIntType;
    int index;
};

class DataTable {
private:
    std::vector<Row> rows_{};
    std::vector<Column> columns_{};
public:
    DataTable() = default;
    std::vector<Column>&
    columns() {
        return this->columns_;
    }

    std::vector<Row>&
    rows() {
        return this->rows_;
    }

    void
    AddColumn(Column& col){
        this->columns().push_back(col);
    }

    void
    AddRow(Row& col){
        this->rows().push_back(col);
    }

};

class QueryResponse {
private:
    QueryResult result_;
    // todo; at some point make this so that it's an object of like DataTable.data_table().olumn or something
    // personally i'd prefer all strings, but the type is baked in as an enum
    // and then you just say like "get" and it pulls the type and gives you the
    // object as it is from sql
    DataTable table_{};
public:
    QueryResponse() = default;

    QueryResult
    result() {
        return this->result_;
    }

    void
    set_result(QueryResult qr) {
        this->result_ = qr;
    }

    DataTable&
    table() {
        return this->table_;
    }

    void
    table(DataTable& dt) {
        this->table_ = dt;
    }

};

class SqliteInterface
{
public:
    // todo; if singleton removed, then you can add setters
    std::string&
    db_path() {
        return this->db_path_;
    }

    QueryResponse&
    query_response() {
        return this->query_response_;
    }

    std::unordered_map<std::string, std::string>&
    active_params() {
        return this->active_params_;
    }

    std::shared_ptr<::sqlite3>
    db() {
        return this->db_;
    }

    // BUG; problem with singleton
    // Instance("a.db");
    // Instance("b.db");  // b.db is ignored
    // so you will need to make this a non-singleton object and call as is
    // if you ever use it not as a single ton. we absolutley do not want the
    // abillity for it to be a singleton and not
    static SqliteInterface&
    Instance(const std::string& path) {
        static SqliteInterface instance{path};
        return instance;
        // todo; so if you remove the returned r-value type, and ditch the
        // singleton, you can do this, otherwise you cannot.
        /*
            if (instance.Open()){
                return instance;
            }
            else {
                return nullptr;
            }
        */
    }

    bool
    Open() {
        int rc = sqlite::sqlite3_open(db_path_, db_);
        if (rc != sqlite::_SQLITE_OK_) {
            query_response().set_result(QueryResult::kFAILURE);
            return false;
        }
        query_response().set_result(QueryResult::kSUCCESS);
        return true;
    }

    void
    AddParam(const std::string& key, const std::string& value) {
        active_params()[key] = value;
    }

    void
    ClearAfterExec() {
        active_params().clear();
        query().clear();
        Open(); // reset
    }

    void
    AppendQuery(const std::string& t_query) {
        this->query_ += t_query;
    }

    const std::string&
    query() const {
        return this->query_;
    }

    void
    set_query_params(std::shared_ptr<::sqlite3_stmt>& stmt) {
        // Bind parameters
        std::unordered_map<std::string, std::string>::iterator i = active_params().begin();
        while (i != active_params().end()) {
            int idx = sqlite::sqlite3_bind_parameter_index(stmt, i->first);
            if (idx > 0) {
                sqlite::sqlite3_bind_text(stmt, idx, i->second);
            }
            i++;
        }
    }

    void
    set_columns(std::shared_ptr<::sqlite3_stmt>& stmt) {
        // Get column info
        int rc;
        int colCount = sqlite::sqlite3_column_count(stmt);
        // Pull first column to actually start getting types
        if ((rc = sqlite::sqlite3_step(stmt)) == sqlite::_SQLITE_ROW_) {
            for (int i = 0; i < colCount; i++) {
                Column colInfo;
                colInfo.Name = sqlite::sqlite3_column_name(stmt, i);
                colInfo.Type = sqlite::sqlite3_column_decltype(stmt, i);
                colInfo.SqliteIntType = sqlite::sqlite3_column_type(stmt, i);
                // Capture index here so only one time
                // you can have an indexing issue
                colInfo.index = i;
                query_response().columns().push_back(colInfo);
            }
        }
        // Reset the column _steps back to the head
        sqlite::sqlite3_reset(stmt);
    }

    void
    set_rows_retrieved_from_query(std::shared_ptr<::sqlite3_stmt>& stmt) {
        // Fetch rows
        int rc;
        while ((rc = sqlite::sqlite3_step(stmt)) == sqlite::_SQLITE_ROW_) {
            std::unordered_map<std::string, std::vector<uint8_t>> row;
            //for (int i = 0; i < results().Columns.size(); i++)P
            for (Column& col : query_response().columns()) {
                switch (col.SqliteIntType) {
                    case sqlite::_SQLITE_INTEGER_: {
                        row[col.Name] = helper::serial::Serialize<int64_t>(
                            sqlite::sqlite3_column_int64(stmt, col.index));
                        break;
                    }
                    case sqlite::_SQLITE_FLOAT_: { // ALSO REAL
                        row[col.Name] = helper::serial::Serialize<double>(
                            sqlite::sqlite3_column_double(stmt, col.index));
                        break;
                    }
                    case sqlite::_SQLITE_TEXT_: {
                        row[col.Name] = helper::serial::Serialize<std::string>(
                            sqlite::sqlite3_column_text(stmt, col.index));
                        break;
                    }
                    case sqlite::_SQLITE_BLOB_: {
                        row[col.Name] = sqlite::SqliteBlob{
                            stmt, col.index}.blob();
                        break;
                    }
                    case sqlite::_SQLITE_NULL_:
                    default: {
                        row[col.Name] = std::vector<uint8_t>{};
                    }
                }
            }

            query_response().data_table().push_back(row);
        }
    }

    void
    ExecuteQuery() {
        query_response().data_table().clear();
        query_response().columns().clear();
        query_response().set_result(QueryResult::kSUCCESS);

        // Perform Query
        std::shared_ptr<::sqlite3_stmt> stmt;
        int rc = sqlite::sqlite3_prepare_v2(db(), query(), stmt);
        if (rc != sqlite::_SQLITE_OK_) {
            query_response().set_result(QueryResult::kFAILURE);
            return;
        }

        // Set object after successful query
        set_query_params(stmt);
        set_columns(stmt);
        set_rows_retrieved_from_query(stmt);

        if (rc != sqlite::_SQLITE_DONE_) {
            query_response().set_result(QueryResult::kFAILURE);
        }

        // Clear memory
        stmt.reset();
        // sqlite::sqlite3_finalize();
        ClearAfterExec();
    }
private:
    std::shared_ptr<::sqlite3> db_;
    std::string db_path_{};
    std::string query_{}; // Initialize to be empty
    std::unordered_map<std::string, std::string> active_params_;
    QueryResponse query_response_;

    SqliteInterface(const std::string& path) : db_path_{path} {
        Open();
    }
    // SqliteInterface() : db_(nullptr) {} // TODO; only okay if you remove singleton
    ~SqliteInterface() {
        if (db_ != nullptr) {
            sqlite::sqlite3_close(db_);
            db_.reset();
        }
    }

    std::string&
    query() {
        return this->query_;
    }
};
}
