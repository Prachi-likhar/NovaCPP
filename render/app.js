// NovaCPP Documentation Client Controller (Vanilla JS, zero external UI frameworks)

const SUN_SVG = '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="4"/><path d="M12 2v2"/><path d="M12 20v2"/><path d="m4.93 4.93 1.41 1.41"/><path d="m17.66 17.66 1.41 1.41"/><path d="M2 12h2"/><path d="M20 12h2"/><path d="m6.34 17.66-1.41 1.41"/><path d="m19.07 4.93-1.41 1.41"/></svg>';
const MOON_SVG = '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3a6 6 0 0 0 9 9 9 9 0 1 1-9-9Z"/></svg>';
const CHEVRON_DOWN = '<svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m6 9 6 6 6-6"/></svg>';
const CHEVRON_RIGHT = '<svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 18 6-6-6-6"/></svg>';
const HASH_SVG = '<svg width="14" height="14" class="text-muted" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><line x1="4" x2="20" y1="9" y2="9"/><line x1="4" x2="20" y1="15" y2="15"/><line x1="10" x2="8" y1="3" y2="21"/><line x1="16" x2="14" y1="3" y2="21"/></svg>';
const FILE_SVG = '<svg width="14" height="14" class="text-muted" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V7Z"/><path d="M14 2v4a2 2 0 0 0 2 2h4"/></svg>';

function getTheme() {
    try {
        return localStorage.getItem('theme') || 'dark';
    } catch {
        return 'dark';
    }
}

function applyTheme(theme) {
    document.documentElement.setAttribute('data-theme', theme);
    try {
        localStorage.setItem('theme', theme);
    } catch {}
    document.querySelectorAll('.theme-toggle').forEach((btn) => {
        btn.innerHTML = theme === 'dark' ? SUN_SVG : MOON_SVG;
    });
}

function toggleTheme() {
    const next = getTheme() === 'dark' ? 'light' : 'dark';
    if (!document.startViewTransition) {
        applyTheme(next);
        return;
    }
    document.startViewTransition(() => {
        applyTheme(next);
    });
}

function setSidebarOpen(open) {
    const sidebar = document.querySelector('.sidebar');
    const overlay = document.querySelector('.sidebar-overlay');
    if (sidebar) sidebar.classList.toggle('open', open);
    if (overlay) overlay.classList.toggle('open', open);
}

function syncSidebarState() {
    const pathname = window.location.pathname.replace(/\/+$/, '') || '/';
    const sidebar = document.querySelector('.sidebar');
    if (!sidebar) return;

    sidebar.querySelectorAll('.sidebar-link').forEach((a) => {
        const href = (a.getAttribute('href') || '').replace(/\/+$/, '') || '/';
        const isActive = href === pathname;
        a.classList.toggle('active', isActive);
        const hdr = a.closest('.sidebar-item-header');
        if (hdr) hdr.classList.toggle('parent-active', isActive);
    });

    sidebar.querySelectorAll('.sidebar-item').forEach((item) => {
        const subWrap = item.querySelector('.sidebar-sublist-wrapper');
        if (!subWrap) return;
        const hasActiveChild = !!subWrap.querySelector('.sidebar-link.active');
        const parentLink = item.querySelector('.sidebar-item-header .sidebar-link');
        const parentActive = parentLink && parentLink.classList.contains('active');
        if (hasActiveChild || parentActive) {
            subWrap.classList.add('open');
            subWrap.classList.remove('collapsed');
            const btn = item.querySelector('.sidebar-toggle-btn');
            if (btn) btn.innerHTML = CHEVRON_DOWN;
        }
    });

    const activeEl = sidebar.querySelector('.sidebar-link.active');
    if (activeEl) {
        activeEl.scrollIntoView({ block: 'nearest', behavior: 'smooth' });
    }
}

// Search Dropdown Controller
let searchResults = [];
let searchActiveIndex = 0;
let searchTimer = null;

function escapeHtml(str) {
    return String(str)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;');
}

function highlightSnippet(text, query) {
    if (!text) return '';
    const lower = text.toLowerCase();
    const q = query.trim().toLowerCase();
    const idx = q ? lower.indexOf(q) : -1;
    let start = 0;
    let end = 100;
    if (idx !== -1) {
        start = Math.max(0, idx - 35);
        end = Math.min(text.length, idx + q.length + 65);
    }
    const slice = (start > 0 ? '...' : '') + text.slice(start, end) + (end < text.length ? '...' : '');
    if (idx === -1 || !q) return `<span>${escapeHtml(slice)}</span>`;
    const re = new RegExp(`(${q.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')})`, 'gi');
    return slice
        .split(re)
        .map((part) =>
            part.toLowerCase() === q
                ? `<mark class="search-result-highlight">${escapeHtml(part)}</mark>`
                : `<span>${escapeHtml(part)}</span>`
        )
        .join('');
}

