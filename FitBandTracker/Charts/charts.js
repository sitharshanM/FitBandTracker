// ============================================================
//  FitBandTracker – Chart Rendering Engine
//  Runs inside a WebView2 control.
//  Communicates with the C++/WinRT host via postMessage / ExecuteScriptAsync.
// ============================================================

"use strict";

let currentChart = null;

// ---- Theme state ----------------------------------------------------------
let _isDark = true;

function _themeColors() {
    if (_isDark) {
        return {
            textPrimary:   "#f0f0f5",
            textSecondary: "rgba(240,240,245,0.65)",
            textTertiary:  "rgba(240,240,245,0.38)",
            gridColor:     "rgba(255,255,255,0.05)",
            gridStrong:    "rgba(255,255,255,0.10)",
            tooltipBg:     "rgba(18,18,30,0.92)",
            tooltipBorder: "rgba(255,255,255,0.08)",
            tooltipText:   "#f0f0f5",
        };
    }
    return {
        textPrimary:   "#1a1a2e",
        textSecondary: "rgba(26,26,46,0.65)",
        textTertiary:  "rgba(26,26,46,0.38)",
        gridColor:     "rgba(0,0,0,0.06)",
        gridStrong:    "rgba(0,0,0,0.12)",
        tooltipBg:     "rgba(255,255,255,0.94)",
        tooltipBorder: "rgba(0,0,0,0.08)",
        tooltipText:   "#1a1a2e",
    };
}

const _fontFamily = "'Segoe UI Variable', 'Segoe UI', 'Inter', -apple-system, sans-serif";

// ---- Helpers --------------------------------------------------------------

function _hexToRgb(hex) {
    hex = hex.replace("#", "");
    if (hex.length === 3) hex = hex.split("").map(c => c + c).join("");
    const n = parseInt(hex, 16);
    return { r: (n >> 16) & 255, g: (n >> 8) & 255, b: n & 255 };
}

function _rgba(hex, alpha) {
    const { r, g, b } = _hexToRgb(hex);
    return `rgba(${r},${g},${b},${alpha})`;
}

/** Build a vertical gradient from a hex color. */
function _gradient(ctx, chartArea, hex, topAlpha, bottomAlpha) {
    if (!chartArea) return _rgba(hex, topAlpha);
    const g = ctx.createLinearGradient(0, chartArea.top, 0, chartArea.bottom);
    g.addColorStop(0, _rgba(hex, topAlpha));
    g.addColorStop(1, _rgba(hex, bottomAlpha));
    return g;
}

function _canvas() {
    return document.getElementById("chart");
}

// ---- Common chart options -------------------------------------------------

function _baseOptions(title, yAxisLabel) {
    const t = _themeColors();
    return {
        responsive: true,
        maintainAspectRatio: false,
        animation: { duration: 800, easing: "easeOutQuart" },
        layout: { padding: { top: 8, right: 12, bottom: 4, left: 4 } },
        plugins: {
            legend: {
                display: true,
                position: "top",
                align: "end",
                labels: {
                    color: t.textSecondary,
                    font: { family: _fontFamily, size: 11, weight: "500" },
                    boxWidth: 10,
                    boxHeight: 10,
                    borderRadius: 3,
                    useBorderRadius: true,
                    padding: 14,
                },
            },
            title: {
                display: !!title,
                text: title || "",
                color: t.textPrimary,
                font: { family: _fontFamily, size: 14, weight: "600" },
                padding: { top: 0, bottom: 14 },
                align: "start",
            },
            tooltip: {
                enabled: true,
                backgroundColor: t.tooltipBg,
                titleColor: t.tooltipText,
                bodyColor: t.tooltipText,
                borderColor: t.tooltipBorder,
                borderWidth: 1,
                cornerRadius: 10,
                padding: { top: 10, right: 14, bottom: 10, left: 14 },
                titleFont: { family: _fontFamily, size: 12, weight: "600" },
                bodyFont: { family: _fontFamily, size: 12, weight: "400" },
                boxPadding: 6,
                caretSize: 6,
                displayColors: true,
                usePointStyle: true,
            },
        },
        scales: {
            x: {
                ticks: {
                    color: t.textTertiary,
                    font: { family: _fontFamily, size: 10 },
                    maxRotation: 0,
                },
                grid: { color: t.gridColor, drawBorder: false },
                border: { display: false },
            },
            y: {
                beginAtZero: true,
                title: {
                    display: !!yAxisLabel,
                    text: yAxisLabel || "",
                    color: t.textSecondary,
                    font: { family: _fontFamily, size: 11, weight: "500" },
                },
                ticks: {
                    color: t.textTertiary,
                    font: { family: _fontFamily, size: 10 },
                    padding: 6,
                },
                grid: { color: t.gridColor, drawBorder: false },
                border: { display: false },
            },
        },
    };
}

