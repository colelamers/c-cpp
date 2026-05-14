#pragma once

extern "C" {
// todo;
// Because of the use of the WINDOW type. I wonder if I could just make
// a struct that uses that so I can totally abstract it?
#include <curses.h>
}

#include <memory>

#include "parts.hpp"
#include "log.hpp"

namespace tcash_core {
// bug; there is is an issue where when there is no data/nothing renders,
// if you hit enter on an empty state, it throws a segfault! that will
//  obviously need to be addressed later because you need to make new
// transactions on an empty list.
class Window {
public:
    Window(const uint8_t& flags);
    Window(const uint8_t& flags, parts::ColumnRow&);
    void NcursesDefaults(const uint8_t& flags);
    void NavigationSystem();
    bool QuitKeyCheck();
    // Since this is wgetch() related, we need to access it for the window
    void set_input_key();
    //virtual ~Window() = default;
    static helper::Log& LOG__; // todo delete?
    std::unique_ptr<::WINDOW, parts::WindowDeleter>& current_window();
    void set_current_window(std::unique_ptr<::WINDOW, parts::WindowDeleter>);
    void DestroyWindow();
    void EnsureSelectionVisible();
    int view_start();
    int selected_index();
    int visible_rows();
    int top();
    int renderable_rows();
    int input_key();
    void set_view_start(const int);
    void set_input_key(const int);
    void set_visible_rows(const int);
    void set_selected_index(const int);
    void set_renderable_rows(const int );
    parts::ColumnRow& dimensions();
    parts::CursorCoordinates& coordinates();
private:
    void PageUpKey();
    void PageDownKey();
    void UpKey();
    void DownKey();
    // void set_top(const int); i don't think this is necessary since top
    //                          is a hardcoded value for this app
    std::unique_ptr<::WINDOW, parts::WindowDeleter> current_window_;
    // transaction render loop starting index. 0 BASED!
    int view_start_ = 0;
    // actively highlighted location
    int selected_index_ = 0;
    // Top border and headers
    const static int top_ = 3; // 3 as default for application?
    // number of datarows between borders, headers, etc.
    int visible_rows_ = 0;
    // total number of transactions
    int renderable_rows_ = 0;
    int input_key_;

    parts::ColumnRow dimensions_;
    parts::CursorCoordinates coordinates_;
    void set_dimensions(parts::ColumnRow& dims);
    void set_cursor_coordinates(parts::CursorCoordinates& coords);
};
}
