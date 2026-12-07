# DSA Notes Site — Plan

Personal DSA notes (Obsidian vault at `/data/dsa/dsa-notes`) turned into a fast, dark, visual site at **https://dsa.vontrix.dev**. Same stack and look as `sysdesign.vontrix.dev`.

---

## 1. Goals

- One page per problem: understand it fully in simple language, without opening the original video or LeetCode.
- Every page has: **problem link**, statement, examples, intuition, **all approaches** (brute → better → optimal), **C++ code**, **dry run**, **time & space** per approach, edge cases, related problems.
- **Visualizations**: interactive step-through (play / prev / next, editable input) for array, bars, grid, stack, linked list, tree, graph problems. Hand-drawn note images reused where they help.
- **Structured by topic → pattern**, not by where I learned it (`pratyush/`, `sdot/`, `neetcode 250/` folders are merged into proper topics, duplicates merged into one page).
- Notes vault stays the source of truth for what I studied; site content is the polished rewrite.

## 2. Stack (reuse sysdesign)

| Layer | Pick |
|---|---|
| Framework | Astro + Starlight (MDX, sidebar, Pagefind search, TOC) |
| Viz | React islands (`client:visible`), plain SVG + CSS transitions |
| Code | Expressive Code, C++ primary (`<Tabs>` for Java/Python later if wanted) |
| Images | Copied from `zimages/` → `src/assets/notes/`, optimized by Astro (`sharp` → webp) |
| Hosting | devdoq (nginx static) `/var/www/dsa`, deploy = `scripts/deploy.sh` (build + rsync) |
| DNS / TLS | Cloudflare A record `dsa` → devdoq, **proxied**; zone SSL = strict → certbot origin cert |

## 3. Information architecture

```
/                       Home: topic grid, counts, "how to pick a pattern"
/start/                 How to use, pattern picker, complexity cheat sheet, C++ STL cheat sheet
/problems/              All problems: one table, filter by topic / pattern / difficulty
/<topic>/               Topic overview: patterns in it, template code, problem list
/<topic>/<pattern>/<problem>/   Problem page
```

### Topics → patterns (sidebar)

| # | Topic (`slug`) | Patterns / groups | Sources in vault |
|---|---|---|---|
| 1 | Arrays & Hashing (`arrays`) | basics, hashing, prefix sum, Kadane / Moore, matrix | `arrays/`, `hashmap/`, `neetcode 250/arrays`, `pratyush/patterns/Hash map` |
| 2 | Two Pointers & Sliding Window (`two-pointers`) | opposite ends, same direction, fixed window, variable window, exactly-K | `sliding-window and 2-pointer/`, `neetcode 250/2 pointer`, `pratyush/slow fast`, patterns |
| 3 | Binary Search (`binary-search`) | classic / bounds, rotated, on answer | `Binary Search/` |
| 4 | Linked List (`linked-list`) | basics (singly, doubly), fast & slow, reversal, merge / dummy | `Linked List/`, `sdot/` LL problems |
| 5 | Stack & Queue (`stack-queue`) | implementations, matching / simulation, monotonic | `Stack and Queue/`, `neetcode 250/stack`, `sdot/` |
| 6 | Recursion & Backtracking (`recursion`) | basics, backtracking | `recursion/`, `sdot/` |
| 7 | Bit Manipulation (`bits`) | basics, XOR tricks, subsets | `Bit Manipulation/` |
| 8 | Greedy & Intervals (`greedy`) | sort & pick, jumps, intervals | `greedy algo/`, `pratyush/merge intervals` |
| 9 | Trees (`trees`) | traversals, DFS problems, views, BST | `Binary Tree/`, `Binary search tree/` |
| 10 | Graphs (`graphs`) | representation, BFS/DFS, multi-source BFS, topo sort | `Graph/` |
| 11 | Dynamic Programming (`dp`) | intro, 1D, grid, knapsack | `dp/` |
| 12 | Design (`design`) | LRU cache, min stack, queue↔stack | `hashmap/LRU`, `Stack and Queue/` |
| 13 | Math & Strings (`math`) | digits, simulation, daily questions | `Daily Question/`, `sdot/` misc |