function renderSearchDropdown(query) {
    const wrapper = document.querySelector('.search-bar-wrapper');
    if (!wrapper) return;
    let dropdown = wrapper.querySelector('.search-dropdown');
    const trimmed = query.trim();
    if (!trimmed) {
        if (dropdown) dropdown.remove();
        return;
    }
    if (!dropdown) {
        dropdown = document.createElement('div');
        dropdown.className = 'search-dropdown';
        wrapper.appendChild(dropdown);
    }
    if (searchResults.length === 0) {
        dropdown.innerHTML = `<div class="search-result-empty">No documentation matches found for "${escapeHtml(query)}"</div>`;
        return;
    }
    dropdown.innerHTML = searchResults
        .map((r, i) => {
            const isHash = r.path && r.path.includes('#');
            return `
            <div class="search-result-item ${i === searchActiveIndex ? 'active' : ''}" data-index="${i}" data-path="${escapeHtml(r.path)}">
                <div class="search-result-header">
                    <div class="search-result-label">
                        ${isHash ? HASH_SVG : FILE_SVG}
                        <span>${escapeHtml(r.title)}</span>
                    </div>
                    <span class="search-result-section">${escapeHtml(r.section || '')}</span>
                </div>
                ${r.snippet ? `<div class="search-result-snippet">${highlightSnippet(r.snippet, query)}</div>` : ''}
            </div>`;
        })
        .join('');
}

function closeSearchDropdown() {
    const dropdown = document.querySelector('.search-bar-wrapper .search-dropdown');
    if (dropdown) dropdown.remove();
}

async function selectSearchResult(path) {
    const input = document.querySelector('.search-input');
    if (input) input.value = '';
    closeSearchDropdown();
    if (window.NovaNavigate) {
        await window.NovaNavigate(path);
    }
}

document.addEventListener('click', (e) => {
    if (e.target.closest('.theme-toggle')) {
        e.preventDefault();
        toggleTheme();
        return;
    }
    if (e.target.closest('.menu-btn')) {
        e.preventDefault();
        const sidebar = document.querySelector('.sidebar');
        setSidebarOpen(!(sidebar && sidebar.classList.contains('open')));
        return;
    }
    if (e.target.closest('.sidebar-overlay')) {
        setSidebarOpen(false);
        return;
    }
    const toggleBtn = e.target.closest('.sidebar-toggle-btn');
    if (toggleBtn) {
        e.preventDefault();
        e.stopPropagation();
        const item = toggleBtn.closest('.sidebar-item');
        const subWrap = item && item.querySelector('.sidebar-sublist-wrapper');
        if (subWrap) {
            const opening = !subWrap.classList.contains('open');
            subWrap.classList.toggle('open', opening);
            subWrap.classList.toggle('collapsed', !opening);
            toggleBtn.innerHTML = opening ? CHEVRON_DOWN : CHEVRON_RIGHT;
        }
        return;
    }
    if (e.target.closest('.sidebar-link') && window.innerWidth <= 1024) {
        setSidebarOpen(false);
    }
    if (e.target.closest('.back-to-top-btn')) {
        window.scrollTo({ top: 0, behavior: 'smooth' });
        return;
    }
    const resultItem = e.target.closest('.search-result-item');
    if (resultItem) {
        const path = resultItem.getAttribute('data-path');
        if (path) selectSearchResult(path);
        return;
    }
    if (!e.target.closest('.search-bar-wrapper')) {
        closeSearchDropdown();
    }
});

document.addEventListener('input', (e) => {
    if (!e.target.classList || !e.target.classList.contains('search-input')) return;
    const query = e.target.value;
    clearTimeout(searchTimer);
    if (!query.trim()) {
        searchResults = [];
        closeSearchDropdown();
        return;
    }
    searchTimer = setTimeout(async () => {
        try {
            const res = await fetch('/api/search?q=' + encodeURIComponent(query));
            if (res.ok) {
                const data = await res.json();
                searchResults = data.results || [];
                searchActiveIndex = 0;
                renderSearchDropdown(query);
            }
        } catch (err) {
            console.error('Search error:', err);
        }
    }, 90);
});

document.addEventListener('keydown', (e) => {
    if (!e.target.classList || !e.target.classList.contains('search-input')) return;
    const dropdown = document.querySelector('.search-bar-wrapper .search-dropdown');
    if (!dropdown || searchResults.length === 0) {
        if (e.key === 'Escape') closeSearchDropdown();
        return;
    }
    if (e.key === 'ArrowDown') {
        e.preventDefault();
        searchActiveIndex = (searchActiveIndex + 1) % searchResults.length;
        renderSearchDropdown(e.target.value);
    } else if (e.key === 'ArrowUp') {
        e.preventDefault();
        searchActiveIndex = (searchActiveIndex - 1 + searchResults.length) % searchResults.length;
        renderSearchDropdown(e.target.value);
    } else if (e.key === 'Enter') {
        e.preventDefault();
        const chosen = searchResults[searchActiveIndex];
        if (chosen) selectSearchResult(chosen.path);
    } else if (e.key === 'Escape') {
        closeSearchDropdown();
    }
});

window.addEventListener('nova:navigated', () => {
    applyTheme(getTheme());
    syncSidebarState();
    setSidebarOpen(false);
});

document.addEventListener('DOMContentLoaded', () => {
    applyTheme(getTheme());
    syncSidebarState();
});
