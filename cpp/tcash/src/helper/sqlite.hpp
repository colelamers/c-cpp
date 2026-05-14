#pragma once

#include <memory>
#include <string>
#include <vector>

extern "C" {
#include "sqlite3.h"
}

namespace sqlite {

// ============================
// CONSTANTS
// ============================

constexpr int _SQLITE_OK_ = SQLITE_OK;
constexpr int _SQLITE_ROW_ = SQLITE_ROW;
constexpr int _SQLITE_DONE_ = SQLITE_DONE;
constexpr int _SQLITE_INTEGER_ = SQLITE_INTEGER;
constexpr int _SQLITE_FLOAT_ = SQLITE_FLOAT; // ALSO REAL
constexpr int _SQLITE_TEXT_ = SQLITE_TEXT;
constexpr int _SQLITE_BLOB_ = SQLITE_BLOB;
constexpr int _SQLITE_NULL_ = SQLITE_NULL;

// ============================
// CUSTOM DELETERS
// ============================
// NOTE: POINTERS ARE VALID HERE BECAUSE WE'RE MAKING THE C WRAPPER
struct SqliteDeleter {
    void operator()(sqlite3* p) {
        if (p != nullptr) {
            ::sqlite3_close(p);
        }
    }
};

struct StmtDeleter {
    void operator()(sqlite3_stmt* p) {
        if (p != nullptr) {
            ::sqlite3_finalize(p);
        }
    }
};

// ============================
// CONVERSIONS
// ============================

inline std::string
SafeString(const char* ptr) {
    if (ptr != nullptr) {
        return std::string(ptr);
    }
    else
    {
        return std::string();
    }
}

// Safe wrapper for SQLite BLOB values
class SqliteBlob {
private:
    std::vector<uint8_t> blob_;
public:
    SqliteBlob(std::shared_ptr<::sqlite3_stmt>& stmt, int col) {
        const void* blobPtr = ::sqlite3_column_blob(stmt.get(), col);
        int size = ::sqlite3_column_bytes(stmt.get(), col);

        if (blobPtr != nullptr && size > 0) {
            const uint8_t* bytes = reinterpret_cast<const uint8_t*>(blobPtr);
            blob_.assign(bytes, bytes + size);
        }
        else {
            blob_.clear();
        }
    }

    int
    Size() const {
        return static_cast<int>(blob_.size());
    }

