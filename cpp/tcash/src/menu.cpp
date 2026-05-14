#include "menu.hpp"

#include "account.hpp"
#include "xml.hpp"
#include "uuid.hpp"
#include "strex.hpp"
#include "app_path.hpp"
#include "account_column_headers.hpp"
#include "ncurses.hpp"

namespace tcash_core { 
// todo; maybe zip every xml item up and then unzip them when i need to
// read-write so that it's all consolidated.
Menu::~Menu() {
    win().DestroyWindow();
}

Menu::Menu(const std::string& fully_qualified_file_path) :
    win_(parts::kCursor | parts::kEcho), account_config_file_path_(fully_qualified_file_path)
{
    SetMenuDefaults();
}

Menu::Menu(const std::filesystem::directory_entry& fully_qualified_file_path) :
    win_(parts::kCursor | parts::kEcho),
    account_config_file_path_(fully_qualified_file_path.path().string())
{
    SetMenuDefaults();
}

void
Menu::SetMenuDefaults() {
    // We get max of stdscr because we want this pegged to terminal size,
    // not according to the current window size
    // NOTE: SET TOP FIRST! Because you need to subtract it when you set the
    // visible rows next.
    win().current_window().reset(
        ncurses::newwin(win().dimensions().rows, win().dimensions().columns,
            win().coordinates().y, win().coordinates().x)
    );
    set_xml_row_items_config(
        std::make_unique<helper::Xml>(account_config_file_path()));
    ncurses::keypad(win().current_window().get(), ncurses::_TRUE_);
    win().set_visible_rows(win().dimensions().rows - win().top() - 1);
    SetXmlRowItems();
    RefreshRowItemsXml();
}

// This is the refresh set to the list when a delete occurs
void
Menu::RefreshRowItemsXml() {
    set_row_items(
        // todo; hardcoded values?
        // NOTE: YES the hardcoded vals have to go. serialize what thye shoudl be
        xml_row_items_config()->ChildrenByPath(
            { "account" }, "tran")
    );
    win().set_renderable_rows(row_items().size());
}

void
Menu::TrapMenuLoop() {
    while (true) {
        CheckWinSizeChange();
        RenderAccount();
        win().set_input_key();
        if (win().QuitKeyCheck()) {
            SaveDataToXml();
            break;
        }
        win().NavigationSystem();
        KeyPressed();
    }
}

void
Menu::EditRowItem() {
    // bug; when the terminal is too small in size, it causes a freeze
    //      because i beleive the code to draw does not have enough space
    //      and you get stuck and cant exit the window
    int y, x;
    ncurses::_getmaxyx_(ncurses::stdscr(), y, x);
    if (y > win().top() + 2) {
        parts::Transaction txn = ConvertXmlNodeToRowItem(
            row_items()[win().selected_index()]);
        RunAccountLoop(txn);
        ConvertRowItemToNode(row_items()[win().selected_index()], txn);
    }
    else {
        /*ncurses::_mvwhline_(win().current_window().get(),
                            );*/
    }

}

void
Menu::RunAccountLoop(parts::Transaction& tran_item) {
    std::filesystem::path account_conf(helper::app_path::GetProjectPath() /
        "confs/Assets_Bank_MyBank1_Checking.xml");
    Account account(account_conf.string());
    while (true) {
        account.CheckWinSizeChange();
        account.RenderAccount();
        account.win().set_input_key();
        if (account.win().QuitKeyCheck()) {
            account.SaveDataToXml();
            break;
        }
        account.win().NavigationSystem();
        account.KeyPressed();
    }
}

void
Menu::AddRowItem() {
    pugi::xml_node tran_node = xml_row_items_config()->NodeByPath(
        { "accounts", "RowItems" }).append_child("tran");

    parts::Transaction txn;
    txn.uuid = helper::Uuid::GenerateUuidV4();
    txn.memo = "";
    txn.date = "";
    txn.credit = 0.00;
    txn.debit = 0.00;
    txn.reconciled = "n";
    txn.transfer = "";

    RunAccountLoop(txn);
    CreateNewRowNode(tran_node, txn);
    SaveDataToXml();
    SetXmlRowItems();
    RefreshRowItemsXml();
}

void
Menu::DeleteRowItem() {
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
    pugi::xml_node del_node = xml_row_items_config()->FindNodeByAttribute(
        "tran", "uuid", txn.uuid);

    if (del_node) {
        // Pugi requires to you move to the parent to delete a node below it
        del_node.parent().remove_child(del_node);
    }

    SaveDataToXml();
    SetXmlRowItems();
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
Menu::KeyPressed() {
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
Menu::RenderHeaders() {
    static const auto list = parts::AccountColumnHeaders::GetHeaderMeta();
    for (const auto& col : list) {
        ncurses::mvwprintw(win().current_window().get(),
            col.y, col.x, "%s", col.title.c_str());
    }
}

void
Menu::DrawRowItem(int row, const pugi::xml_node& t) {
    // std::vector<parts::AccountColumnHeaders::HeaderColumnMeta>
    const auto& headers = parts::AccountColumnHeaders::GetHeaderMeta();
    for (const auto& col : headers) {
        std::string output;
        std::string corrected_key = helper::strex::ToLower(col.title);
        switch (col.process) {
            case parts::ProcessType::kString:
                output = t.attribute(corrected_key.c_str()).value();
                break;
            case parts::ProcessType::kBoolYesNo:
                output = t.attribute(
                    corrected_key.c_str()).as_bool() ? "y" : "n";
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
Menu::RenderAccount() {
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
Menu::CheckWinSizeChange() {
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
Menu::ConvertXmlNodeToRowItem(pugi::xml_node& node) {
    parts::Transaction tran{};
    tran.memo = node.attribute("memo").value();
    tran.date = node.attribute("date").value();
    tran.uuid = node.attribute("uuid").value();
    tran.reconciled  = node.attribute("reconciled").as_bool();
    tran.credit = helper::strex::ConvertMoneyToDecimal(
        node.attribute("credit").value());
    tran.debit = helper::strex::ConvertMoneyToDecimal(
        node.attribute("debit").value());
    return tran;
}

void
Menu::ConvertRowItemToNode(pugi::xml_node& node,
    parts::Transaction& tran) {
    // Only works with existing nodes, silently fails otherwise
    node.attribute("memo").set_value(tran.memo);
    node.attribute("date").set_value(tran.date);
    node.attribute("uuid").set_value(tran.uuid);
    node.attribute("credit").set_value(tran.credit);
    node.attribute("debit").set_value(tran.debit);
    node.attribute("reconciled").set_value(tran.reconciled);
}

void
Menu::CreateNewRowNode(pugi::xml_node& node,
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
Menu::SetXmlRowItems() {
    xml_row_items_config()->LoadFromFile(account_config_file_path());
}

void
Menu::SaveDataToXml() {
    xml_row_items_config()->Write(account_config_file_path());
}

void
Menu::set_row_items(std::vector<pugi::xml_node> RowItems) {
    row_items_ = std::move(RowItems);
}

void
Menu::set_xml_row_items_config(std::unique_ptr<helper::Xml> xml) {
    xml_row_items_config_ = std::move(xml);
}

std::unique_ptr<helper::Xml>&
Menu::xml_row_items_config() {
    return xml_row_items_config_;
}

std::vector<pugi::xml_node>&
Menu::row_items() {
    return row_items_;
}

Window&
Menu::win() {
    return win_;
}

void
Menu::set_win(Window& window) {
    win_ = std::move(window);
}

std::string&
Menu::account_config_file_path() {
    return account_config_file_path_;
}
}
