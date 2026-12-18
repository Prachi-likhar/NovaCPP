#include "DocsComponents.hpp"
#include "../docs/DocsData.hpp"
#include <algorithm>
#include <cctype>

namespace docs {

namespace {

std::string normalizeRoutePath(std::string p) {
    auto hashPos = p.find('#');
    if (hashPos != std::string::npos) p = p.substr(0, hashPos);
    auto qPos = p.find('?');
    if (qPos != std::string::npos) p = p.substr(0, qPos);
    while (p.size() > 1 && p.back() == '/') p.pop_back();
    if (p.empty()) p = "/";
    return p;
}

std::string htmlEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default: out += c; break;
        }
    }
    return out;
}

std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

} // namespace

void DocsTopbarComponent::render(np::NovaBuilder& np) {
    np << R"HTML(
<nav class="topbar">
  <div class="topbar-left">
    <button type="button" class="menu-btn" aria-label="Toggle menu">
      <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><line x1="4" x2="20" y1="12" y2="12"/><line x1="4" x2="20" y1="6" y2="6"/><line x1="4" x2="20" y1="18" y2="18"/></svg>
    </button>
    <a href="/" class="logo" nova-link>
      <img src="/NovaCPP.png" alt="NovaCPP Logo" class="logo-img" />
      <span class="logo-text">NovaCPP</span>
    </a>
  </div>
  <div class="topbar-right">
    <div class="search-bar-wrapper">
      <svg width="18" height="18" class="search-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="11" cy="11" r="8"/><path d="m21 21-4.3-4.3"/></svg>
      <input type="text" placeholder="Search docs (e.g. acquire, fetch)..." class="search-input" autocomplete="off" />
    </div>
    <div class="nav-links">
      <a href="/learn/describing-the-ui/your-first-component" class="nav-link" nova-link>Learn</a>
      <a href="/learn/api-reference/novabuilder" class="nav-link" nova-link>Reference</a>
      <a href="https://github.com/CfRadar/NovaCPP/graphs/contributors" class="nav-link" target="_blank" rel="noopener noreferrer">Contributors</a>
    </div>
    <div class="divider"></div>
    <a href="https://github.com/CfRadar/NovaCPP" class="github-star-btn" target="_blank" rel="noopener noreferrer">
      <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polygon points="12 2 15.09 8.26 22 9.27 17 14.14 18.18 21.02 12 17.77 5.82 21.02 7 14.14 2 9.27 8.91 8.26 12 2"/></svg>
      <span>Star</span>
    </a>
    <div class="divider"></div>
    <button type="button" class="icon-btn theme-toggle" aria-label="Toggle theme">
      <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="4"/><path d="M12 2v2"/><path d="M12 20v2"/><path d="m4.93 4.93 1.41 1.41"/><path d="m17.66 17.66 1.41 1.41"/><path d="M2 12h2"/><path d="M20 12h2"/><path d="m6.34 17.66-1.41 1.41"/><path d="m19.07 4.93-1.41 1.41"/></svg>
    </button>
    <a href="https://www.npmjs.com/package/create-novacpp?activeTab=readme" class="icon-btn" target="_blank" rel="noopener noreferrer" title="NPM Package">
      <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 21.73a2 2 0 0 0 2 0l7-4A2 2 0 0 0 21 16V8a2 2 0 0 0-1-1.73l-7-4a2 2 0 0 0-2 0l-7 4A2 2 0 0 0 3 8v8a2 2 0 0 0 1 1.73z"/><path d="M12 22V12"/><path d="m3.3 7 7.703 4.734a2 2 0 0 0 1.994 0L20.7 7"/><path d="m7.5 4.27 9 5.15"/></svg>
    </a>
    <a href="https://github.com/CfRadar/NovaCPP" class="icon-btn github-link" target="_blank" rel="noopener noreferrer" title="GitHub Repository">
      <svg viewBox="0 0 24 24" width="20" height="20" stroke="currentColor" stroke-width="2" fill="none" stroke-linecap="round" stroke-linejoin="round"><path d="M9 19c-5 1.5-5-2.5-7-3m14 6v-3.87a3.37 3.37 0 0 0-.94-2.61c3.14-.35 6.44-1.54 6.44-7A5.44 5.44 0 0 0 20 4.77 5.07 5.07 0 0 0 19.91 1S18.73.65 16 2.48a13.38 13.38 0 0 0-7 0C6.27.65 5.09 1 5.09 1A5.07 5.07 0 0 0 5 4.77a5.44 5.44 0 0 0-1.5 3.78c0 5.42 3.3 6.61 6.44 7A3.37 3.37 0 0 0 9 18.13V22"/></svg>
    </a>
  </div>
</nav>
)HTML";
}