// ---- destroyChart ---------------------------------------------------------

function destroyChart() {
    if (currentChart) {
        currentChart.destroy();
        currentChart = null;
    }
}

// ---- renderLineChart ------------------------------------------------------

function renderLineChart(config) {
    destroyChart();
    const ctx = _canvas().getContext("2d");
    const t = _themeColors();

    const datasets = (config.datasets || []).map((ds) => {
        const color = ds.color || "#6C5CE7";
        return {
            label: ds.label || "",
            data: ds.data || [],
            borderColor: color,
            borderWidth: 2.5,
            pointBackgroundColor: color,
            pointBorderColor: _isDark ? "#12121e" : "#ffffff",
            pointBorderWidth: 2,
            pointRadius: 3,
            pointHoverRadius: 6,
            pointHoverBorderWidth: 2,
            tension: 0.4,
            fill: ds.fill !== false,
            backgroundColor: (context) => {
                const chart = context.chart;
                const { chartArea } = chart;
                return _gradient(ctx, chartArea, color, 0.25, 0.0);
            },
        };
    });

    const options = _baseOptions(config.title, config.yAxisLabel);
    options.interaction = { mode: "index", intersect: false };

    currentChart = new Chart(ctx, {
        type: "line",
        data: { labels: config.labels || [], datasets },
        options,
    });
}

// ---- renderBarChart -------------------------------------------------------

function renderBarChart(config) {
    destroyChart();
    const ctx = _canvas().getContext("2d");

    const datasets = (config.datasets || []).map((ds) => {
        const color = ds.color || "#6C5CE7";
        return {
            label: ds.label || "",
            data: ds.data || [],
            backgroundColor: _rgba(color, 0.75),
            hoverBackgroundColor: _rgba(color, 0.95),
            borderColor: color,
            borderWidth: 0,
            borderRadius: 8,
            borderSkipped: false,
            barPercentage: 0.65,
            categoryPercentage: 0.7,
        };
    });

    const options = _baseOptions(config.title, config.yAxisLabel);
    options.interaction = { mode: "index", intersect: false };

    currentChart = new Chart(ctx, {
        type: "bar",
        data: { labels: config.labels || [], datasets },
        options,
    });
}

// ---- renderAreaChart ------------------------------------------------------

function renderAreaChart(config) {
    destroyChart();
    const ctx = _canvas().getContext("2d");

    const datasets = (config.datasets || []).map((ds, i) => {
        const color = ds.color || "#6C5CE7";
        const opacity = Math.max(0.12, 0.30 - i * 0.06);
        return {
            label: ds.label || "",
            data: ds.data || [],
            borderColor: color,
            borderWidth: 2,
            pointRadius: 0,
            pointHoverRadius: 5,
            pointBackgroundColor: color,
            tension: 0.4,
            fill: true,
            backgroundColor: (context) => {
                const chart = context.chart;
                const { chartArea } = chart;
                return _gradient(ctx, chartArea, color, opacity + 0.15, 0.02);
            },
        };
    });

    const options = _baseOptions(config.title, undefined);
    options.interaction = { mode: "index", intersect: false };
    // Remove y-axis title for area charts if not provided
    if (options.scales && options.scales.y) {
        options.scales.y.title.display = false;
    }

    currentChart = new Chart(ctx, {
        type: "line",
        data: { labels: config.labels || [], datasets },
        options,
    });
}

// ---- renderDoughnutChart --------------------------------------------------

// Center text plugin
const _centerTextPlugin = {
    id: "centerTextPlugin",
    afterDraw(chart) {
        const centerText = chart.config._centerText;
        if (!centerText) return;
        const { ctx, chartArea } = chart;
        if (!chartArea) return;
        const cx = (chartArea.left + chartArea.right) / 2;
        const cy = (chartArea.top + chartArea.bottom) / 2;
        const t = _themeColors();

        ctx.save();

        // Value
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.font = `700 28px ${_fontFamily}`;
        ctx.fillStyle = t.textPrimary;
        ctx.fillText(centerText, cx, cy - 4);

        ctx.restore();
    },
};

