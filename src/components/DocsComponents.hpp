#pragma once
#include "novacpp/html.hpp"

namespace docs {

class DocsTopbarComponent : public np::Component {
public:
    DocsTopbarComponent() : np::Component("docs-topbar") {}
    void render(np::NovaBuilder& np) override;
};

class DocsSidebarComponent : public np::Component {
public:
    DocsSidebarComponent() : np::Component("docs-sidebar") {}
    void render(np::NovaBuilder& np) override;
};

class DocArticleComponent : public np::Component {
public:
    DocArticleComponent() : np::Component("doc-article") {}
    void render(np::NovaBuilder& np) override;
};

class DocPaginationComponent : public np::Component {
public:
    DocPaginationComponent() : np::Component("doc-pagination") {}
    void render(np::NovaBuilder& np) override;
};

class DocsFooterComponent : public np::Component {
public:
    DocsFooterComponent() : np::Component("docs-footer") {}
    void render(np::NovaBuilder& np) override;
};

void renderDocsLayout(np::NovaBuilder& np);

} // namespace docs
