#include "edit_account.hpp"

#include <memory>
#include <vector>

#include "strex.hpp"
#include "window.hpp"
#include "parts.hpp"
#include "account_column_headers.hpp"
#include "ncurses.hpp"
#include "pugixml.hpp"

#include "edit_account.hpp"
#include "uuid.hpp"
#include "xml.hpp"
#include "pugixml.hpp"

namespace tcash_core {
EditAccount::EditAccount(parts::ColumnRow& parent_dims) :
    win_(parts::kCursor, parent_dims)
{
        // todo; hardcoded values bad?
    win().current_window().reset(
        ncurses::newwin(10, win().dimensions().columns - 4,
            win().dimensions().rows - 12, 2));
    ncurses::keypad(win().current_window().get(), ncurses::_TRUE_);
    win().set_visible_rows(win().dimensions().rows - win().top() - 1);
    win().set_renderable_rows(
        parts::AccountColumnHeaders::GetHeaderStrings().size());
    ncurses::box(win().current_window().get(), 0, 0);
}

EditAccount::~EditAccount() {
    win().DestroyWindow();
}

void
EditAccount::CheckWinSizeChange() {
    // bug; when resizing window, this does not move
    int y, x;
    ncurses::_getmaxyx_(ncurses::stdscr(), y, x);

    // If max y val of window size detected, reset dimensions
    if (y != win().dimensions().rows) {
        win().dimensions().rows = y;
        win().dimensions().columns = x;
        // dim.row - 2 + top + 1
        win().set_visible_rows(win().dimensions().rows - win().top() - 1);
        win().EnsureSelectionVisible();
    }
}

void
EditAccount::KeyPressed(parts::Transaction& tran) {
    if (win().input_key() == '\n') {
        ncurses::curs_set(1);
        ncurses::echo();
        std::unique_ptr<char[]> buffer = std::make_unique<char[]>(128);
        // Clear line from selected index text start point to end
        // todo; hardcoded values?
        ncurses::_mvwhline_(win().current_window().get(),
            win().selected_index() + 3, 18, ' ', 64);
        ncurses::_mvwgetnstr_(win().current_window().get(),
            win().selected_index() + 3, 18, buffer.get(), 64);
        parts::HeaderIndexes header_enum = static_cast<parts::HeaderIndexes>(
            win().selected_index());
        parts::AccountColumnHeaders::SetTransactionField(
            tran, header_enum, buffer);
        ncurses::noecho();
        ncurses::curs_set(0);
    }
}

void
EditAccount::RenderTransaction(parts::Transaction& tran) {
    ncurses::werase(win().current_window().get());
    ncurses::box(win().current_window().get(), 0, 0);
    // todo; hardcoded values
    ncurses::mvwprintw(win().current_window().get(), 1, 4, "FIELD");
    ncurses::mvwprintw(win().current_window().get(), 1, 18, "VALUE");

    const auto& headers = parts::AccountColumnHeaders::GetHeaderMeta();

    for (size_t i = 0; i < headers.size(); ++i) {
        const auto& col = headers[i];
        int row = 3 + static_cast<int>(i);
        bool selected = (static_cast<int>(i) == win().selected_index());

        if (selected) {
            ncurses::_wattron_(win().current_window().get(),
                ncurses::_A_REVERSE_);
            ncurses::_mvwhline_(win().current_window().get(),
                row, 1, ' ', win().dimensions().columns - 2);
        }

        ncurses::mvwprintw(win().current_window().get(), row, 4, "%s",
            col.title.c_str());
        std::string value = parts::AccountColumnHeaders::GetTransactionField(
                tran, col.index );
        ncurses::mvwprintw(win().current_window().get(), row, 18, "%s",
            value.c_str());

        if (selected) {
            ncurses::_wattroff_(win().current_window().get(),
                ncurses::_A_REVERSE_);
        }
    }

    ncurses::wrefresh(win().current_window().get());
}

Window&
EditAccount::win() {
    return win_;
}

void

EditAccount::set_win(Window& window) {
    win_ = std::move(window);
}
}