function renderDoughnutChart(config) {
    destroyChart();
    const ctx = _canvas().getContext("2d");
    const t = _themeColors();

    const colors = (config.colors || []).length
        ? config.colors
        : ["#6C5CE7", "#00CFD5", "#FF6B6B", "#FDCB6E", "#55E6C1", "#A29BFE"];

    const bgColors = colors.map((c) => _rgba(c, 0.82));
    const hoverColors = colors.map((c) => _rgba(c, 1.0));

    const dataset = {
        data: config.data || [],
        backgroundColor: bgColors,
        hoverBackgroundColor: hoverColors,
        borderColor: _isDark ? "rgba(18,18,30,0.6)" : "rgba(255,255,255,0.8)",
        borderWidth: 2,
        hoverBorderWidth: 0,
        spacing: 3,
        borderRadius: 4,
    };

    const options = {
        responsive: true,
        maintainAspectRatio: false,
        cutout: "70%",
        animation: { duration: 800, easing: "easeOutQuart", animateRotate: true, animateScale: true },
        layout: { padding: { top: 8, bottom: 8 } },
        plugins: {
            legend: {
                display: true,
                position: "bottom",
                labels: {
                    color: t.textSecondary,
                    font: { family: _fontFamily, size: 11, weight: "500" },
                    boxWidth: 10,
                    boxHeight: 10,
                    borderRadius: 3,
                    useBorderRadius: true,
                    padding: 16,
                    usePointStyle: true,
                    pointStyle: "circle",
                },
            },
            title: {
                display: !!config.title,
                text: config.title || "",
                color: t.textPrimary,
                font: { family: _fontFamily, size: 14, weight: "600" },
                padding: { top: 0, bottom: 8 },
                align: "start",
            },
            tooltip: {
                enabled: true,
                backgroundColor: t.tooltipBg,
                titleColor: t.tooltipText,
                bodyColor: t.tooltipText,
                borderColor: t.tooltipBorder,
                borderWidth: 1,
                cornerRadius: 10,
                padding: { top: 10, right: 14, bottom: 10, left: 14 },
                titleFont: { family: _fontFamily, size: 12, weight: "600" },
                bodyFont: { family: _fontFamily, size: 12, weight: "400" },
                displayColors: true,
                usePointStyle: true,
            },
        },
    };

    const chartInstance = new Chart(ctx, {
        type: "doughnut",
        data: { labels: config.labels || [], datasets: [dataset] },
        options,
        plugins: [_centerTextPlugin],
    });

    // Attach center text so the plugin can read it
    chartInstance.config._centerText = config.centerText || null;
    currentChart = chartInstance;
}

// ---- renderStackedBarChart ------------------------------------------------

function renderStackedBarChart(config) {
    destroyChart();
    const ctx = _canvas().getContext("2d");
    const t = _themeColors();

    const defaultColors = ["#6C5CE7", "#00CFD5", "#FF6B6B", "#FDCB6E", "#55E6C1", "#A29BFE"];

    const datasets = (config.datasets || []).map((ds, i) => {
        const color = ds.color || defaultColors[i % defaultColors.length];
        return {
            label: ds.label || "",
            data: ds.data || [],
            backgroundColor: _rgba(color, 0.78),
            hoverBackgroundColor: _rgba(color, 0.95),
            borderColor: _isDark ? "rgba(18,18,30,0.3)" : "rgba(255,255,255,0.5)",
            borderWidth: 1,
            borderRadius: 4,
            borderSkipped: false,
            barPercentage: 0.55,
            categoryPercentage: 0.8,
        };
    });

    const options = {
        indexAxis: "y",
        responsive: true,
        maintainAspectRatio: false,
        animation: { duration: 800, easing: "easeOutQuart" },
        layout: { padding: { top: 8, right: 12, bottom: 4, left: 4 } },
        interaction: { mode: "index", intersect: false },
        plugins: {
            legend: {
                display: true,
                position: "top",
                align: "end",
                labels: {
                    color: t.textSecondary,
                    font: { family: _fontFamily, size: 11, weight: "500" },
                    boxWidth: 10,
                    boxHeight: 10,
                    borderRadius: 3,
                    useBorderRadius: true,
                    padding: 14,
                },
            },
            title: {
                display: !!config.title,
                text: config.title || "",
                color: t.textPrimary,
                font: { family: _fontFamily, size: 14, weight: "600" },
                padding: { top: 0, bottom: 14 },
                align: "start",
            },
            tooltip: {
                enabled: true,
                backgroundColor: t.tooltipBg,
                titleColor: t.tooltipText,
                bodyColor: t.tooltipText,
                borderColor: t.tooltipBorder,
                borderWidth: 1,
                cornerRadius: 10,
                padding: { top: 10, right: 14, bottom: 10, left: 14 },
                titleFont: { family: _fontFamily, size: 12, weight: "600" },
                bodyFont: { family: _fontFamily, size: 12, weight: "400" },
                boxPadding: 6,
                displayColors: true,
                usePointStyle: true,
            },
        },
        scales: {
            x: {
                stacked: true,
                ticks: {
                    color: t.textTertiary,
                    font: { family: _fontFamily, size: 10 },
                },
                grid: { color: t.gridColor, drawBorder: false },
                border: { display: false },
            },
            y: {
                stacked: true,
                ticks: {
                    color: t.textTertiary,
                    font: { family: _fontFamily, size: 10 },
                    padding: 6,
                },
                grid: { display: false },
                border: { display: false },
            },
        },
    };

    currentChart = new Chart(ctx, {
        type: "bar",
        data: { labels: config.labels || [], datasets },
        options,
    });
}

