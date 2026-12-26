#!/usr/bin/env python3
"""Regenerate README.md's progress section from the NeetCode 250 catalog
and whichever problem folders currently exist under "Data Structures & Algorithms".

A problem counts as solved if its folder contains at least one submission-*.<ext> file.
"""
import html
import json
import os
import re
from collections import OrderedDict, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CATALOG_PATH = os.path.join(ROOT, "scripts", "neetcode250.json")
SUBMISSIONS_DIR = os.path.join(ROOT, "Data Structures & Algorithms")
README_PATH = os.path.join(ROOT, "README.md")
CHART_REL_PATH = os.path.join("assets", "progress-by-pattern.svg")
CHART_PATH = os.path.join(ROOT, CHART_REL_PATH)

START_MARKER = "<!-- PROGRESS:START -->"
END_MARKER = "<!-- PROGRESS:END -->"

PATTERN_ORDER = [
    "Arrays & Hashing", "Two Pointers", "Sliding Window", "Stack",
    "Binary Search", "Linked List", "Trees", "Tries",
    "Heap / Priority Queue", "Backtracking", "Graphs", "Advanced Graphs",
    "1-D Dynamic Programming", "2-D Dynamic Programming", "Greedy", "Intervals", "Math & Geometry",
    "Bit Manipulation",
]


def load_catalog():
    with open(CATALOG_PATH) as f:
        return json.load(f)


DIFFICULTY_COLORS = OrderedDict(
    [
        ("Easy", "22c55e"),
        ("Medium", "eab308"),
        ("Hard", "ef4444"),
    ]
)

LANGUAGE_NAMES = {
    "py": "Python",
    "js": "JavaScript",
    "ts": "TypeScript",
    "java": "Java",
    "cpp": "C++",
    "cs": "C#",
    "go": "Go",
    "rs": "Rust",
    "kt": "Kotlin",
    "swift": "Swift",
    "sql": "SQL",
}


def language_counts():
    counts = defaultdict(int)
    if not os.path.isdir(SUBMISSIONS_DIR):
        return counts
    for entry in os.scandir(SUBMISSIONS_DIR):
        if not entry.is_dir():
            continue
        for fn in os.listdir(entry.path):
            if not fn.startswith("submission-"):
                continue
            ext = fn.rsplit(".", 1)[-1].lower() if "." in fn else ""
            counts[ext] += 1
    return counts


def solved_slugs():
    solved = set()
    if not os.path.isdir(SUBMISSIONS_DIR):
        return solved
    for entry in os.scandir(SUBMISSIONS_DIR):
        if not entry.is_dir():
            continue
        has_submission = any(
            fn.startswith("submission-") for fn in os.listdir(entry.path)
        )
        if has_submission:
            solved.add(entry.name)
    return solved


def bar_color(pct):
    if pct >= 75:
        return "#22c55e"
    if pct >= 40:
        return "#3b82f6"
    if pct >= 20:
        return "#eab308"
    return "#f97316"


