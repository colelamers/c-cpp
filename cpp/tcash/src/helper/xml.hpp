#pragma once
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>
#include <map>

#include "pugixml.hpp"

namespace helper {
class Xml {
public:
    static constexpr std::string_view kDefaultConfDir = "confs";
    Xml(const std::string& fully_qualified_path);
    //~Xml();
    std::map<std::string, std::string> GetNodeAttributes(pugi::xml_node node);
    void LoadFromFile(const std::string& fully_qualified_path);
    void Write();
    void Write(const std::string& fully_qualified_path);
    std::vector<pugi::xml_node> NodesByXPath(const std::string& expr);
    std::vector<pugi::xml_node> AllByTag(const std::string& tag);
    std::vector<pugi::xml_node> ChildrenByPath(const std::vector<std::string>& path,
        const std::string& child_tag);
        std::vector<pugi::xml_node> ChildrenByPath(std::initializer_list<std::string> path,
            const std::string& child_tag);
    pugi::xml_node NodeByPath(const std::vector<std::string>& path);
    pugi::xml_document LoadSeparate(const std::string& fully_qualified_path);
    pugi::xml_node NodeByPath(std::initializer_list<std::string> path);
    pugi::xml_node FindNodeByAttribute(const std::string& tag,
        const std::string& attr_name, const std::string& attr_val);
    pugi::xml_document& xml_doc();
    std::filesystem::path full_path();
    void set_xml_file(std::string& xml_filename_only);
    void set_xml_path(std::string& xml_path_only);
    void set_xml_fully_qualified_path(std::string& xml_fully_qualified_path);
    void set_xml_doc(std::string path);
private:
    Xml(const Xml&) = delete; // xml a; xml b = a; xml c(a); // ERRORS
    Xml& operator=(const Xml&) = delete; // xml a, b; b = a; // ERROR
    Xml(Xml&&) noexcept = default; // xml a; xml b = std::move(a); // OK
    Xml& operator=(Xml&&) noexcept = delete; // xml a, b; xml b = std::move(a); // OK
    pugi::xml_document xml_doc_;
    // std::string xml_file_name_; todo; gonna do something with this at one point?
    std::filesystem::path full_path_;
};
}
