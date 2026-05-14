#include "account.hpp"

#include <memory>
#include <vector>

#include "edit_account.hpp"
#include "uuid.hpp"
#include "xml.hpp"
#include "pugixml.hpp"
#include "strex.hpp"
#include "account_column_headers.hpp"
#include "ncurses.hpp"
#include "pugixml.hpp"

namespace tcash_core {
Account::Account(const std::string& fully_qualified_file_path) :
    win_(parts::kCursor | parts::kEcho),
    account_config_file_path_(fully_qualified_file_path)
{
    // We get max of stdscr because we want this pegged to terminal size,
    // not according to the current window size
    win().current_window().reset(
        ncurses::newwin(win().dimensions().rows, win().dimensions().columns,
            win().coordinates().y, win().coordinates().x)
    );
    win().set_visible_rows(win().dimensions().rows - win().top() - 1);
    set_xml_transactions_config(
        std::make_unique<helper::Xml>(account_config_file_path()));
    ncurses::keypad(win().current_window().get(), ncurses::_TRUE_);
    SetXmlConfig();
    RefreshRowItemsXml();
}

Account::~Account() {
    win().DestroyWindow();
}

// This is the refresh set to the list when a delete occurs
void
Account::RefreshRowItemsXml() {
    set_row_items(
        // todo; hardcoded values?
        // todo; do xml::AllByTag("tran"); and then flatten the xml
        // for accounts so they don't have a parent?
        // NOTE: YES the hardcoded vals have to go. serialize
        // what thye should be
        xml_transactions_config()->ChildrenByPath({ "account" }, "tran")
    );
    win().set_renderable_rows(row_items().size());
}

void
Account::EditRowItem() {
    // todo; hardcoded values
    // bug; when the terminal is too small in size, it causes a freeze
    //      because i beleive the code to draw does not have enough space
    //      and you get stuck and cant exit the window
    parts::Transaction txn = ConvertXmlNodeToRowItem(
        row_items()[win().selected_index()]);
    RunEditLoop(txn);
    // todo; is a return, why using as void?
    ConvertRowItemToNode(row_items()[win().selected_index()], txn);
}

void
Account::RunEditLoop(parts::Transaction& tran_item) {
    EditAccount edit(win().dimensions());
    while (true) {
        edit.CheckWinSizeChange();
        edit.RenderTransaction(tran_item);
        edit.win().set_input_key();
        if (edit.win().QuitKeyCheck()) {
            break;
        }
        edit.win().NavigationSystem();
        edit.KeyPressed(tran_item);
    }
}

void
Account::AddRowItem() {
    pugi::xml_node tran_node = xml_transactions_config()->NodeByPath(
        { "account" }).append_child("tran");

    parts::Transaction txn;
    txn.uuid = helper::Uuid::GenerateUuidV4();
    txn.memo = "";
    txn.date = "";
    txn.credit = 0.00;
    txn.debit = 0.00;
    txn.reconciled = "n";
    txn.transfer = "";

    RunEditLoop(txn);
    CreateNewRowNode(tran_node, txn);
    SaveDataToXml();
    SetXmlConfig();
    RefreshRowItemsXml();
}

void
Account::DeleteRowItem() {
    /*
    NOTE: may need to implememnt this instead because it's significantly
    faster than xPath
    pugi::xml_node child_to_delete;
    for (pugi::xml_node tran : root.children("tran")) {
        if (std::string(tran.attribute("uuid").value()) == "1234") {
            child_to_delete = tran;
            break;
        }
    }
    */
    parts::Transaction txn = ConvertXmlNodeToRowItem(
        row_items()[win().selected_index()]);
    pugi::xml_node del_node = xml_transactions_config()->FindNodeByAttribute(
        "tran", "uuid", txn.uuid);

    if (del_node) {
        // Pugi requires to you move to the parent to delete a node below it
        del_node.parent().remove_child(del_node);
    }

    SaveDataToXml();
    SetXmlConfig();
    RefreshRowItemsXml();

    // Now adjust win().selected_index safely
    if (win().selected_index() >= win().renderable_rows()) {
            // move highlight up
        win().set_selected_index(win().renderable_rows() - 1);
    }

    if (win().selected_index() < 0) {
        win().set_selected_index(0); // handle empty list
    }
}

void
Account::KeyPressed() {
    switch(win().input_key()) {
        case '\n': // enter key
            EditRowItem();
            break;
        case ncurses::_KEY_DC_: // del key
            DeleteRowItem();
            break;
        case ncurses::_KEY_IC_: // ins key
            AddRowItem();
            break;
        case 27: // esc key
            // todo; change for edit tran
            break;
        default:
            break;
    }
}

void
Account::RenderHeaders() {
    // TYPE: std::vector<parts::HeaderColumnMeta>
    static const auto list = parts::AccountColumnHeaders::GetHeaderMeta();
    for (const auto& col : list) {
        ncurses::mvwprintw(win().current_window().get(),
            col.y, col.x, "%s", col.title.c_str());
    }
}

void
Account::DrawRowItem(int row, const pugi::xml_node& t) {
    // TYPE: std::vector<parts::HeaderColumnMeta>
    const auto& headers = parts::AccountColumnHeaders::GetHeaderMeta();
    for (const auto& col : headers) {
        std::string output;
        std::string corrected_key = helper::strex::ToLower(col.title);
        switch (col.process) {
            case parts::ProcessType::kString:
                output = t.attribute(corrected_key.c_str()).value();
                break;
            case parts::ProcessType::kBoolYesNo:
                output = t.attribute(corrected_key.c_str())
                    .as_bool() ? "y" : "n";
                break;
            case parts::ProcessType::kMoney:
                output = helper::strex::GetMoneyFromDecimal(
                    t.attribute(corrected_key.c_str()).value());
                break;
        }
        ncurses::mvwprintw(win().current_window().get(),
            row, col.x, "%s", output.c_str());
    }
}

void
Account::RenderAccount() {
    // todo; structuralize this. can easily perform loops or something
    // of these items.
    ncurses::werase(win().current_window().get());
    ncurses::box(win().current_window().get(), 0, 0);
    RenderHeaders();

    for (int i = 0; i < win().visible_rows(); i++) {
        // i + view_start == win().selected_index
        int tx_index = win().view_start() + i;
        if (tx_index >= win().renderable_rows()) {
            break;
        }

        int row = win().top() + i;
        bool selected = (tx_index == win().selected_index());
        if (selected) {
            ncurses::_wattron_(win().current_window().get(),
                ncurses::_A_REVERSE_);
            ncurses::_mvwhline_(win().current_window().get(), row, 1, ' ',
                win().dimensions().columns - 2);
        }

        DrawRowItem(row, row_items()[tx_index]);

        // Turn off previous line attribute
        if (selected) {
            ncurses::_wattroff_(win().current_window().get(),
                ncurses::_A_REVERSE_);
        }
    }
    ncurses::wrefresh(win().current_window().get());
}

void
Account::CheckWinSizeChange() {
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

parts::Transaction
Account::ConvertXmlNodeToRowItem(pugi::xml_node& node) {
    parts::Transaction tran{};
    tran.memo = node.attribute("memo").value();
    tran.date = node.attribute("date").value();
    tran.uuid = node.attribute("uuid").value();
    tran.credit = helper::strex::ConvertMoneyToDecimal(
        node.attribute("credit").value());
    tran.debit = helper::strex::ConvertMoneyToDecimal(
        node.attribute("debit").value());
    tran.reconciled = node.attribute("reconciled").as_bool();
    return tran;
}

void
Account::ConvertRowItemToNode(pugi::xml_node& node,
    parts::Transaction& tran) {
    // Only works with existing nodes, silently fails otherwise
    node.attribute("memo").set_value(tran.memo.c_str());
    node.attribute("date").set_value(tran.date.c_str());
    node.attribute("uuid").set_value(tran.uuid.c_str());
    node.attribute("credit").set_value(tran.credit);
    node.attribute("debit").set_value(tran.debit);
    node.attribute("reconciled").set_value(tran.reconciled);
}

void
Account::CreateNewRowNode(pugi::xml_node& node,
    parts::Transaction& tran) {
    // Only works with new nodes
    node.append_attribute("memo") = tran.memo.c_str();
    node.append_attribute("date") = tran.date.c_str();
    node.append_attribute("uuid") = tran.uuid.c_str();
    node.append_attribute("credit") = tran.credit;
    node.append_attribute("debit") = tran.debit;
    node.append_attribute("reconciled") = tran.reconciled;
}

void
Account::SetXmlConfig() {
    xml_transactions_config()->LoadFromFile(account_config_file_path());
}

void
Account::SaveDataToXml() {
    xml_transactions_config()->Write(account_config_file_path());
}

void
Account::set_row_items(std::vector<pugi::xml_node> transactions) {
    row_items_ = std::move(transactions);
}

void
Account::set_xml_transactions_config(std::unique_ptr<helper::Xml> xml) {
    xml_transactions_config_ = std::move(xml);
}

std::unique_ptr<helper::Xml>&
Account::xml_transactions_config() {
    return xml_transactions_config_;
}

std::vector<pugi::xml_node>&
Account::row_items() {
    return row_items_;
}

Window&
Account::win() {
    return win_;
}

void
Account::set_win(Window& window) {
    win_ = std::move(window);
}

std::string&
Account::account_config_file_path() {
    return account_config_file_path_;
}
}

