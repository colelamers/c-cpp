#include "window.hpp" 

#include "log.hpp"
#include "ncurses.hpp"

namespace tcash_core {
helper::Log& Window::LOG__ = helper::Log::instance();

// Set full screen window
Window::Window(const uint8_t& flags) {
    // Setup curses
    NcursesDefaults(flags);
    ncurses::_getmaxyx_(ncurses::stdscr(), dimensions().rows,
        dimensions().columns);
}

// Set a predefined sized window
Window::Window(const uint8_t& flags, parts::ColumnRow& dimensions) {
    NcursesDefaults(flags);
    set_dimensions(dimensions);
}

void
Window::NcursesDefaults(const uint8_t& flags) {
    // INITSCR MUST BE RUN FIRST BEFORE EVERYTHING ELSE!
    // NOTE: SET TOP FIRST! Because you need to subtract it when you set the
    // visible rows in any class that uses it later.
    ncurses::initscr();
    ncurses::cbreak();
    ncurses::curs_set((flags & parts::kCursor) ? 1 : 0);
    if (flags & parts::kEcho) {
        ncurses::echo();
    }
    else {
        ncurses::noecho();
    }
}

void
Window::DestroyWindow() {
    ncurses::noecho();
    ncurses::curs_set(0);
    ncurses::werase(current_window().get());
    ncurses::wrefresh(current_window().get());
    ncurses::endwin();
}

void
Window::EnsureSelectionVisible() {
    // This decrements the view_start_ by 1 once we go beyond the
    // visible_rows_ "upward" (subtractive).
    // Since the selected_index_ gets decremented immediately before this,
    // we know it will also be decremented if it's beyond the threshold.
    if (selected_index() < view_start()) {
        set_view_start(selected_index());
    }
    // This increments the view_start_ by 1 once we go beyond the
    // visibile_rows "downards" (additive). visible_rows_ is changed
    // whenever/if the window size is changed.
    else if (selected_index() >= view_start() + visible_rows()) {
        set_view_start(selected_index() - visible_rows() + 1);
    }
}

void
Window::PageUpKey() {
    // todo; rename
    set_selected_index(selected_index() - visible_rows() - 1);
    if (selected_index() < 0) {
        set_selected_index(0);
    }
}

void
Window::PageDownKey() {
    // todo; rename
    set_selected_index(selected_index() + visible_rows() - 1);
    if (selected_index() >= renderable_rows()) {
        set_selected_index(renderable_rows() - 1);
    }
}

void
Window::UpKey() {
    // todo; rename
    if (selected_index() > 0) {
        set_selected_index(selected_index() - 1);
    }
}

void
Window::DownKey() {
    // todo; rename to keydown...
    if (selected_index() < renderable_rows() - 1) {
        set_selected_index(selected_index() + 1);
    }
}

void
Window::NavigationSystem() {
    switch (input_key()) {
        case ncurses::_KEY_UP_:
            UpKey();
            break;
        case ncurses::_KEY_DOWN_:
            DownKey();
            break;
        case ncurses::_KEY_PPAGE_:
            PageUpKey();
            break;
        case ncurses::_KEY_NPAGE_:
            PageDownKey();
            break;
        /* todo;
        case ncurses::_KEY_RIGHT_:
            PageRightKey();
            break;
        case ncurses::_KEY_LEFT_:
            PageLeftKey();
            break;
        */
        case ncurses::_KEY_HOME_: // home key
            // todo; go left?
            break;
        case ncurses::_KEY_END_: // end key
            // todo; go right
            break;
        // todo; add sorting functions from keys?
        }
    EnsureSelectionVisible();
}

bool
Window::QuitKeyCheck() {
        // todo; don't use f1 for quit
    return input_key() == ncurses::_KEY_F_(1);
}

void
Window::set_input_key() {
    // We use wgetch because:
    // getch() == wgetch(stdscr)
    //
    // If you are trying to operate a newly made window, getch() will
    // override the screen with wgetch(stdscr) until you finish that call
    // as stdscr takes precedence and will block.
    input_key_ = ncurses::wgetch(current_window().get());
}

int
Window::view_start() {
    return view_start_;
}

int
Window::selected_index(){
    return selected_index_;
}

int
Window::visible_rows() {
    return visible_rows_;
}

int
Window::top()
{
    return top_;
}

int
Window::renderable_rows() {
    return renderable_rows_;
}

int
Window::input_key() {
    return input_key_;
}

void
Window::set_view_start(const int num) {
    view_start_ = num;
}

void
Window::set_selected_index(const int num) {
    selected_index_ = num;
}

void
Window::set_visible_rows(const int num) {
    visible_rows_ = num;
}

void
Window::set_renderable_rows(const int num) {
    renderable_rows_ = num;
}

std::unique_ptr<WINDOW, parts::WindowDeleter>&
Window::current_window() {
    return current_window_;
}

void
Window::set_current_window(std::unique_ptr<WINDOW,
    parts::WindowDeleter> c_win) {
    current_window_ = std::move(c_win);
}

void
Window::set_dimensions(parts::ColumnRow& dims){
    dimensions_ = dims;
}

void
Window::set_cursor_coordinates(parts::CursorCoordinates& coords){
    coordinates_ = coords;
}

parts::ColumnRow&
Window::dimensions() {
    return dimensions_;
}

parts::CursorCoordinates&
Window::coordinates() {
    return coordinates_;
}
}