Not published: company OA trackers / reports (`Amazon *`, `Capgemini *`, `.xlsx`), `.trash`, empty notes.
`Pattern Cheat Sheet.md` → feeds pattern picker + topic overview tables (to-do problems shown as links, unsolved).

## 4. Problem page template

Frontmatter drives the header (no hand-made badges):

```yaml
---
title: Trapping Rain Water
lc: 42                       # LeetCode number (optional)
link: https://leetcode.com/problems/trapping-rain-water/
gfg: https://www.geeksforgeeks.org/...      # optional extra link
difficulty: hard             # easy | medium | hard
pattern: Monotonic stack / two pointers
tags: [array, two-pointers, stack, prefix-max]
amazon: true                 # ⭐ Amazon-tagged
sidebar: { order: 6 }
---
```

Sections (fixed order, skip what does not apply):

1. **Header** (auto): difficulty, LC #, *Solve on LeetCode ↗*, pattern chips, ⭐
2. **Problem** — statement in plain words + constraints that matter
3. **Examples** — input / output / why
4. **Intuition** — everyday picture first, then the key observation
5. **Approaches** — each in an `<Approach>` card: idea → C++ code → complexity (+ why)
6. **Visualize it** — interactive stepper on the optimal approach, editable input
7. **Dry run** — table of variable states per step
8. **Complexity summary** — table across approaches
9. **Edge cases & mistakes**
10. **Related problems**
11. **From my notes** — original hand-drawn images (collapsible) where useful

## 5. Visualization components

Generic renderer + per-problem trace functions (pure TS, run in the browser, so input is editable):

| Component | Shows | Used by |
|---|---|---|
| `Stepper` | play / pause / prev / next / speed, step note, variables panel | everything |
| `ArrayView` | cells with indices, named pointers (l, r, mid, i, j), highlighted ranges / window | two pointers, sliding window, binary search, arrays |
| `BarsView` | histogram bars + water / fill overlay | trapping rain water, histogram, stocks |
| `GridView` | 2D cells with colors per state | islands, rotten oranges, matrix |
| `StackView` / `QueueView` | vertical stack, horizontal queue | stack, monotonic stack, BFS |
| `ListView` | nodes + arrows + pointers (slow, fast, prev, curr) | linked list |
| `TreeView` | binary tree with node highlight + traversal output | trees, BST |
| `GraphView` | nodes/edges, visited / queue state | graphs, topo sort |

Traces live in `src/traces/<problem>.ts` and return `Step[]` (`{ state, pointers, highlight, vars, note }`). Registry maps name → trace so MDX passes only a string + input (serializable props).

## 6. Phases

| Phase | Scope | Status |
|---|---|---|
| 0 | Plan, repo, scaffold (theme, header, home), DNS + nginx + TLS, deploy script | now |
| 1 | Components: ProblemHeader, Approach, Complexity, Stepper + Array / Bars / Grid / Stack views; 5 exemplar pages (Two Sum, Trapping Rain Water, Koko, Rotten Oranges, Longest Substring w/o Repeat); start pages; /problems index | now |
| 2 | Arrays & Hashing, Two Pointers & Sliding Window | next |
| 3 | Binary Search, Stack & Queue, Linked List (+ ListView) | |
| 4 | Trees + BST (+ TreeView) | |
| 5 | Graphs (+ GraphView), Greedy & Intervals | |
| 6 | Recursion & Backtracking, Bits, DP, Design, Math | |
| 7 | Polish: progress tracking (localStorage ✓ per problem), pattern picker quiz, view counter, sitemap | |

Per phase: rewrite each note (fix wrong / partial code, add missing approaches + links), build, check pages, deploy.

## 7. Quality rules

- Code compiles (C++17) and passes the problem's examples — checked with `g++` + small test harness before publishing.
- Plain language: short sentences, an analogy before jargon, no "simply / obviously".
- Every problem links to its source (LeetCode first, GFG/Coding Ninjas when not on LeetCode).
- Complexity always says **why** (e.g. "each index enters and leaves the stack once → O(n)").
