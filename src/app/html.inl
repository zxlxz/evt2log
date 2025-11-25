
namespace cirs::app {
static const char* html_head = R"(
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Modern Log Viewer</title>

    <link rel="stylesheet" href="https://unpkg.com/lucide@latest/dist/umd/lucide.js">
    <style>
        :root {
            /* Background colors */
            --bg-page: #FAFAFA;
            --bg-surface: #FFFFFF;
            --bg-interactive: #F5F5F5;
            --bg-hover: #F0F0F0;

            /* Text colors */
            --text-primary: #1A1A1A;
            --text-secondary: #6B7280;

            /* Border colors */
            --border-default: #E5E7EB;
            --border-focus: #3B82F6;

            /* Accent colors */
            --accent-primary: #3B82F6;

            /* Log level colors */
            --level-debug: #6B7280;
            --level-info: #3B82F6;
            --level-warn: #EAB308;
            --level-error: #EF4444;
            --level-fatal: #B91C1C;
        }

        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        body {
            font-family: 'Segoe UI', 'Microsoft YaHei', 'PingFang SC', -apple-system, BlinkMacSystemFont, sans-serif;
            background-color: var(--bg-page);
            color: var(--text-primary);
            line-height: 1.4;
        }

        .container {
            max-width: 1600px;
            margin: 0 auto;
            padding: 0 20px;
        }

        /* Ultra-wide screens support */
        @media (min-width: 1920px) {
            .container {
                max-width: 1800px;
                padding: 0 32px;
            }

            .filter-header {
                padding: 20px 32px;
            }

            .log-list {
                margin-bottom: 24px;
            }
        }

        @media (min-width: 2560px) {
            .container {
                max-width: 2200px;
                padding: 0 40px;
            }
        }

        /* Page Title */
        .page-title {
            font-size: 28px;
            font-weight: 600;
            line-height: 1.2;
            letter-spacing: -0.01em;
            margin-bottom: 20px;
            padding: 20px 0 0 0;
        }

        /* Filter Header */
        .filter-header {
            background-color: var(--bg-surface);
            border-radius: 8px;
            padding: 12px 20px;
            margin-bottom: 16px;
            position: sticky;
            top: 0;
            z-index: 100;
            backdrop-filter: blur(8px);
            display: flex;
            flex-direction: column;
            gap: 12px;
        }

        .search-section {
            margin-bottom: 0;
        }

        /* Filter Dropdown */
        .filter-dropdown {
            position: absolute;
            top: 100%;
            left: 0;
            right: 0;
            background-color: var(--bg-surface);
            border: 1px solid var(--border-default);
            border-radius: 8px;
            box-shadow: 0 4px 12px rgba(0, 0, 0, 0.1);
            z-index: 200;
            padding: 12px;
            margin-top: 4px;
        }

        .filter-dropdown.hidden {
            display: none;
        }

        .filter-options {
            display: flex;
            flex-direction: column;
            gap: 8px;
        }

        .filter-option {
            display: flex;
            align-items: center;
            gap: 6px;
            padding: 6px 8px;
            border-radius: 4px;
            transition: background-color 150ms ease;
            cursor: pointer;
        }

        .filter-option:hover {
            background-color: var(--bg-hover);
        }

        .filter-option input[type="checkbox"] {
            width: 16px;
            height: 16px;
            accent-color: var(--accent-primary);
        }

        .filter-option-label {
            font-family: 'Segoe UI', 'Microsoft YaHei', sans-serif;
            font-size: 13px;
            color: var(--text-primary);
        }

        .header-cell {
            position: relative;
            cursor: pointer;
            user-select: none;
        }

        .header-cell:hover {
            color: var(--accent-primary);
        }

        .header-cell.active {
            color: var(--accent-primary);
            font-weight: 600;
        }

        .header-cell::after {
            content: '▼';
            margin-left: 8px;
            font-size: 10px;
            opacity: 0.6;
            transition: transform 200ms ease;
        }

        .header-cell.active::after {
            transform: rotate(180deg);
        }

