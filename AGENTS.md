# Moonflower Fork - Agent Rules

This is a solo fork of Noctalia v5. Moonflower is its design language.
Make changes additive in `lib/`.
Branch: `master` for the product. Branch: `garden` for upstream sync.
The specification lives in `moonflower/spec/`.

## The one rule that overrides everything

**Never read `src/` or `lib/` except through `moonflower/vespertine-v5-index.md`.**
If a needed file is not in the index, stop and report. Do not guess a path.

## Invariants (must hold in every edit)

### Architecture
- INV-01: `lib/` never includes `src/`. `lib/render` draws generic primitives only.
- INV-02: Shell and widget code never creates raw scene nodes. Controls own them.
- INV-03: Keep the phases strict. Tick in PrepareFrame. Sync state in Update. Compute geometry in Layout. Paint only in Render.
- INV-04: Do not change the layout or the scene graph during Render.
- INV-05: Keep panel and bar policy in the shell. Shader enums carry no policy names.
- INV-06: Keep Palette, ColorRole, and ColorSpec in `lib/ui/palette.h` and `lib/ui/style.h`.
- INV-07: Keep the config schema in `src/config/config_types.*`. Keep overrides in `config_overrides.cpp`. The GUI writes `settings.toml`. Runtime state goes to `state.toml` through StateStore.
- INV-08: Plugins are trusted Luau composition only. They have no renderer or animation-core access.
- INV-09: Setters schedule with requestUpdate, requestLayout, requestRedraw, or requestFrameTick. Never rebuild synchronously.

### Motion
- PHASE-001: Springs tick in PrepareFrame. They retarget in Update. Geometry is computed in Layout. The shader reads resolved uniforms in Render.
- PHASE-002: Spatial changes (position, size, radius, morph amount) call requestFrameTick. A discrete style switch calls requestLayout. Color, opacity, and elevation changes call requestRedraw.
- MOT-SPRING-001: Springs use damping ratio ζ and mass 1. If AnimationManager uses absolute damping, convert with `c = 2·ζ·√k`.
- MOT-INT-001: Use closed-form damped-spring integration. Do not sample easing curves. State is (x, v, target, t_since_retarget). A retarget preserves (x, v).
- MOT-DT-001: PrepareFrame clamps dt to 32 ms.
- MOT-IDLE-001: The shell has zero wakeups at idle. A spring snaps and stops requestFrameTick when |x−target|<εx and |v|<εv.
- MOT-REDUCE-001: `[motion].reduce=true` sets ζ=1.0 for every spatial token. It keeps stiffness. It disables choreography delays.
- MOT-SCHEME-001: On a scheme change, in-flight springs retarget to the same target with the new parameters. They preserve (x, v).

### Shape
- LIB-001: MotionScheme, SpringToken, ShapeName, ShapeProfile, and ShapeController live in `lib/`. Shell config maps tokens. It never redefines them.
- SHP-EXT-001: Shape extends the generic rect primitive in `lib/render/programs/`. No shell-only RenderExtension.
- REF-001: The ShapeName list matches the reference `ShapeName.ts` exactly. It has 35 names and no `scallop`.
- SHP-CLAMP-001: Clamp the corner radius to [0, min(w,h)/2]. Clamp the morph `amount` to [0,1]. Only position and size may overshoot.
- SHP-DAMAGE-001: The damage rect includes spring overshoot beyond the rest rect.
- SHP-SCALE-001: Radii and shape uniforms are logical px multiplied by output scale. Verify them at 1.25× and 1.5×.
- SHP-BOUNDS-001: Outer bounds stay fixed during a press morph. Only radii animate. Recompute padding to preserve the label.

### Settle epsilons (defaults)

| Quantity | εx | εv |
|---|---|---|
| Position/size/radius | `0.5/scale` logical px | `1.0/scale` px/s |
| Morph amount | 0.001 | 0.001 /s |
| Color/opacity | 0.002 | 0.002 /s |

## File map

| File | Purpose |
|---|---|
| `moonflower/spec/01-gates.md` | VG-00..VG-08 |
| `moonflower/spec/04-motion.md` | Motion tokens |
| `moonflower/spec/05-shape.md` | Shape model |
| `moonflower/spec/05-work-mvp.md` | MVP work items |
| `moonflower/spec/05-work-p2.md` | P2 work items |
| `moonflower/spec/05-work-p3.md` | P3 + Opt work items |
| `moonflower/spec/06-config.md` | Config schema |
| `moonflower/spec/07-color.md` | Color rules |
| `moonflower/spec/08-tests.md` | Test matrix |
| `moonflower/spec/09-milestones.md` | M0..M6 |
| `moonflower/spec/10-risks.md` | Risks + DoD |
| `moonflower/spec/12-revisions.md` | Revision log |
| `moonflower/vespertine-v5-index.md` | Subsystem → file map (replaces ARCHITECTURE.md) |
| `moonflower/facts/VG-NN-*.md` | Per-gate evidence |
| `moonflower/WORKLOG.md` | Append-only edit log |
| `.agents/fork-divergences.md` | Intentional-divergence ledger + last-synced upstream SHA |

## Skills index

| Skill | When | Produces |
|---|---|---|
| spec-bootstrap | Cold start or resume after handoff | Session state summary |
| spec-verify | Run one VG gate | `moonflower/facts/VG-NN-*.md` |
| spec-kickoff | Start a milestone | Ordered work-item plan |
| spec-design | Design one work item. Do not edit. | Interfaces + files + tests |
| spec-edit | Edit ONE file toward ONE work item | Minimal diff |
| spec-test | Fix ONE failing assertion | Fix diff |
| spec-review | Review the diff against invariants | Pass/fail table |
| spec-handoff | Before context clears | ≤400-word handoff block |
| spec-amend | Propose a spec or index amendment | Diff + impact list |
| spec-upstream-sync | Fetch and cherry-pick upstream with the Moonflower divergence guard | Sync decision table + updated ledger |

## Session protocol

1. New session: run `spec-bootstrap`. Do nothing else until the human reviews it.
2. Context >65%: run `spec-handoff`. The human clears the context. Resume with `spec-bootstrap` and the handoff block.
3. Before the first work item of a milestone: blocking VGs must have `moonflower/facts/VG-NN-*.md` with `Verdict: pass`.
4. Per work item: run `spec-design`. The human approves. Then run `spec-edit` per file, `spec-test` per assertion, and `spec-review` on the diff.
5. Amend the spec only with `spec-amend`.

## Hard rules

- One file per `spec-edit` turn. Multi-file edits are a bug.
- Read files with an explicit `read <path>`. Do not use glob, grep, or `@`.
- Never modify `ARCHITECTURE.md`.
- Never modify `moonflower/spec/*.md` directly. Use `spec-amend`.
- `moonflower/WORKLOG.md` is append-only.
- Never read spec files that are not on the active skill's load list.
- Never load `moonflower/spec/10-risks.md` unless the human asks for it.
- If a needed file is not in `moonflower/vespertine-v5-index.md`, stop and report.