void DocsSidebarComponent::render(np::NovaBuilder& np) {
    std::string currentPath = normalizeRoutePath(np.getSessionPath(np.sessionId()));
    const auto& sections = getSidebarSections();

    std::string out = "<div class=\"sidebar-overlay\"></div>\n<aside class=\"sidebar\">\n  <div class=\"sidebar-content\">\n";
    for (const auto& sec : sections) {
        out += "    <div class=\"sidebar-section\">\n";
        out += "      <h3 class=\"sidebar-heading\">" + htmlEscape(sec.title) + "</h3>\n";
        out += "      <ul class=\"sidebar-list\">\n";
        for (const auto& item : sec.items) {
            bool hasSubs = !item.subitems.empty();
            bool isParentActive = (currentPath == item.path);
            bool isExpanded = isParentActive || (currentPath.rfind(item.path + "/", 0) == 0);
            if (hasSubs && !isExpanded) {
                for (const auto& sub : item.subitems) {
                    if (sub.path == currentPath) {
                        isExpanded = true;
                        break;
                    }
                }
            }

            out += "        <li class=\"sidebar-item\">\n";
            out += std::string("          <div class=\"sidebar-item-header ") + (isParentActive ? "parent-active" : "") + "\">\n";
            out += "            <a href=\"" + htmlEscape(item.path) + "\" class=\"sidebar-link " + (isParentActive ? "active" : "") + "\" nova-link>\n";
            out += "              <span class=\"sidebar-link-label\">" + htmlEscape(item.label) + "</span>\n";
            if (!item.badge.empty()) {
                out += "              <span class=\"sidebar-badge " + toLower(item.badge) + "\">" + htmlEscape(item.badge) + "</span>\n";
            }
            out += "            </a>\n";
            if (hasSubs) {
                out += "            <button type=\"button\" class=\"sidebar-toggle-btn\" aria-label=\"Toggle " + htmlEscape(item.label) + "\">\n";
                if (isExpanded) {
                    out += "              <svg width=\"15\" height=\"15\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"currentColor\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"m6 9 6 6 6-6\"/></svg>\n";
                } else {
                    out += "              <svg width=\"15\" height=\"15\" viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"currentColor\" stroke-width=\"2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"><path d=\"m9 18 6-6-6-6\"/></svg>\n";
                }
                out += "            </button>\n";
            }
            out += "          </div>\n";

            if (hasSubs) {
                out += std::string("          <div class=\"sidebar-sublist-wrapper ") + (isExpanded ? "open" : "collapsed") + "\">\n";
                out += "            <ul class=\"sidebar-sublist\">\n";
                for (const auto& sub : item.subitems) {
                    bool isSubActive = (currentPath == sub.path);
                    out += "              <li><a href=\"" + htmlEscape(sub.path) + "\" class=\"sidebar-link sublink " + (isSubActive ? "active" : "") + "\" nova-link>" + htmlEscape(sub.label) + "</a></li>\n";
                }
                out += "            </ul>\n";
                out += "          </div>\n";
            }
            out += "        </li>\n";
        }
        out += "      </ul>\n";
        out += "    </div>\n";
    }
    out += "  </div>\n</aside>\n";
    np << out;
}

void DocArticleComponent::render(np::NovaBuilder& np) {
    std::string currentPath = normalizeRoutePath(np.getSessionPath(np.sessionId()));
    const DocPage* page = findDocPage(currentPath);
    if (page) {
        np << ("<div class=\"markdown-content\">\n" + page->html + "\n</div>\n");
    } else {
        np << ("<div class=\"markdown-content\">\n<h1 id=\"404\" class=\"markdown-h1\">404</h1>\n<p class=\"markdown-p\">Page not found for path: <code class=\"markdown-inline-code\">" + htmlEscape(currentPath) + "</code></p>\n<p class=\"markdown-p\"><a href=\"/\" class=\"markdown-a\" nova-link>Return to NovaCPP Overview</a></p>\n</div>\n");
    }
}