        .filter-actions {
            display: flex;
            gap: 8px;
            margin-top: 8px;
            padding-top: 8px;
            border-top: 1px solid var(--border-default);
        }

        .filter-action-btn {
            padding: 4px 8px;
            border: 1px solid var(--border-default);
            border-radius: 4px;
            background-color: var(--bg-interactive);
            color: var(--text-secondary);
            font-size: 12px;
            cursor: pointer;
            transition: all 150ms ease;
        }

        .filter-action-btn:hover {
            border-color: var(--accent-primary);
            background-color: var(--accent-primary);
            color: white;
        }

        .filter-action-btn.primary {
            background-color: var(--accent-primary);
            color: white;
            border-color: var(--accent-primary);
        }

        .search-input {
            position: relative;
        }

        .search-input input {
            width: 100%;
            height: 36px;
            background-color: var(--bg-interactive);
            border: 1px solid transparent;
            border-radius: 6px;
            padding: 0 12px 0 36px;
            color: var(--text-primary);
            font-family: 'Segoe UI', 'Microsoft YaHei', sans-serif;
            font-size: 13px;
            transition: all 200ms ease;
        }

        .search-input input:focus {
            outline: none;
            border-color: var(--border-focus);
        }

        .search-input input::placeholder {
            color: var(--text-secondary);
        }

        .search-icon {
            position: absolute;
            left: 12px;
            top: 50%;
            transform: translateY(-50%);
            color: var(--text-secondary);
        }

        .filter-section {
            display: flex;
            flex-direction: column;
            gap: 8px;
        }

        .filter-title {
            font-size: 14px;
            font-weight: 500;
            color: var(--text-primary);
        }

        .pill-group {
            display: flex;
            flex-wrap: wrap;
            gap: 6px;
        }

        .actions-section {
            display: flex;
            flex-direction: column;
            gap: 8px;
            align-items: flex-end;
        }

        .clear-button {
            background: none;
            border: none;
            color: var(--accent-primary);
            font-family: 'Segoe UI', 'Microsoft YaHei', sans-serif;
            font-size: 13px;
            font-weight: 500;
            cursor: pointer;
            display: flex;
            align-items: center;
            gap: 6px;
            padding: 6px 8px;
            border-radius: 6px;
            transition: all 200ms ease;
        }

        .clear-button:hover {
            text-decoration: underline;
            background-color: rgba(59, 130, 246, 0.08);
        }

        .stats {
            color: var(--text-secondary);
            font-size: 12px;
            text-align: right;
        }

        /* Log List */
        .log-list {
            background-color: var(--bg-surface);
            border-radius: 8px;
            overflow: hidden;
            margin-bottom: 20px;
        }

        .log-header {
            display: grid;
            grid-template-columns: 180px 100px 120px 1fr;
            gap: 20px;
            padding: 12px 20px;
            background-color: var(--bg-interactive);
            border-bottom: 1px solid var(--border-default);
            font-weight: 600;
            font-size: 13px;
            color: var(--text-secondary);
            text-transform: uppercase;
            letter-spacing: 0.03em;
        }

        .log-row {
            display: grid;
            grid-template-columns: 180px 100px 120px 1fr;
            gap: 20px;
            padding: 12px 20px;
            border-bottom: 1px solid var(--border-default);
            transition: all 150ms linear;
            font-family: 'Consolas', 'Courier New', monospace;
        }

        .log-row:hover {
            background-color: var(--bg-hover);
        }

        .log-row:last-child {
            border-bottom: none;
        }

        .timestamp {
            color: var(--text-secondary);
            font-size: 12px;
        }

        .level-badge {
            padding: 3px 6px;
            border-radius: 6px;
            font-size: 12px;
            font-weight: 500;
            text-align: center;
            font-family: 'Segoe UI', 'Microsoft YaHei', sans-serif;
        }

        .level-badge.debug {
            background-color: var(--level-debug);
            color: white;
        }

        .level-badge.info {
            background-color: var(--level-info);
            color: white;
        }

        .level-badge.warn {
            background-color: var(--level-warn);
            color: #1a1a1a;
        }