def render_pattern_chart(pattern_stats):
    """Render a vertical bar chart (SVG) of completion percentage and solved/total per pattern."""
    n = len(pattern_stats)
    pad_left = 84
    pad_right = 32
    pad_top = 82
    plot_h = 260
    pad_bottom = 152
    slot_w = 54
    bar_w = 34

    plot_w = max(n, 1) * slot_w
    width = pad_left + plot_w + pad_right
    height = pad_top + plot_h + pad_bottom
    plot_bottom = pad_top + plot_h

    svg = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}" role="img" aria-label="Progress by Pattern Bar Chart">',
        "  <style>",
        '    text { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Helvetica, Arial, sans-serif; }',
        "    .title { fill: #e6edf3; font-size: 16px; font-weight: 600; }",
        "    .axis-title { fill: #8b949e; font-size: 12px; font-weight: 500; }",
        "    .tick-label { fill: #8b949e; font-size: 11px; }",
        "    .x-label { fill: #c9d1d9; font-size: 11px; }",
        "    .pct-label { fill: #e6edf3; font-size: 10.5px; font-weight: 600; }",
        "    .frac-label { fill: #8b949e; font-size: 9.5px; }",
        "    .legend-label { fill: #8b949e; font-size: 10.5px; }",
        "  </style>",
        f'  <rect x="0.5" y="0.5" width="{width - 1}" height="{height - 1}" rx="10" fill="#0d1117" stroke="#30363d"/>',
        f'  <text x="{pad_left}" y="32" class="title">Progress by Pattern</text>',
    ]

    # Compact legend in top-right
    legend_items = [
        ("#f97316", "1–19%"),
        ("#eab308", "20–39%"),
        ("#3b82f6", "40–74%"),
        ("#22c55e", "75–100%"),
    ]
    legend_x = width - pad_right - len(legend_items) * 76
    for idx, (color, label) in enumerate(legend_items):
        lx = legend_x + idx * 76
        svg.append(f'  <rect x="{lx}" y="22" width="10" height="10" rx="2" fill="{color}"/>')
        svg.append(f'  <text x="{lx + 15}" y="31" class="legend-label">{label}</text>')

    # Horizontal gridlines and Y-axis ticks (0% to 100%)
    for pct_tick in (0, 25, 50, 75, 100):
        y = plot_bottom - (plot_h * pct_tick / 100.0)
        stroke = "#30363d" if pct_tick == 0 else "#21262d"
        dash = "" if pct_tick == 0 else ' stroke-dasharray="4 4"'
        svg.append(
            f'  <line x1="{pad_left}" y1="{y:.1f}" x2="{pad_left + plot_w}" y2="{y:.1f}" stroke="{stroke}"{dash}/>'
        )
        svg.append(
            f'  <text x="{pad_left - 10}" y="{y + 4:.1f}" text-anchor="end" class="tick-label">{pct_tick}%</text>'
        )

    # Y-axis line and title
    svg.append(
        f'  <line x1="{pad_left}" y1="{pad_top}" x2="{pad_left}" y2="{plot_bottom}" stroke="#30363d"/>'
    )
    y_mid = pad_top + plot_h / 2.0
    svg.append(
        f'  <text x="20" y="{y_mid:.1f}" text-anchor="middle" transform="rotate(-90 20 {y_mid:.1f})" class="axis-title">Progress (%)</text>'
    )

    # Bars and labels
    for i, (pattern, s, t, p) in enumerate(pattern_stats):
        cx = pad_left + i * slot_w + slot_w / 2.0
        bx = cx - bar_w / 2.0
        bar_h = plot_h * (p / 100.0)
        by = plot_bottom - bar_h

        # Full-height subtle background track
        svg.append(
            f'  <rect x="{bx:.1f}" y="{pad_top}" width="{bar_w}" height="{plot_h}" rx="4" fill="#161b22"/>'
        )

        # Progress bar
        if bar_h > 0:
            rx = min(4.0, bar_h / 2.0)
            svg.append(
                f'  <rect x="{bx:.1f}" y="{by:.1f}" width="{bar_w}" height="{bar_h:.1f}" rx="{rx:.1f}" fill="{bar_color(p)}"/>'
            )

        # Percentage and x/y labels above bar
        svg.append(
            f'  <text x="{cx:.1f}" y="{by - 17:.1f}" text-anchor="middle" class="pct-label">{p:.1f}%</text>'
        )
        svg.append(
            f'  <text x="{cx:.1f}" y="{by - 5:.1f}" text-anchor="middle" class="frac-label">{s}/{t}</text>'
        )

        # X-axis pattern label rotated -45 deg
        lx = cx + 4
        ly = plot_bottom + 14
        escaped = html.escape(pattern)
        svg.append(
            f'  <text x="{lx:.1f}" y="{ly:.1f}" text-anchor="end" transform="rotate(-45 {lx:.1f} {ly:.1f})" class="x-label">{escaped}</text>'
        )

    # X-axis title
    x_mid = pad_left + plot_w / 2.0
    svg.append(
        f'  <text x="{x_mid:.1f}" y="{height - 14}" text-anchor="middle" class="axis-title">Pattern</text>'
    )

    svg.append("</svg>")
    return "\n".join(svg) + "\n"


def write_pattern_chart(pattern_stats):
    os.makedirs(os.path.dirname(CHART_PATH), exist_ok=True)
    svg = render_pattern_chart(pattern_stats)
    existing = None
    if os.path.exists(CHART_PATH):
        with open(CHART_PATH) as f:
            existing = f.read()
    if svg != existing:
        with open(CHART_PATH, "w") as f:
            f.write(svg)
        print(f"{CHART_REL_PATH} updated.")
    else:
        print(f"{CHART_REL_PATH} already up to date.")


