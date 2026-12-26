# Moonflower Roadmap

Short-lived list for upstream architectural work that the fork deferred or skipped. Delete each row when it is done. Delete this file when the table is empty.

## Guard rules

- Keep Moonflower design choices. Do not change palette roles, shadow roles, motion defaults, shape radii, density presets, or the config UX.
- Apply non-design upstream changes unless they conflict with a Moonflower invariant or an existing fork choice.
- Do not rename public compatibility strings. Keep IPC verbs, config keys, plugin API names, and runtime environment variables.
- Use one work item per change. Do not bundle unrelated upstream commits.

## Deferred or skipped architecture

| Item | Upstream commits | Why deferred | Design impact | Action | Status |
|---|---|---|---|---|---|
| Capture refactor | `71d8fa4c0`, `7c6dd914d`, `b680c086b`, `8bad26b02`, `8d0b311c9`, `454e206eb` | Fork capture path diverged. Large state-machine conflicts. | None. Capture is not a Moonflower surface. | Applied capture cluster and Umbriel screen capture v1. Dropped color-picker hunks absent from fork. | Done |
| Template tile unification | `f571fccfa` | Fork keeps its own template store tile and settings summary/browse UX. | Medium. Upstream inline grid changes Moonflower settings layout. | Rejected. Keep fork settings UX and tile helpers. | Rejected |
| Segmented button RTL corners | `eb26a8620` | Fork Button computes grouped radii from row position. | None. | Obsolete. Fork `Flex::applyRowGroupingRow` already handles RTL row positions. | Obsolete |
| Render text-scale plumbing | `42d39b416` | Explicit text-scale and buffer-scale plumbing was dropped pending renderer support. | Low. | Applied logical-to-buffer scale lock. Kept fork font-size text scale in draw calls. | Done |

## Keep skipped by design

| Upstream commit | Reason |
|---|---|
| `713f38e6e` | Moonflower owns focus, selection, and hover color roles. |
| `52bfe4476` | Moonflower palettes own shadow roles. |
| `419882e4a` | Replaces vendored Material Color Utilities. Moonflower palette generation depends on it. |
| `2feffcaf0` | Rescales corner radii with the removed corner-radius slider UX. Moonflower uses shape presets. |
| `e0a437411` | Upstream version bump. Fork owns `VERSION`. |