        .level-badge.error {
            background-color: var(--level-error);
            color: white;
        }

        .level-badge.fatal {
            background-color: var(--level-fatal);
            color: white;
        }

        .app-name {
            color: var(--text-secondary);
            font-size: 12px;
        }

        .log-message {
            color: var(--text-primary);
            font-size: 13px;
            line-height: 1.5;
            white-space: pre-wrap;
            word-break: break-word;
        }

        .no-results {
            text-align: center;
            padding: 32px 16px;
            color: var(--text-secondary);
        }

        /* Responsive Design */
        @media (max-width: 1024px) {
            .container {
                padding: 0 16px;
            }

            .actions-section {
                align-items: flex-start;
            }

            .stats {
                text-align: left;
            }

            .log-header,
            .log-row {
                grid-template-columns: 160px 90px 110px 1fr;
                gap: 16px;
                padding: 10px 16px;
            }
        }

        /* Ultra-wide screens additional improvements */
        @media (min-width: 1920px) {
            .log-header,
            .log-row {
                padding: 16px 32px;
                gap: 32px;
            }

            .log-message {
                font-size: 14px;
            }

            .timestamp {
                font-size: 13px;
            }
        }

        @media (min-width: 2560px) {
            .log-header,
            .log-row {
                grid-template-columns: 220px 120px 150px 1fr;
                padding: 20px 40px;
                gap: 40px;
            }

            .log-message {
                font-size: 14px;
                line-height: 1.6;
            }

            .page-title {
                font-size: 36px;
                padding: 32px 0 0 0;
            }
        }

        @media (max-width: 768px) {
            .log-header,
            .log-row {
                grid-template-columns: 1fr;
                gap: 8px;
            }

            .log-header {
                display: none;
            }

            .log-row {
                border: none;
                border-bottom: 1px solid var(--border-default);
                border-radius: 6px;
                margin: 0 6px 6px 6px;
                padding: 12px;
            }

            .timestamp {
                font-size: 11px;
                margin-bottom: 4px;
            }

            .level-badge {
                display: inline-block;
                margin-bottom: 6px;
                padding: 4px 8px;
            }

            .app-name {
                margin-bottom: 6px;
                font-size: 12px;
            }

            .log-message {
                font-size: 12px;
            }

            .filter-dropdown {
                position: fixed;
                top: 50%;
                left: 50%;
                transform: translate(-50%, -50%);
                width: 90%;
                max-width: 280px;
                z-index: 1000;
            }
        }

        @media (max-width: 640px) {
            .container {
                padding: 0 12px;
            }

            .page-title {
                font-size: 22px;
                padding: 16px 0 0 0;
            }

            .filter-header {
                padding: 10px 16px;
            }

            .header-cell {
                font-size: 13px;
            }
        }

        /* Loading Animation */
        .loading {
            display: inline-block;
            width: 16px;
            height: 16px;
            border: 2px solid var(--border-default);
            border-radius: 50%;
            border-top-color: var(--accent-primary);
            animation: spin 1s ease-in-out infinite;
        }

        @keyframes spin {
            to {
                transform: rotate(360deg);
            }
        }
    </style>
</head>
)";

