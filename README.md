# dsa

My DSA notes as a site: one page per problem, plain-language explanation, every approach in C++, dry runs, complexity, and step-through visualizations you can run on your own input.

Live: https://dsa.vontrix.dev

## Stack

Astro + Starlight (MDX, Pagefind search), React islands for the visualizer, nginx on a VPS behind Cloudflare.

## Layout

```
src/data/topics.mjs          topics -> groups (patterns); drives sidebar + folders
src/content/docs/<topic>/<group>/<problem>.mdx
src/traces/<problem>.ts      step generators for the visualizer (registered in src/traces/index.ts)
src/components/viz/Stepper.tsx   generic step-through player (array, bars, grid, stack, queue, map, code)
src/components/lesson/       Approach card, NoteFigs (hand-drawn images from my notes)
tests/cpp/                   every C++ solution, asserted on examples + random cross-checks
```

## Commands

```
pnpm dev                 # local dev server
./tests/run.sh           # compile + run all C++ tests
./scripts/deploy.sh      # tests, build, rsync to the server
```

See PLAN.md for the roadmap.
