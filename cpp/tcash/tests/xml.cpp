#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../src/helper/xml.hpp"
#include "../src/helper/app_path.hpp"
#include <filesystem>
#include <string>
#include <fstream>
#include <vector>

TEST_CASE("helper::xml can write and load a document") {
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_config.xml";
    helper::xml loaded_doc(tmp_file.string());
    CHECK_NOTHROW(loaded_doc.load_from_file(tmp_file.string()));

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("node_by_path retrieves a node by vector path") {
    std::string xml_content = "<root><thing1><child>one</child></thing1></root>";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_node_by_path.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());

    std::vector<std::string> path = { "root", "thing1", "child" };
    pugi::xml_node node = doc.node_by_path(path);
    CHECK(std::string(node.child_value()) == "one");

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("node_by_path retrieves a node by initializer_list path") {
    std::string xml_content = "<root><thing2><child>two</child></thing2></root>";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_node_by_path_init.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());
    pugi::xml_node node = doc.node_by_path({ "root", "thing2", "child" });
    CHECK(std::string(node.child_value()) == "two");

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("children_by_path retrieves multiple children by vector path") {
    std::string xml_content = "<root><thing1><child>one</child><child>two</child></thing1></root>";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_children_by_path.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());
    std::vector<std::string> parent_path = { "root", "thing1" };
    std::vector<pugi::xml_node> children = doc.children_by_path(parent_path, "child");

    CHECK(children.size() == 2);
    CHECK(std::string(children[0].child_value()) == "one");
    CHECK(std::string(children[1].child_value()) == "two");

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("children_by_path retrieves multiple children by initializer_list path") {
    std::string xml_content = "<root><thing2><child>one</child><child>two</child><child>three</child><child>four</child></thing2></root>";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_children_by_path_init.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());
    std::vector<pugi::xml_node> children = doc.children_by_path({ "root", "thing2" }, "child");

    CHECK(children.size() == 4);
    CHECK(std::string(children[0].child_value()) == "one");
    CHECK(std::string(children[1].child_value()) == "two");
    CHECK(std::string(children[2].child_value()) == "three");
    CHECK(std::string(children[3].child_value()) == "four");

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("nodes_by_xpath retrieves correct nodes") {
    std::string xml_content = "<root><thing1><child>one</child></thing1><thing2><child>two</child></thing2></root>";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_nodes_by_xpath.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());
    std::vector<pugi::xml_node> all_children = doc.nodes_by_xpath("//child");

    CHECK(all_children.size() == 2);
    CHECK(std::string(all_children[0].child_value()) == "one");
    CHECK(std::string(all_children[1].child_value()) == "two");

    std::vector<pugi::xml_node> thing2_children = doc.nodes_by_xpath("//thing2/child");
    CHECK(thing2_children.size() == 1);
    CHECK(std::string(thing2_children[0].child_value()) == "two");
    
    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("all_by_tag retrieves all nodes by tag") {
    std::string xml_content = "<root><child>one</child><child>two</child></root>";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_all_by_tag.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());
    std::vector<pugi::xml_node> children = doc.all_by_tag("child");

    CHECK(children.size() == 2);
    CHECK(std::string(children[0].child_value()) == "one");
    CHECK(std::string(children[1].child_value()) == "two");

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}

TEST_CASE("get_node_attributes retrieves all attributes") {
    std::string xml_content = R"(<root><child attr1="a" attr2="b">value</child></root>)";
    std::filesystem::path tmp_file = std::filesystem::temp_directory_path() / "test_get_node_attributes.xml";
    {
        std::ofstream ofs(tmp_file);
        ofs << xml_content;
    }

    helper::xml doc(tmp_file.string());
    pugi::xml_node node = doc.node_by_path({ "root", "child" });
    std::map<std::string, std::string> attrs = doc.get_node_attributes(node);

    CHECK(attrs.size() == 2);
    CHECK(attrs["attr1"] == "a");
    CHECK(attrs["attr2"] == "b");

    if (std::filesystem::exists(tmp_file)) { 
        std::filesystem::remove(tmp_file);
    }
}


#endif
