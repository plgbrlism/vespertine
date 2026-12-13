# Upstream diff — overview

Current branch topology and patch status for the vespertine fork against noctalia upstream.

| Field | Value |
|---|---|
| Upstream remote | `upstream` = `noctalia-dev/noctalia` |
| Upstream ref | `upstream/main` at `e5c771ee5` |
| Product branch | `master` at `26db0495a`, tracks `origin/master` |
| Product remote | `origin` = `plgbrlism/vespertine`, default `master` |
| Staging branch | `garden` at `8a599da1f`, tracks `origin/garden` |
| Upstream mirror | `upstream/noctalia` at `230768446`, tracks `upstream/main` |
| Last synced SHA | `e5c771ee5`, recorded in `.agents/fork-divergences.md` |
| Merge base (garden vs upstream) | `76637f9d4` |
| Raw compare, master vs upstream | 283 ahead, 305 behind |
| Raw compare, garden vs upstream | 312 ahead, 305 behind |

| Patch status of upstream vs garden (`git cherry`) | Count |
|---|---:|
| Patch-equivalent | 155 |
| Patch-different, including resolved cherry-picks | 137 |

This directory decomposes the fork diff by subsystem. Narrative rationale lives in `moonflower/spec.md` and `moonflower/spec/12-revisions.md`.

| Page | Scope |
|---|---|
| `01-animation-motion.md` | Spring engine, token resolver, motion service, frame loop |
| `02-ui-controls.md` | Button, flex, segmented, stepper, toggle, slider, Style tokens |
| `03-config.md` | Config types, schema, overrides, migrations, app services |
| `04-panel-system.md` | Panel reveal variants and attached/detached chrome |
| `05-shell-surfaces.md` | Bar, dock, control center, launcher, OSD, tooltip, wallpaper and other shell surfaces |
| `06-settings.md` | Settings window, sheets, sidebar, registry |
| `07-theme-color.md` | M3 scheme exposure, palette generation, translations |
| `08-tests.md` | New test suites added by the fork |
| `09-moonflower-docs.md` | AGENTS.md, spec skills, Moonflower specs/facts/worklog |

Raw ahead/behind counts commit hashes. Cherry-picks create new hashes, so the numbers overstate unique work. Patch status is the useful signal.

Generated 2026-12-06. Updated 2026-12-13. Last upstream sync reached `e5c771ee5`; use `.agents/fork-divergences.md` last-synced SHA, not ahead/behind counts, to find new work.
