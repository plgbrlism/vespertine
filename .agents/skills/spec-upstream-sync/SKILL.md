---
name: spec-upstream-sync
description: Sync the Vespertine fork with Noctalia upstream. Use when the human asks to fetch, merge, or cherry-pick upstream updates without losing Moonflower fork changes.
---

Sync Noctalia upstream into the fork. Preserve Moonflower divergences.

## Load only these

| File | Why |
|---|---|
| `AGENTS.md` | invariants and session protocol |
| `.agents/fork-divergences.md` | ledger of intentional divergence and last synced SHA |
| `moonflower/upstream/00-overview.md` | topology and prior sync decisions |
| `moonflower/vespertine-v5-index.md` | only allowed path into `src/` and `lib/` |

Do not read `src/` or `lib/` unless the path is in the index. If a path is missing, stop and propose `spec-amend`.

## Preconditions

| Check | Rule |
|---|---|
| tree clean | Stop if the tree is dirty. |
| branch `garden` | Stop if the branch is different. |
| no in-progress cherry-pick, merge, or rebase | Stop. |
| record HEAD and ledger last-synced SHA | Do this before the fetch. |

Run `git fetch upstream` only after explicit approval. Record the new `upstream/main` SHA.

## Triage

```bash
git rev-list --reverse <last-synced>..upstream/main --no-merges
git cherry -v garden upstream/main
```

| Class | Rule |
|---|---|
| already-applied | The patch is equivalent, or the same subject has a resolved diff in `garden`. |
| clean | The commit touches no ledger path and no fork-modified file. |
| adapt | The commit touches a ledger path or a fork-modified file. |
| skip | Moonflower design supersedes it, or `moonflower/upstream/*.md` already rejects it. |

Write the decision table to the ledger before you apply anything. Do not apply without approval.

## Apply

| Step | Rule |
|---|---|
| order | Oldest first. Do docs, CI, and i18n. Then do non-overlap code. Then do adapt. |
| clean | Run `git cherry-pick -x`. Stop on a conflict. |
| adapt | Run `spec-design`, get approval, then `spec-edit` one file, `spec-test` one assertion, and `spec-review`. |
| invariants | INV-01, INV-02, PHASE-002, SHP-CLAMP-001, SHP-SCALE-001, SHP-BOUNDS-001, CFG-REFACTOR, MOT-IDLE-001 |
| silent sweep | For each clean pick, diff the touched files against the fork versions. If Moonflower text was lost, mark `needs-customize`. |
| stop | Stop on a conflict in an invariant-bearing file, an index gap, or context over 65% (`spec-handoff`). |

## Verify

| Command | Gate |
|---|---|
| `just build debug` | build |
| `just test debug` | tests |
| `just lint debug` | lint |
| `just format-check` | format |
| `just role-alpha-check` | color roles |

## Record

| Action | Rule |
|---|---|
| ledger | Update the last-synced SHA, date, decisions, and `needs-customize`. |
| WORKLOG | Append one line per edit. Keep it append-only. |
| `moonflower/upstream/*.md` | Refresh through `spec-amend`. |
| `master` | Merge `garden` into `master` only after approval. |
| commit and push | Never without an explicit request. |
