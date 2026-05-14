 #pragma once

#include <string>



namespace sqlite::type {
    struct SqliteColumn {
        SqliteColumn() = default;
        virtual ~SqliteColumn();
    };

    class Blob : SqliteColumn {
        Blob() {}
    };
}