void DocPaginationComponent::render(np::NovaBuilder& np) {
    std::string currentPath = normalizeRoutePath(np.getSessionPath(np.sessionId()));
    const auto& links = getFlatPagination();
    int idx = -1;
    for (int i = 0; i < static_cast<int>(links.size()); ++i) {
        if (links[i].path == currentPath) {
            idx = i;
            break;
        }
    }
    if (idx == -1) return;

    std::string out = "<div class=\"doc-pagination\">\n";
    out += "  <div class=\"pagination-group prev-group\">\n";
    if (idx > 0) {
        const auto& prev = links[idx - 1];
        out += "    <a href=\"" + htmlEscape(prev.path) + "\" class=\"pagination-btn prev\" nova-link>\n";
        out += "      <span class=\"pagination-direction\">&larr; Previous</span>\n";
        out += "      <span class=\"pagination-label\">" + htmlEscape(prev.label) + "</span>\n";
        out += "    </a>\n";
    }
    out += "  </div>\n";
    out += "  <button type=\"button\" class=\"back-to-top-btn\" title=\"Back to top\">&uarr; Top</button>\n";
    out += "  <div class=\"pagination-group next-group\">\n";
    if (idx + 1 < static_cast<int>(links.size())) {
        const auto& next = links[idx + 1];
        out += "    <a href=\"" + htmlEscape(next.path) + "\" class=\"pagination-btn next\" nova-link>\n";
        out += "      <span class=\"pagination-direction\">Next &rarr;</span>\n";
        out += "      <span class=\"pagination-label\">" + htmlEscape(next.label) + "</span>\n";
        out += "    </a>\n";
    }
    out += "  </div>\n";
    out += "</div>\n";
    np << out;
}

void DocsFooterComponent::render(np::NovaBuilder& np) {
    np << R"HTML(
<footer class="footer">
  <div class="footer-columns">
    <div class="footer-column">
      <h3 class="footer-heading">Docs</h3>
      <ul class="footer-links">
        <li><a href="/learn/getting-started/introduction" nova-link>Quick Start</a></li>
        <li><a href="/learn/describing-the-ui/your-first-component" nova-link>Learn NovaCPP</a></li>
        <li><a href="/learn/api-reference/novabuilder" nova-link>API Reference</a></li>
      </ul>
    </div>
    <div class="footer-column">
      <h3 class="footer-heading">Community</h3>
      <ul class="footer-links">
        <li><a href="https://github.com/CfRadar/NovaCPP" target="_blank" rel="noopener noreferrer">GitHub Repository</a></li>
        <li><a href="https://github.com/CfRadar/NovaCPP/graphs/contributors" target="_blank" rel="noopener noreferrer">Contributors</a></li>
      </ul>
    </div>
    <div class="footer-column">
      <h3 class="footer-heading">More</h3>
      <ul class="footer-links">
        <li><a href="https://www.npmjs.com/package/create-novacpp?activeTab=readme" target="_blank" rel="noopener noreferrer">NPM Package</a></li>
        <li><a href="https://github.com/CfRadar/NovaCPP/blob/main/LICENSE" target="_blank" rel="noopener noreferrer">MIT License</a></li>
      </ul>
    </div>
  </div>
  <div class="footer-bottom">
    <div class="footer-logo">
      <img src="/NovaCPP.png" alt="NovaCPP" class="footer-logo-img" />
      <span>NovaCPP</span>
    </div>
    <p class="footer-copyright">&copy; 2026 NovaCPP Contributors. Built with C++.</p>
  </div>
</footer>
)HTML";
}

void renderDocsLayout(np::NovaBuilder& np) {
    // Static component instances satisfy the Component Lifetime Safety Invariant
    static DocsTopbarComponent topbar;
    static DocsSidebarComponent sidebar;
    static DocArticleComponent article;
    static DocPaginationComponent pagination;
    static DocsFooterComponent footer;

    np << "<div class=\"layout-container\">\n";
    np.renderComponent(topbar);
    np << "  <div class=\"main-wrapper\">\n";
    np.renderComponent(sidebar);
    np << "    <main class=\"main-content\">\n";
    np << "      <div class=\"content-container\">\n";
    np.renderComponent(article);
    np.renderComponent(pagination);
    np << "      </div>\n";
    np.renderComponent(footer);
    np << "    </main>\n";
    np << "  </div>\n";
    np << "</div>\n";
}

} // namespace docs