    const std::vector<uint8_t>&
    blob() const {
        return this->blob_;
    }
};

// ============================
// FREE-FLOATING WRAPPER FUNCTIONS
// ============================
inline int
sqlite3_column_bytes(std::shared_ptr<::sqlite3_stmt>& stmt, int col) {
    return ::sqlite3_column_bytes(stmt.get(), col);
}

inline int
sqlite3_open(const std::string& filename, std::shared_ptr<sqlite3>& db) {
    ::sqlite3* rawDb = nullptr;
    int rc = ::sqlite3_open(filename.c_str(), &rawDb);

    if (rc == SQLITE_OK) {
        db = std::shared_ptr<sqlite3>(rawDb, SqliteDeleter());
    }

    return rc;
}

inline int
sqlite3_close(std::shared_ptr<sqlite3>& db) {
    if (db != nullptr) {
        db.reset();
    }

    return SQLITE_OK;
}

inline int
sqlite3_prepare_v2(std::shared_ptr<sqlite3> db, const std::string& sql, std::shared_ptr<sqlite3_stmt>& stmt) {
    ::sqlite3_stmt* rawStmt = nullptr;
    int rc = ::sqlite3_prepare_v2(db.get(), sql.c_str(), -1, &rawStmt, nullptr);

    if (rc == SQLITE_OK) {
        stmt = std::shared_ptr<::sqlite3_stmt>(rawStmt, StmtDeleter());
    }

    return rc;
}

inline int
sqlite3_step(std::shared_ptr<::sqlite3_stmt>& stmt) {
    return ::sqlite3_step(stmt.get());
}

inline int
sqlite3_reset(std::shared_ptr<::sqlite3_stmt>& stmt) {
    return ::sqlite3_reset(stmt.get());
}

inline int
sqlite3_finalize(std::shared_ptr<::sqlite3_stmt>& stmt) {
    return ::sqlite3_finalize(stmt.get());
}

inline int
sqlite3_clear_bindings(std::shared_ptr<::sqlite3_stmt> stmt) {
    return ::sqlite3_clear_bindings(stmt.get());
}
// ============================
// BINDING FUNCTIONS
// ============================
inline int
sqlite3_bind_parameter_index(std::shared_ptr<::sqlite3_stmt>& stmt, const std::string& paramName) {
    return ::sqlite3_bind_parameter_index(stmt.get(), paramName.c_str());
}

inline int
sqlite3_bind_text(std::shared_ptr<::sqlite3_stmt>& stmt, int idx, const std::string& value) {
    if (idx > 0) {
        return ::sqlite3_bind_text(stmt.get(), idx, value.c_str(), -1, SQLITE_TRANSIENT);
    }
    else {
        return SQLITE_ERROR;
    }
}

inline int
sqlite3_bind_int(std::shared_ptr<::sqlite3_stmt>& stmt, int idx, int value) {
    if (idx > 0) {
        return ::sqlite3_bind_int(stmt.get(), idx, value);
    }
    else {
        return SQLITE_ERROR;
    }
}

inline int
sqlite3_bind_int64(std::shared_ptr<::sqlite3_stmt>& stmt, int idx, ::sqlite3_int64 value) {
    if (idx > 0) {
        return ::sqlite3_bind_int64(stmt.get(), idx, value);
    }
    else {
        return SQLITE_ERROR;
    }
}

inline int
sqlite3_bind_double(std::shared_ptr<::sqlite3_stmt>& stmt, int idx, double value) {
    if (idx > 0) {
        return ::sqlite3_bind_double(stmt.get(), idx, value);
    }
    else {
        return SQLITE_ERROR;
    }
}

inline int
sqlite3_bind_blob(std::shared_ptr<::sqlite3_stmt>& stmt, int idx, const void* data, int nBytes) {
    if (idx > 0) {
        return ::sqlite3_bind_blob(stmt.get(), idx, data, nBytes, SQLITE_TRANSIENT);
    }
    else {
        return SQLITE_ERROR;
    }
}

inline int
sqlite3_bind_null(std::shared_ptr<::sqlite3_stmt>& stmt, int idx) {
    if (idx > 0) {
        return ::sqlite3_bind_null(stmt.get(), idx);
    }
    else {
        return SQLITE_ERROR;
    }
}
// ============================
// COLUMN ACCESS
// ============================

inline int
sqlite3_column_count(std::shared_ptr<::sqlite3_stmt> stmt) {
    return ::sqlite3_column_count(stmt.get());
}

inline std::string
sqlite3_column_name(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return SafeString(::sqlite3_column_name(stmt.get(), col));
}

inline std::string
sqlite3_column_decltype(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return SafeString(::sqlite3_column_decltype(stmt.get(), col));
}

inline int
sqlite3_column_type(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return ::sqlite3_column_type(stmt.get(), col);
}

inline int
sqlite3_column_int(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return ::sqlite3_column_int(stmt.get(), col);
}

inline int64_t
sqlite3_column_int64(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return ::sqlite3_column_int64(stmt.get(), col);
}

inline double
sqlite3_column_double(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return ::sqlite3_column_double(stmt.get(), col);
}

inline std::string
sqlite3_column_text(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    return SafeString(
        reinterpret_cast<const char*>(::sqlite3_column_text(stmt.get(), col)));
}

inline SqliteBlob
sqlite3_column_blob_obj(std::shared_ptr<::sqlite3_stmt> stmt, int col) {
    SqliteBlob blob{stmt, col};
    return blob;
}


// ============================
// EXECUTE SIMPLE SQL
// ============================

inline int sqlite3_exec(std::shared_ptr<sqlite3> db, const std::string& sql) {
    return ::sqlite3_exec(db.get(), sql.c_str(), nullptr, nullptr, nullptr);
}

}
