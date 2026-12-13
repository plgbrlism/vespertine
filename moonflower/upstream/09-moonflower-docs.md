# Upstream diff — Moonflower docs and skills

| Path | Δ | Change |
|---|---|---|
| `AGENTS.md` | +102 new | Fork agent rules, invariants, spec workflow, file-map rule (`moonflower/vespertine-v5-index.md`) |
| `.agents/skills/spec-*.md` | +298 new | 10 skills: bootstrap, verify, kickoff, design, edit, test, review, handoff, amend, plus caveman helpers |
| `moonflower/spec.md` | +285 new | Full rev5 spec, rev8 appended |
| `moonflower/spec/*.md` | +319 | Gates, motion, shape, work tiers, config, color, tests, milestones, risks, revisions |
| `moonflower/facts/VG-*.md` | +105 | Gate evidence (VG-00,01,02,07,08,09); VG-09 amended post-exposure |
| `moonflower/WORKLOG.md` | +70 | Edit log; git history appended through d10812ce1 |
| `moonflower/spec/*`, `moonflower/upstream/*`, `moonflower/vespertine-v5-index.md` | rev9 | Document UI polish pass; direct maintainer bulk update per approval |
| `moonflower/vespertine-v5-index.md` | +106 | Subsystem → file map, replaces ARCHITECTURE.md for reads |

These documents are fork-only. The upstream branch has no `moonflower/` tree and no spec workflow. Per AGENTS.md, spec changes normally go through `spec-amend`; rev8 was applied as an explicit maintainer-directed bulk update.

## Refresh 2026-11-20

| Change | Detail |
|---|---|
| Branch topology | `master` product, `garden` staging, `upstream/noctalia` mirror |
| Remote topology | `origin` = `plgbrlism/vespertine`, `upstream` = `noctalia-dev/noctalia` |
| Scope | all 10 `moonflower/upstream/*.md` pages audited |
| Spec files | untouched |
