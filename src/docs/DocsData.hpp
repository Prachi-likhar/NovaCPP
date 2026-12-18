#pragma once
#include <string>
#include <vector>

namespace docs {

struct SidebarSubItem {
    std::string id;
    std::string label;
    std::string path;
};

struct SidebarItem {
    std::string id;
    std::string label;
    std::string path;
    std::string badge;
    std::vector<SidebarSubItem> subitems;
};

struct SidebarSection {
    std::string title;
    std::vector<SidebarItem> items;
};

struct PaginationLink {
    std::string label;
    std::string path;
};

struct DocPage {
    std::string path;
    std::string title;
    std::string section;
    std::string html;
};

struct SearchRecord {
    std::string title;
    std::string section;
    std::string path;
    std::string snippet;
};

const std::vector<SidebarSection>& getSidebarSections();
const std::vector<PaginationLink>& getFlatPagination();
const DocPage* findDocPage(const std::string& path);
std::vector<SearchRecord> searchDocs(const std::string& query, size_t limit = 8);
const std::string& getLlmsTxt();

} // namespace docs
