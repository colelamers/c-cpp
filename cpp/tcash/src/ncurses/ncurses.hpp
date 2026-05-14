#pragma once

extern "C" {
#include <curses.h>
}

#include <cstdarg>
/**
* This is a ncurses bindings library of all the functions I use in ncurses. It
* helps me know what library is calling my code. I am keeping function names
* the same as ncurses for consistency so that it is safe to assume there is
* no custom implementation.
*
* NOTE: Macros are called the same but with a leading and trailing "_" to
* not conflict with the private naming convention but make it explicit that
* they are unique.
* Ex: mvwhline -> _mvwhline_
*     A_BOLD   -> _A_BOLD_
*/
namespace ncurses {
// Compile time constants
constexpr ::chtype _A_REVERSE_ = A_REVERSE;
constexpr ::chtype _A_BOLD_ = A_BOLD;
constexpr ::chtype _A_UNDERLINE_ = A_UNDERLINE;
constexpr ::chtype _TRUE_ = TRUE;
constexpr ::chtype _KEY_UP_ = KEY_UP; // up
constexpr ::chtype _KEY_DOWN_ = KEY_DOWN; // down
constexpr ::chtype _KEY_PPAGE_ = KEY_PPAGE; // page up
constexpr ::chtype _KEY_NPAGE_ = KEY_NPAGE; // page down
constexpr ::chtype _KEY_HOME_ = KEY_HOME; // home
constexpr ::chtype _KEY_END_ = KEY_END; // end
constexpr ::chtype _KEY_DC_ = KEY_DC; // delete
constexpr ::chtype _KEY_IC_ = KEY_IC; // insert

template<typename... Args>
int mvwprintw(::WINDOW* w, int y, int x, const char* fmt, Args... args) {
    return ::mvwprintw(w, y, x, fmt, args...);
}

inline int mvwprintw(::WINDOW* w, int y, int x, const char* s) {
    return ::mvwprintw(w, y, x, "%s", s);
}

inline void noecho() {
    ::noecho();
}

inline void echo() {
    ::echo();
}

inline int delwin(::WINDOW* w) {
    return ::delwin(w);
}

inline void endwin() {
    ::endwin();
}

inline void initscr() {
    ::initscr();
}

inline void cbreak() {
    ::cbreak();
}

inline void curs_set(int one_or_zero) {
    ::curs_set(one_or_zero);
}

inline int wrefresh(::WINDOW* win) {
    return ::wrefresh(win);
}

inline int werase(::WINDOW* win) {
    return ::werase(win);
}

inline int wgetch(::WINDOW* win) {
    return ::wgetch(win);
}

inline int keypad(::WINDOW* win, ::chtype a) {
    return ::keypad(win, a);
}

inline int box(::WINDOW* win, ::chtype a, ::chtype b) {
    return ::box(win, a, b);
}

inline ::WINDOW* stdscr() {
    return ::stdscr;
}

inline ::WINDOW* newwin(int y, int x, int cursor_y, int cursor_x) {
    return ::newwin(y, x, cursor_y, cursor_x);
}

inline void _wattron_(::WINDOW* win, ::chtype attr) {
    ::wattron(win, attr);
}

inline void _wattroff_(::WINDOW* win, ::chtype attr) {
    ::wattroff(win, attr);
}

inline int _KEY_F_(int n) {
    return KEY_F(n);  // let macro expand here
}

inline void _mvwgetnstr_(::WINDOW* win, int y, int x, char* c, int n) {
    #ifdef mvwgetnstr
    #undef mvwgetnstr
        ::mvwgetnstr(win, y, x, c, n);
    #endif
}

inline void _mvwhline_(::WINDOW* win, int y, int x, ::chtype c, int n) {
    #ifdef mvwhline
    #undef mvwhline
        ::mvwhline(win, y, x, c, n);
    #endif
}

inline void _getmaxyx_(::WINDOW* win, int& y, int& x) {
    getmaxyx(win, y, x);
}

inline int getmaxx(::WINDOW* win) {
    return getmaxx(win);
}

inline int getmaxy(::WINDOW* win) {
    return getmaxy(win);
}
}
