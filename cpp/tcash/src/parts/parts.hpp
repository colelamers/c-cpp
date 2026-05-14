#pragma once

#include "parts.hpp"

extern "C" {
// For the WindowDeleter. IMO that should get moved to ncurses
#include <curses.h>
}

#include <string>
#include "ncurses.hpp"

// todo; this namespace, file, and folder can all use a namechange
namespace tcash_core::parts {
struct Transaction {
    std::string date;
    std::string uuid;
    int64_t credit;
    int64_t debit;
    std::string sibling_account_uuid;
    std::string transfer;
    std::string memo;
    bool reconciled;
};

struct Account {
    std::string uuid;
    std::string description;
    std::string type;
    std::string path; // "_" underscore separated groups
    bool placeholder;
    bool hidden;
};

enum class AccountTypes {
    kBank = 0,
    kLiability,
    kAsset,
    kShare,
    kExpense,
    kCash,
    kEquity,
    kUNCATEGORIZED
};

enum class HeaderIndexes {
    kDate = 0,
    kMemo,
    kTransfer,
    kReconciled,
    kDebit,
    kCredit,
    kERROR_INDEX
};

enum class ProcessType {
    kString,
    kBoolYesNo,
    kMoney,
};

struct HeaderColumnMeta {
    int y = 0; // row
    int x = 0; // column
    HeaderIndexes index = HeaderIndexes::kERROR_INDEX;
    std::string title = "";
    ProcessType process = ProcessType::kString;
};

struct EditColumnHeaders {
    const std::string field = "FIELD";
    const std::string value = "VALUE";
};

struct Viewport {
    int top = 0;
    int visible_rows = 0;
};

struct ColumnRow {
    // todo; make class constructor and only getters?
    int rows = 0;    // "height", top to bottom
    int columns = 0; // "width",  left to right
};

struct CursorCoordinates {
    int y = 0;
    int x = 0;
};

enum AppFlags : uint8_t {
    kCursor     = 0x01, // 0000 0001, 001
    kEcho       = 0x02, // 0000 0010, 002
    kBorder     = 0x04, // 0000 0100, 004
    kResizeable = 0x08, // 0000 1000, 008
    kColor      = 0x10, // 0001 0000, 016
    kMouse      = 0x20, // 0010 0000, 032
    kFullScr    = 0x40, // 0100 0000, 064
    kLogging    = 0x80  // 1000 0000, 128
};

// todo; move to ncurses file?
struct WindowDeleter {
    void operator()(WINDOW* w) const noexcept {
        if (w) {
            ncurses::delwin(w);
        }
    }
};

// Can be used for headers, sideheaders, or simply cells of both
struct CellNcurses {
    int y = 0;
    int x = 0;
    std::string value = "";
    std::string formatter = "";
};
}
