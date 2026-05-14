#pragma once

#include "edit_account.hpp"

#include "window.hpp"
#include "parts.hpp"

// todo; needs a refactor according to style guides, private/protected
namespace tcash_core {
class EditAccount {
public:
    EditAccount(parts::ColumnRow& parent_dims);
    ~EditAccount();
    void RenderTransaction(parts::Transaction& tran);
    void KeyPressed(parts::Transaction& tran);
    void DrawTransactionRow(int row, int col, const parts::Transaction& t);
    Window& win();
    void CheckWinSizeChange();
private:
    void set_win(Window& window);
    Window win_;
    parts::EditColumnHeaders field_names_;
};
}
