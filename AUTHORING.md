# Authoring guide: problem pages

Read this fully before writing a page. Copy the shape of the reference pages:

- `src/content/docs/arrays/hashing/two-sum.mdx` (easy, 3 approaches, viz, note images)
- `src/content/docs/binary-search/on-answer/koko-eating-bananas.mdx` (medium, template section)
- `src/content/docs/stack-queue/monotonic/trapping-rain-water.mdx` (hard, 4 approaches)
- `src/content/docs/two-pointers/variable-window/longest-substring-without-repeating-characters.mdx` (caution box for a bug in my notes)

Source notes (Obsidian vault, read-only): `/data/dsa/dsa-notes`. Images live in `/data/dsa/dsa-notes/zimages/` and are referenced in notes as `![[Pasted image 2026....png]]`.

## Reader and voice

- Reader: a student preparing for coding interviews, comfortable with basic C++, new to this problem.
- Plain words. Short sentences. An everyday picture before jargon. Explain **why**, not just what.
- No filler words ("simply", "obviously", "just", "basically"), no emojis in prose, no "Sure!" / chatty tone.
- The notes are the starting point, not the limit: fix wrong or partial code, add missing approaches, add the problem link, add edge cases. If the note contains a real bug, keep the fix in the code and mention it under *Edge cases & mistakes* (use a `:::caution[Bug that was in my original note]` box only for genuine bugs).
- Never copy the LeetCode statement verbatim. Restate it in your own words, keep constraints that matter.

## File location and name

`src/content/docs/<topic>/<group>/<slug>.mdx` — `<slug>` = kebab-case of the problem name (e.g. `container-with-most-water.mdx`). Topic and group slugs are fixed in `src/data/topics.mjs`; use only the path given in your assignment.

## Frontmatter

```yaml
---
title: Container With Most Water          # problem name as on LeetCode
description: One sentence, what it asks + which approaches the page covers.
lc: 11                                     # LeetCode number; omit if not a LeetCode problem
link: https://leetcode.com/problems/container-with-most-water/   # REQUIRED. LeetCode first; else GFG / Coding Ninjas / takeUforward
gfg: https://www.geeksforgeeks.org/...     # optional second link, only if you are sure the URL is right
difficulty: medium                         # easy | medium | hard (LeetCode's rating; GFG's otherwise)
pattern: Two pointers (opposite ends)      # short
tags: [array, two-pointers, greedy]
amazon: true                               # only if given in your assignment
time: O(n)                                 # best approach
space: O(1)
sidebar:
  order: 3                                 # order inside the group, from your assignment
source: [sliding-window and 2-pointer/2 pointer/Container With Most Water.md]   # vault paths used
---
```