def build_section():
    catalog = load_catalog()
    solved = solved_slugs()
    catalog_slugs = {item["slug"] for item in catalog}

    by_pattern = OrderedDict((p, []) for p in PATTERN_ORDER)
    for item in catalog:
        by_pattern.setdefault(item["pattern"], []).append(item)

    total = len(catalog)
    total_solved = sum(1 for item in catalog if item["slug"] in solved)
    pct = (total_solved / total * 100) if total else 0

    lines = []
    lines.append(START_MARKER)
    lines.append("")

    lang_counts = language_counts()
    total_files = sum(lang_counts.values())
    if total_files:
        lines.append("### Language used")
        lines.append("")
        lines.append("| Language | Files | Percentage |")
        lines.append("|---|---|---|")
        for ext, count in sorted(lang_counts.items(), key=lambda kv: -kv[1]):
            name = LANGUAGE_NAMES.get(ext, ext)
            pct_lang = count / total_files * 100
            lines.append(f"| {name} | {count} | {pct_lang:.1f}% |")
        lines.append("")

    lines.append("## Progress tracker")
    lines.append("")
    lines.append(f"**{total_solved} / {total} solved ({pct:.1f}%)**")
    lines.append("")
    lines.append(
        f"![Progress](https://progress-bar.xyz/{total_solved}/?scale={total}&suffix=%20/%20{total}&width=300&progress_color=ffffff)"
    )
    lines.append("")
    for difficulty, color in DIFFICULTY_COLORS.items():
        items = [item for item in catalog if item["difficulty"] == difficulty]
        d_total = len(items)
        d_solved = sum(1 for item in items if item["slug"] in solved)
        d_pct = round(d_solved / d_total * 100) if d_total else 0
        suffix = f"%25%20({d_solved}/{d_total})"
        lines.append(
            f"**{difficulty}**  \n"
            f"![{difficulty}](https://progress-bar.xyz/{d_pct}/?scale=100&suffix={suffix}&width=300&progress_color={color})"
        )
        lines.append("")
    pattern_stats = []
    for pattern in by_pattern:
        items = by_pattern[pattern]
        if not items:
            continue
        s = sum(1 for it in items if it["slug"] in solved)
        t = len(items)
        p = (s / t * 100) if t else 0
        pattern_stats.append((pattern, s, t, p))

    pattern_stats.sort(key=lambda item: (-item[3], -item[1]))
    write_pattern_chart(pattern_stats)
    lines.append(f"![Progress by pattern]({CHART_REL_PATH})")
    lines.append("")

    lines.append("---")
    lines.append("")
    lines.append("## Solutions by pattern")
    lines.append("")
    for pattern in by_pattern:
        items = by_pattern[pattern]
        if not items:
            continue
        s = sum(1 for it in items if it["slug"] in solved)
        t = len(items)
        lines.append(f"<details>")
        lines.append(f"<summary><strong>{pattern}</strong> ({s}/{t})</summary>")
        lines.append("")
        for it in items:
            box = "x" if it["slug"] in solved else " "
            if it["slug"] in solved:
                link = f'[{it["name"]}](<Data Structures & Algorithms/{it["slug"]}>)'
            else:
                link = it["name"]
            lines.append(f"- [{box}] {link}")
        lines.append("")
        lines.append("</details>")
        lines.append("")

    unmapped = sorted(solved - catalog_slugs)
    if unmapped:
        lines.append("<details>")
        lines.append("<summary><strong>Other / unmapped</strong> (not in the NeetCode 250 catalog)</summary>")
        lines.append("")
        for slug in unmapped:
            lines.append(f'- [{slug}](<Data Structures & Algorithms/{slug}>)')
        lines.append("")
        lines.append("</details>")
        lines.append("")

    lines.append(END_MARKER)
    return "\n".join(lines)


def update_readme():
    with open(README_PATH) as f:
        content = f.read()

    section = build_section()

    if START_MARKER in content and END_MARKER in content:
        pattern = re.compile(
            re.escape(START_MARKER) + r".*?" + re.escape(END_MARKER), re.DOTALL
        )
        new_content = pattern.sub(section, content)
    else:
        new_content = content.rstrip() + "\n\n---\n\n" + section + "\n"

    if new_content != content:
        with open(README_PATH, "w") as f:
            f.write(new_content)
        print("README.md updated.")
    else:
        print("README.md already up to date.")


if __name__ == "__main__":
    update_readme()
