#include "xml.hpp"
#include <iostream>
#include <string>

#include "pugixml.hpp"
#include "strex.hpp"
#include "app_path.hpp"

/*
PUGI_XML Notes
Category    Task                                Method / Syntax
Metadata
            Get the tag name                    node.name()
            Get node type (element, pcdata)     node.type()
            Check if node is valid/exists       if (node) or !node.empty()
            Get parent node                     node.parent()
Data Access
            Get text inside <tag>Text</tag>     node.child_value()
            Get a specific attribute            node.attribute("name")
            Get attribute value as string       node.attribute("name").value()
            Get attribute value as integer      node.attribute("name").as_int()
            Access text object for converters   node.text()
Navigation
            Find first child with tag name      node.child("name")
            Find next sibling with same tag     node.next_sibling("name")
            Move to previous sibling            node.previous_sibling()
            Iterate all children                node.children()
Setters
            Change existing attribute value     node.attribute("name").set_value("new")
            Change tag name                     node.set_name("new_tag_name")
            Set/Update text inside tag          node.text().set("new_text")
            Add a new attribute                 node.append_attribute("name")
            Add a new child tag                 node.append_child("tag_name")
            Remove attribute                    node.remove_attribute("name")
            Remove child tag                    node.remove_child("name")
*/

namespace helper {
Xml::Xml(const std::string& fully_qualified_file_path) :
full_path_(fully_qualified_file_path)
{
    app_path::CreateFile(full_path());
    // note: i don't think i need this in the constructor because
    // i load it afterward at other times because i sometimes only init
    // once and then load several times
    // LoadFromFile(full_path());
}

std::map<std::string, std::string>
Xml::GetNodeAttributes(pugi::xml_node node) {
    std::map<std::string, std::string> attributes;
    // Basically, start at first index, hold index in place, and next index
    // rvalue overrides until no more next indexes exist
    for (pugi::xml_attribute attr = node.first_attribute(); attr; attr = attr.next_attribute()) {
        attributes[attr.name()] = attr.value();
    }
    return attributes;
}

void
Xml::LoadFromFile(const std::string& fully_qualified_path) {
    set_xml_doc(fully_qualified_path);
}

pugi::xml_document
Xml::LoadSeparate(const std::string& fully_qualified_path) {
    pugi::xml_document t_doc;
    t_doc.load_file(fully_qualified_path.c_str());
    return t_doc;
}

void
Xml::Write(const std::string& fully_qualified_path) {
    xml_doc().save_file(fully_qualified_path.c_str());
}

// doc.NodesByXPath("/root/*/child");
// doc.NodesByXPath("//thing2/child");
std::vector<pugi::xml_node>
Xml::NodesByXPath(const std::string& expr) {
    std::vector<pugi::xml_node> out;

    pugi::xpath_node_set nodes = xml_doc().select_nodes(expr.c_str());
    for (const pugi::xpath_node& xn : nodes) {
        out.push_back(xn.node());
    }

    return out;
}

std::vector<pugi::xml_node>
Xml::AllByTag(const std::string& tag) {
    std::vector<pugi::xml_node> out;

    std::string xpath = "//" + tag;
    pugi::xpath_node_set nodes = xml_doc().select_nodes(xpath.c_str());

    for (const pugi::xpath_node& xn : nodes) {
        out.push_back(xn.node());
    }

    return out;
}

// Gets with a standard vector
//
// std::vector<std::string> path = { "root", "thing1", "child" };
// pugi::xml_node n = doc.NodeByPath(path);
pugi::xml_node
Xml::NodeByPath(const std::vector<std::string>& path) {
    pugi::xml_node t_node = xml_doc();
    for (const std::string& tag : path) {
        t_node = t_node.child(tag.c_str());
        if (!t_node) {
            return {};
        }
    }

    return t_node;
}

// Gets using an initializer_list
//
// auto n = doc.NodeByPath({ "root", "thing1", "child" });
pugi::xml_node
Xml::NodeByPath(std::initializer_list<std::string> path) {
    pugi::xml_node t_node = xml_doc();
    for (const std::string& tag : path) {
        t_node = t_node.child(tag.c_str());
        if (!t_node) {
            return {};
        }
    }

    return t_node;
}

// Gets with a standard vector
//
// std::vector<std::string> parent_path = { "root", "thing1" };
// std::vector<pugi::xml_node> children = doc.ChildrenByPath(parent_path, "child");
std::vector<pugi::xml_node>
Xml::ChildrenByPath(const std::vector<std::string>& path,
    const std::string& child_tag) {
    std::vector<pugi::xml_node> out;
    pugi::xml_node parent = NodeByPath(path);

    if (!parent) {
        return out;
    }

    for (pugi::xml_node c : parent.children(child_tag.c_str())) {
        out.push_back(c);
    }

    return out;
}

// Gets using an initializer_list
//
// Fetch all child elements of a tag name below a path list
// ChildrenByPath({ "root", "thing1" }, "child");
std::vector<pugi::xml_node>
Xml::ChildrenByPath(std::initializer_list<std::string> path,
    const std::string& child_tag)
{
    std::vector<pugi::xml_node> out;
    pugi::xml_node parent = NodeByPath(path);
    if (!parent) {
        return out;
    }

    for (pugi::xml_node c : parent.children(child_tag.c_str())) {
        out.push_back(c);
    }
    return out;
}

pugi::xml_node
Xml::FindNodeByAttribute(const std::string& tag, const std::string& attr_name,
    const std::string& attr_val)
{
    std::string xpath = "//" + tag + "[@" + attr_name;
    if (!attr_val.empty()) {
        xpath += "='" + attr_val + "'";
    }
    xpath += "]";

    pugi::xpath_node_set nodes = xml_doc().select_nodes(xpath.c_str());
    return nodes.empty() ? pugi::xml_node() : nodes.first().node();
}

pugi::xml_document&
Xml::xml_doc() {
    return xml_doc_;
}

std::filesystem::path
Xml::full_path() {
    return full_path_;
}

void
Xml::set_xml_doc(std::string path) {
    xml_doc().load_file(path.c_str());
}
}
