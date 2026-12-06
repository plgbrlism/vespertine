---
name: spec-upstream-sync
description: Sync the vespertine fork with noctalia upstream. Use when asked to fetch, merge, or cherry-pick upstream updates without losing M3E fork changes.
---

Sync noctalia upstream into the fork, preserving M3E divergences.

## Load only these

| File | Why |
|---|---|
| `AGENTS.md` | invariants and session protocol |
| `.agents/fork-divergences.md` | ledger of intentional divergence and last synced SHA |
| `m3e/upstream/00-overview.md` | topology and prior sync decisions |
| `m3e/noctalia-v5-index.md` | only allowed path into `src/` and `lib/` |

Do not read `src/` or `lib/` unless the path is in the index. If missing, stop and propose `spec-amend`.

## Preconditions

| Check | Rule |
|---|---|
| tree clean | stop if dirty |
| branch `garden` | stop otherwise |
| no in-progress cherry-pick, merge, or rebase | stop |
| record HEAD and ledger last-synced SHA | required before fetch |

Run `git fetch upstream` only after explicit approval. Record the new `upstream/main` SHA.

## Triage

```bash
git rev-list --reverse <last-synced>..upstream/main --no-merges
git cherry -v garden upstream/main
```

| Class | Rule |
|---|---|
| already-applied | patch-equivalent, or same subject with resolved diff already in `garden` |
| clean | no ledger path and no fork-modified file touched |
| adapt | touches a ledger path or a fork-modified file |
| skip | superseded by M3E design, or already rejected in `m3e/upstream/*.md` |

Write the decision table to the ledger before applying anything. No apply without approval.

## Apply

| Step | Rule |
|---|---|
| order | oldest first, docs/CI/i18n, then non-overlap code, then adapt |
| clean | `git cherry-pick -x`; stop on conflict |
| adapt | `spec-design` -> approve -> `spec-edit` one file -> `spec-test` one assertion -> `spec-review` |
| invariants | INV-01, INV-02, PHASE-002, SHP-CLAMP-001, SHP-SCALE-001, SHP-BOUNDS-001, CFG-REFACTOR, MOT-IDLE-001 |
| silent sweep | for each clean pick, diff touched files against fork versions; if M3E text was lost, mark `needs-customize` |
| stop | conflict on invariant-bearing file, index gap, or context over 65% (`spec-handoff`) |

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
| ledger | update last-synced SHA, date, decisions, and `needs-customize` |
| WORKLOG | append one line per edit, append-only |
| `m3e/upstream/*.md` | refresh via `spec-amend` |
| `master` | merge `garden` -> `master` only after approval |
| commit and push | never without explicit request |