static const char* html_body_div = R"(
    <div class="container">
        <h1 class="page-title">Modern Log Viewer</h1>

        <!-- Compact Filter Header -->
        <div class="filter-header">
            <!-- Search Section -->
            <div class="search-section">
                <div class="search-input">
                    <i data-lucide="search" class="search-icon" style="width: 20px; height: 20px;"></i>
                    <input type="text" id="searchInput" placeholder="Search log messages..." />
                </div>
            </div>

            <!-- Actions -->
            <div class="actions-section">
                <button class="clear-button" id="clearFilters">
                    <i data-lucide="x" style="width: 16px; height: 16px;"></i>
                    Clear All Filters
                </button>
                <div class="stats" id="stats">
                    <!-- Dynamic statistics -->
                </div>
            </div>
        </div>

        <!-- Log List -->
        <div class="log-list">
            <div class="log-header">
                <div class="header-cell" data-column="timestamp">Timestamp</div>
                <div class="header-cell" data-column="level">Level</div>
                <div class="header-cell" data-column="app">Application</div>
                <div class="header-cell" data-column="message">Message</div>
            </div>
            <div id="logContainer">
                    <!-- Dynamic generation -->
            </div>
        </div>

        <!-- Hidden filter containers -->
        <div id="levelFilterDropdown" class="filter-dropdown hidden">
            <div class="filter-options" id="levelFilterOptions">
                <!-- Dynamic generation -->
            </div>
            <div class="filter-actions">
                <button class="filter-action-btn" id="levelSelectAll">Select All</button>
                <button class="filter-action-btn" id="levelSelectNone">Select None</button>
                <button class="filter-action-btn primary" id="levelApply">Apply</button>
            </div>
        </div>

        <div id="appFilterDropdown" class="filter-dropdown hidden">
            <div class="filter-options" id="appFilterOptions">
                <!-- Dynamic generation -->
            </div>
            <div class="filter-actions">
                <button class="filter-action-btn" id="appSelectAll">Select All</button>
                <button class="filter-action-btn" id="appSelectNone">Select None</button>
                <button class="filter-action-btn primary" id="appApply">Apply</button>
            </div>
        </div>
      </div>
)";