Quote any frontmatter string that contains `: ` (YAML). Only use URLs you are certain exist (LeetCode slug = the problem's URL slug).

## Sections, in this order (use exactly these `##` headings, skip a section only if it truly does not apply)

1. `## Problem` — restated statement, bullet constraints that matter.
2. `## Examples` — table: Input | Output | Why.
3. `## Intuition` — everyday analogy, then the key observation, ideally one bold sentence or a `>` quote with the core formula / invariant.
4. `## Approaches` — one `<Approach>` per approach, brute → better → optimal (2–4 approaches; easy problems may have 1–2):

   ```mdx
   <Approach name="Hash map, one pass" level="optimal" time="O(n)" space="O(n)">

   Idea in 1–3 short paragraphs.

   ```cpp
   // full LeetCode-style function (class wrapper optional), compiles in C++17
   ```

   **Why O(n):** reason.

   </Approach>
   ```

   `level` is `brute` | `better` | `optimal` (or omit for an alternative). Blank line after the opening tag and before the closing tag is required.
5. `## Visualize it` — only if the page has a Stepper (see below). Otherwise use an ASCII / table walkthrough inside the Dry run section instead and omit this heading.
6. `## Dry run` — a markdown table of variable values per step on a small example. Must be correct: trace it by hand or with a quick script.
7. `## Complexity summary` — table: Approach | Time | Space (| Use when).
8. `## Edge cases & mistakes` — bullets.
9. `## Related` — 2–5 bullets with LeetCode links (only URLs you are sure of). Link to pages on this site with relative paths like `/arrays/hashing/two-sum/` when they exist.
10. Note images (if the source note has any): `<NoteFigs figs={[...]} />` at the very end.

Concept pages (e.g. "Linked list basics") use the same voice but free-form sections; still include C++ code and complexity of each operation. They get `difficulty: easy` only if they are a solvable problem; otherwise omit `difficulty` and `link`.

## MDX gotchas (the build fails otherwise)

- `{` and `}` outside code are JavaScript in MDX. Write `` `{2:0}` `` in backticks, never bare `{2:0}`.
- `<` followed by a letter outside code starts a JSX tag: write `a < b` with spaces, or put it in backticks. `<=` is fine in backticks.
- Imports go right after the frontmatter. Path depth from `src/content/docs/<topic>/<group>/x.mdx` is `../../../../components/...`.

```mdx
import Approach from '../../../../components/lesson/Approach.astro';
import NoteFigs from '../../../../components/lesson/NoteFigs.astro';
import Stepper from '../../../../components/viz/Stepper.tsx';
import f1 from '../../../../assets/notes/<slug>-1.png';
```

## Note images

For every `![[Pasted image X.png]]` in the source note(s): copy `/data/dsa/dsa-notes/zimages/Pasted image X.png` to `src/assets/notes/<slug>-<n>.png`, **look at it** (Read tool), and write a short, accurate caption describing what it shows. Skip images that add nothing (blurry, pure webcam, duplicate). External images in notes (e.g. `assets.leetcode.com`) may be linked as normal markdown images.

## Code + tests (required for every page with code)

Create `tests/cpp/<slug>.cpp` containing **every** C++ approach on the page, byte-for-byte the same function bodies (rename functions to avoid clashes, e.g. `brute`, `better`, `optimal`), and a `main()` that:

- asserts all examples on the page (including dry-run inputs),
- where feasible, cross-checks the optimal against brute force on ≥ 1000 random small inputs (`mt19937 rng(<seed>)`),
- prints `<slug> ok`.

Start the file with `#include <bits/stdc++.h>` then `#include <cassert>` then `using namespace std;`. Run `./tests/run.sh` (all tests must pass). For linked-list problems include a tiny `ListNode` struct and build/compare helpers in the test file. For design / class problems, test through the public methods.

## Visualizations (Stepper)

`src/components/viz/Stepper.tsx` plays a list of steps produced by a **trace** (`src/traces/*.ts`). Shapes are in `src/traces/types.ts`: `array` / `array2` (cells + named pointers + tones + window), `bars`, `grid`, `stack`, `queue`, `map`, `vars`, `result`, `line` (highlights a line of the trace's `code`). Read `src/traces/two-sum.ts`, `koko.ts`, `longest-substring.ts` before writing one.

- Write a trace for the problems marked **viz** in your assignment (more if cheap and genuinely helpful).
- File: `src/traces/<slug>.ts`, exporting a `Trace`. The `code` lines must match the optimal approach's C++ on the page exactly.
- Register it **only** in your batch registry file named in your assignment (`src/traces/registry-<batch>.ts`), key = slug. Never edit `src/traces/index.ts`.
- Use on the page: `<Stepper client:visible trace="<slug>" />`, with one line above saying what the colours mean.
- Validate input in `run()` and throw `Error` with a readable message; cap sizes so it fits (≤ 16 cells).

## Checks before you finish

1. `./tests/run.sh` passes.
2. `pnpm build` succeeds (run `pnpm install --offline || pnpm install` once first in a fresh worktree).
3. Every page you wrote shows up in `dist/` (`ls dist/<topic>/<group>/`).
4. Commit on your branch with a plain message like `Add arrays basics problems (18)`. Commit author = the repo's configured git identity. **No `Co-Authored-By`, no "Generated with", no AI attribution anywhere in the commit.**

## Do not touch

`astro.config.mjs`, `src/data/topics.mjs`, any `index.mdx`, `src/traces/index.ts`, `src/components/**` (unless your assignment says so), other batches' files, the existing reference pages. Do not deploy. Do not push.
