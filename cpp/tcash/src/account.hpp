#pragma once
#include "account.hpp"

#include <vector>
#include <string>
#include <memory>

#include "parts.hpp"
#include "xml.hpp"
#include "window.hpp"
#include "pugixml.hpp"

namespace tcash_core {
class Account {
public:
    Account(const std::string& fully_qualified_file_path);
    ~Account();
    void CheckWinSizeChange();
    void RenderAccount();
    void EditRowItem();
    void DeleteRowItem();
    void AddRowItem();
    void KeyPressed();
    void SaveDataToXml();
    void RenderHeaders();
    void DrawRowItem(int row, const pugi::xml_node& t);
    std::unique_ptr<helper::Xml>& xml_transactions_config();
    std::string& account_config_file_path();
    Window& win();
private:
    void set_win(Window& window);
    Window win_;
    std::unique_ptr<helper::Xml> xml_transactions_config_;
    std::vector<pugi::xml_node> row_items_;
    std::string account_config_file_path_;
    std::vector<pugi::xml_node>& row_items();
    parts::Transaction ConvertXmlNodeToRowItem(pugi::xml_node& tran);
    void set_row_items(std::vector<pugi::xml_node> transactions);
    void set_xml_transactions_config(std::unique_ptr<helper::Xml> xml);
    void ConvertRowItemToNode(pugi::xml_node& node, parts::Transaction& tran);
    void CreateNewRowNode(pugi::xml_node&, parts::Transaction&);
    void RunEditLoop(parts::Transaction& tran_item);
    void SetXmlConfig();
    void RefreshRowItemsXml();
};
}