// ---- updateTheme ----------------------------------------------------------

function updateTheme(isDark) {
    _isDark = !!isDark;

    // Toggle CSS class
    document.body.classList.toggle("light-theme", !_isDark);

    // If a chart is active, re-render it in place with updated colors
    if (currentChart) {
        const t = _themeColors();
        const opts = currentChart.options;

        // Title
        if (opts.plugins && opts.plugins.title) {
            opts.plugins.title.color = t.textPrimary;
        }
        // Legend
        if (opts.plugins && opts.plugins.legend && opts.plugins.legend.labels) {
            opts.plugins.legend.labels.color = t.textSecondary;
        }
        // Tooltip
        if (opts.plugins && opts.plugins.tooltip) {
            opts.plugins.tooltip.backgroundColor = t.tooltipBg;
            opts.plugins.tooltip.titleColor = t.tooltipText;
            opts.plugins.tooltip.bodyColor = t.tooltipText;
            opts.plugins.tooltip.borderColor = t.tooltipBorder;
        }
        // Scales (may not exist on doughnut)
        if (opts.scales) {
            for (const axisKey of Object.keys(opts.scales)) {
                const axis = opts.scales[axisKey];
                if (axis.ticks) axis.ticks.color = t.textTertiary;
                if (axis.grid) axis.grid.color = t.gridColor;
                if (axis.title) axis.title.color = t.textSecondary;
            }
        }

        // Update point border colors on line/area datasets
        if (currentChart.config.type === "line") {
            currentChart.data.datasets.forEach((ds) => {
                ds.pointBorderColor = _isDark ? "#12121e" : "#ffffff";
            });
        }
        // Update doughnut border
        if (currentChart.config.type === "doughnut") {
            currentChart.data.datasets.forEach((ds) => {
                ds.borderColor = _isDark
                    ? "rgba(18,18,30,0.6)"
                    : "rgba(255,255,255,0.8)";
            });
        }
        // Update stacked bar borders
        if (currentChart.config.type === "bar") {
            currentChart.data.datasets.forEach((ds) => {
                if (ds.borderColor) {
                    ds.borderColor = _isDark
                        ? "rgba(18,18,30,0.3)"
                        : "rgba(255,255,255,0.5)";
                }
            });
        }

        currentChart.update("none"); // instant, no animation on theme switch
    }
}

// ---- Message handler (C++ ↔ JS bridge) ------------------------------------

window.addEventListener("message", function (event) {
    let msg;
    try {
        msg = typeof event.data === "string" ? JSON.parse(event.data) : event.data;
    } catch {
        return; // ignore non-JSON messages
    }

    if (!msg || !msg.action) return;

    switch (msg.action) {
        case "render":
            _dispatchRender(msg.type, msg.config || {});
            break;
        case "updateTheme":
            updateTheme(msg.isDark);
            break;
        case "destroy":
            destroyChart();
            break;
    }
});

// Also listen for chrome.webview.postMessage (WebView2-specific)
if (window.chrome && window.chrome.webview) {
    window.chrome.webview.addEventListener("message", function (event) {
        let msg;
        try {
            msg = typeof event.data === "string" ? JSON.parse(event.data) : event.data;
        } catch {
            return;
        }
        if (!msg || !msg.action) return;

        switch (msg.action) {
            case "render":
                _dispatchRender(msg.type, msg.config || {});
                break;
            case "updateTheme":
                updateTheme(msg.isDark);
                break;
            case "destroy":
                destroyChart();
                break;
        }
    });
}

function _dispatchRender(type, config) {
    switch (type) {
        case "line":        renderLineChart(config);       break;
        case "bar":         renderBarChart(config);        break;
        case "area":        renderAreaChart(config);       break;
        case "doughnut":    renderDoughnutChart(config);   break;
        case "stackedBar":  renderStackedBarChart(config); break;
        default:
            console.warn("[FitBandTracker] Unknown chart type:", type);
    }
}

// ---- Notify host that the chart engine is ready ---------------------------
(function _notifyReady() {
    const msg = JSON.stringify({ event: "chartReady" });
    if (window.chrome && window.chrome.webview) {
        window.chrome.webview.postMessage(msg);
    }
})();
