#pragma once

#include <vector>
#include <string>
#include <memory>

#include "parts.hpp"
#include "xml.hpp"
#include "window.hpp"

namespace tcash_core {
class Menu {
public:
    Menu(const std::string& fully_qualified_file_path);
    Menu(const std::filesystem::directory_entry& fully_qualified_file_path);
    ~Menu();
    void CheckWinSizeChange();
    void SetMenuDefaults();
    void RenderAccount();
    void EditRowItem();
    void DeleteRowItem();
    void AddRowItem();
    void KeyPressed();
    void SaveDataToXml();
    void RenderHeaders();
    void TrapMenuLoop();
    void DrawRowItem(int row, const pugi::xml_node& t);
    std::unique_ptr<helper::Xml>& xml_row_items_config();
    std::string& account_config_file_path();
    Window& win();
private:
    void set_win(Window& window);
    Window win_;
    std::unique_ptr<helper::Xml> xml_row_items_config_;
    std::vector<pugi::xml_node> row_items_;
    std::string account_config_file_path_;
    void set_row_items(std::vector<pugi::xml_node> row_items);
    void set_xml_row_items_config(std::unique_ptr<helper::Xml> xml);
    std::vector<pugi::xml_node>& row_items();
    void ConvertRowItemToNode(pugi::xml_node&, parts::Transaction&);
    void CreateNewRowNode(pugi::xml_node&, parts::Transaction&);
    void RunAccountLoop(parts::Transaction& tran_item);
    parts::Transaction ConvertXmlNodeToRowItem(pugi::xml_node& tran);
    void SetXmlRowItems();
    void RefreshRowItemsXml();
};
}