static const char* html_body_script = R"(
// State Management
        let selectedLevels = new Set();
        let selectedApps = new Set();
        let searchTerm = '';
        let activeDropdown = null;

        // DOM Elements
        const searchInput = document.getElementById('searchInput');
        const clearFilters = document.getElementById('clearFilters');
        const stats = document.getElementById('stats');
        const logContainer = document.getElementById('logContainer');
        const headerCells = document.querySelectorAll('.header-cell');
        const levelFilterDropdown = document.getElementById('levelFilterDropdown');
        const appFilterDropdown = document.getElementById('appFilterDropdown');
        const levelFilterOptions = document.getElementById('levelFilterOptions');
        const appFilterOptions = document.getElementById('appFilterOptions');

        // Initialize
        function init() {
            renderFilterOptions();
            renderLogs();
            setupEventListeners();
            lucide.createIcons();
        }

        // Render Filter Options
        function renderFilterOptions() {
            // Render level filter options
            levelFilterOptions.innerHTML = levels.map(level => `
                <div class="filter-option">
                    <input type="checkbox" id="level-${level}" value="${level}" ${selectedLevels.has(level) ? 'checked' : ''}>
                    <label class="filter-option-label" for="level-${level}">${level}</label>
                </div>
            `).join('');

            // Render app filter options
            appFilterOptions.innerHTML = apps.map(app => `
                <div class="filter-option">
                    <input type="checkbox" id="app-${app}" value="${app}" ${selectedApps.has(app) ? 'checked' : ''}>
                    <label class="filter-option-label" for="app-${app}">${app}</label>
                </div>
            `).join('');
        }

        // Render Logs
        function renderLogs() {
            const filteredLogs = getFilteredLogs();

            if (filteredLogs.length === 0) {
                logContainer.innerHTML = `
                    <div class="no-results">
                        <p>No matching log entries found</p>
                    </div>
                `;
            } else {
                logContainer.innerHTML = filteredLogs.map(log => `
                    <div class="log-row">
                        <div class="timestamp">${log.time}</div>
                        <div>
                            <span class="level-badge ${log.level}">${log.level.toUpperCase()}</span>
                        </div>
                        <div class="app-name">${log.app}</div>
                        <div class="log-message">${escapeHtml(log.message)}</div>
                    </div>
                `).join('');
            }

            updateStats(filteredLogs.length);
        }

        // Get Filtered Logs
        function getFilteredLogs() {
            return logs.filter(log => {
                const levelMatch = selectedLevels.size === 0 || selectedLevels.has(log.level);
                const appMatch = selectedApps.size === 0 || selectedApps.has(log.app);
                const searchMatch = searchTerm === '' ||
                    log.message.toLowerCase().includes(searchTerm.toLowerCase()) ||
                    log.app.toLowerCase().includes(searchTerm.toLowerCase());

                return levelMatch && appMatch && searchMatch;
            });
        }

        // Update Statistics
        function updateStats(count) {
            const total = logs.length;
            stats.textContent = `Showing ${count} / ${total} logs`;
        }

        // HTML Escape
        function escapeHtml(text) {
            const div = document.createElement('div');
            div.textContent = text;
            return div.innerHTML;
        }

        // Setup Event Listeners
        function setupEventListeners() {
            // Search
            searchInput.addEventListener('input', (e) => {
                searchTerm = e.target.value;
                renderLogs();
            });

            // Header cell clicks
            headerCells.forEach(cell => {
                cell.addEventListener('click', (e) => {
                    const column = e.target.getAttribute('data-column');
                    if (column === 'level' || column === 'app') {
                        toggleDropdown(column, e.target);
                    }
                });
            });

            // Level filter actions
            document.getElementById('levelSelectAll').addEventListener('click', () => {
                setAllCheckboxes('level', true);
            });

            document.getElementById('levelSelectNone').addEventListener('click', () => {
                setAllCheckboxes('level', false);
            });

            document.getElementById('levelApply').addEventListener('click', () => {
                applyLevelFilters();
                closeDropdown();
            });

            // App filter actions
            document.getElementById('appSelectAll').addEventListener('click', () => {
                setAllCheckboxes('app', true);
            });

            document.getElementById('appSelectNone').addEventListener('click', () => {
                setAllCheckboxes('app', false);
            });

            document.getElementById('appApply').addEventListener('click', () => {
                applyAppFilters();
                closeDropdown();
            });

            // Clear Filters
            clearFilters.addEventListener('click', () => {
                selectedLevels.clear();
                selectedApps.clear();
                searchTerm = '';
                searchInput.value = '';
                renderFilterOptions();
                renderLogs();
                closeDropdown();
            });

            // Close dropdowns when clicking outside
            document.addEventListener('click', (e) => {
                if (!e.target.closest('.header-cell') &&
                    !e.target.closest('.filter-dropdown')) {
                    closeDropdown();
                }
            });
        }

        // Toggle Dropdown
        function toggleDropdown(column, element) {
            const dropdown = column === 'level' ? levelFilterDropdown : appFilterDropdown;

            if (activeDropdown === dropdown) {
                closeDropdown();
                return;
            }

            closeDropdown();

            // Position dropdown below the header cell
            const rect = element.getBoundingClientRect();
            dropdown.style.top = (rect.bottom + window.scrollY + 4) + 'px';
            dropdown.style.left = rect.left + 'px';
            dropdown.style.width = '200px';

            dropdown.classList.remove('hidden');
            activeDropdown = dropdown;

            // Add active state to header cell
            element.classList.add('active');
        }

        // Close Dropdown
        function closeDropdown() {
            if (activeDropdown) {
                activeDropdown.classList.add('hidden');
                document.querySelectorAll('.header-cell.active').forEach(cell => {
                    cell.classList.remove('active');
                });
                activeDropdown = null;
            }
        }

        // Set All Checkboxes
        function setAllCheckboxes(type, checked) {
            const checkboxes = document.querySelectorAll(`#${type}FilterOptions input[type="checkbox"]`);
            checkboxes.forEach(checkbox => {
                checkbox.checked = checked;
            });
        }

        // Apply Level Filters
        function applyLevelFilters() {
            selectedLevels.clear();
            const checkboxes = levelFilterOptions.querySelectorAll('input[type="checkbox"]');
            checkboxes.forEach(checkbox => {
                if (checkbox.checked) {
                    selectedLevels.add(checkbox.value);
                }
            });
            renderLogs();
        }

        // Apply App Filters
        function applyAppFilters() {
            selectedApps.clear();
            const checkboxes = appFilterOptions.querySelectorAll('input[type="checkbox"]');
            checkboxes.forEach(checkbox => {
                if (checkbox.checked) {
                    selectedApps.add(checkbox.value);
                }
            });
            renderLogs();
        }

        // Initialize Application
        document.addEventListener('DOMContentLoaded', init);
)";

}  // namespace cirs::app
