#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../src/helper/sqliteinterface.hpp"
#include "../src/helper/serial.hpp"
#include <string>
#include <vector>

TEST_CASE("Create table and insert data") {
    sqlite::interface::SqliteInterface& db = sqlite::interface::SqliteInterface::Instance("test.db");
    db.AppendQuery("DROP TABLE IF EXISTS users;");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // CREATE TABLE
    db.AppendQuery("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER, gravity FLOAT, weight REAL, data BLOB);");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // INSERT row
    db.AddParam(":name", "Alice");
    db.AddParam(":age", "30");
    db.AddParam(":gravity", "9.8");
    db.AddParam(":weight", "72.123456");
    db.AddParam(":data", std::string("blobdata"));
    db.AppendQuery("INSERT INTO users (name, age, gravity, weight, data) VALUES (:name, :age, :gravity, :weight, :data);");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    db.AppendQuery("SELECT id, name, age, gravity, weight, data FROM users;");
    db.ExecuteQuery();

    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);
    CHECK(db.query_response().columns().size() == 6);
    auto& table = db.query_response().table();
    CHECK(table.size() > 0);
    CHECK(helper::serial::Deserialize<int64_t>(table[0]["id"]) == 1);
    CHECK(helper::serial::Deserialize<std::string>(table[0]["name"]) == "Alice");
    CHECK(helper::serial::Deserialize<int64_t>(table[0]["age"]) == 30);
    CHECK(helper::serial::Deserialize<double>(table[0]["gravity"]) == doctest::Approx(9.8));
    CHECK(helper::serial::Deserialize<double>(table[0]["weight"]) == doctest::Approx(72.123456));
    auto k = db.query_response().table().rows()[0]["data"];
    CHECK(!db.query_response().table()[0]["data"].empty());
}

TEST_CASE("Full CRUD operations") {
    sqlite::interface::SqliteInterface& db = sqlite::interface::SqliteInterface::Instance("test_full_crud.db");

    // Ensure clean start
    db.AppendQuery("DROP TABLE IF EXISTS users;");
    db.ExecuteQuery();
    REQUIRE(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // CREATE TABLE
    db.AppendQuery(R"(
        CREATE TABLE users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT,
            age INTEGER,
            gravity FLOAT,
            weight REAL,
            data BLOB
        );
    )");
    db.ExecuteQuery();
    REQUIRE(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // INSERT rows
    struct TestUser { std::string name; int age; double gravity; double weight; std::string data; };
    TestUser users[] = {
        {"Alice", 30, 9.8, 72.1, "blobA"},
        {"Bob", 25, 9.7, 68.5, "blobB"},
        {"Charlie", 40, 9.6, 80.2, "blobC"}
    };

    for (auto& u : users) {
        db.AddParam(":name", u.name);
        db.AddParam(":age", std::to_string(u.age));
        db.AddParam(":gravity", std::to_string(u.gravity));
        db.AddParam(":weight", std::to_string(u.weight));
        db.AddParam(":data", u.data);
        db.AppendQuery("INSERT INTO users (name, age, gravity, weight, data) VALUES (:name, :age, :gravity, :weight, :data);");
        db.ExecuteQuery();
        CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);
    }

    auto& table = db.query_response().table();
    // SELECT all
    db.AppendQuery("SELECT id, name, age, gravity, weight, data FROM users;");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);
    CHECK(table.size() == 6);

    // UPDATE a row
    db.AddParam(":new_age", "35");
    db.AddParam(":name", "Alice");
    db.AppendQuery("UPDATE users SET age = :new_age WHERE name = :name;");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // VERIFY UPDATE
    db.AppendQuery("SELECT age FROM users WHERE name = 'Alice';");
    db.ExecuteQuery();
    CHECK(helper::serial::Deserialize<int64_t>(table[0]["age"]) == 35);

    // DELETE a row
    db.AddParam(":name", "Bob");
    db.AppendQuery("DELETE FROM users WHERE name = :name;");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // VERIFY DELETE
    db.AppendQuery("SELECT COUNT(*) AS count FROM users;");
    db.ExecuteQuery();
    CHECK(helper::serial::Deserialize<int64_t>(table[0]["count"]) == 4);

    // ALTER TABLE: add column
    db.AppendQuery("ALTER TABLE users ADD COLUMN nickname TEXT;");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    // TRUNCATE / RESET ID
    db.AppendQuery("DELETE FROM users;");
    db.ExecuteQuery();
    // Reset IDENT and AUTOINCREMENT
    db.AppendQuery("DELETE FROM sqlite_sequence WHERE name='users';");
    db.ExecuteQuery();
    CHECK(db.query_response().result() == sqlite::interface::QueryResult::kSUCCESS);

    db.AppendQuery("SELECT COUNT(*) AS count FROM users;");
    db.ExecuteQuery();
    CHECK(helper::serial::Deserialize<int64_t>(table[0]["count"]) == 0);
}
