# 7. Color rules

| ID | Rule |
|---|---|
| COL-R-01 | Button variants map to M3 container/on-container ColorRole; AA contrast; no hex |
| COL-R-02 | Panels use `surface_container_*` for tonal depth, no borders |
| COL-R-03 | Expressive scheme is selectable with fallback to existing schemes |
| COL-R-04 | OSD and notifications use `surface_container_high` + `on_surface` |
| COL-R-05 | "color role" in UI strings; "theme" means the `[theme]` subsystem |
| COL-R-06 | `[theme].design_system` is theme-level. When = expressive, settings GUI recommends `[theme].wallpaper_scheme = "moonflower"` (existing user value preserved if set). Palette generation unchanged — UX guidance only. |
| COL-R-07 | Destructive icon actions use `Error` as background and `OnError` as glyph. |
| COL-R-08 | Attached-popup dim overlays use `Shadow` on the host panel surface. |
| COL-R-09 | `[shell.panel].transparency_mode` selects surface-role and hover opacities. Solid: all 1.0. Soft: Surface 0.80, SurfaceContainerLow 0.84, SurfaceContainer 0.88, SurfaceContainerHigh 0.91, SurfaceContainerHighest 0.94, Hover 0.86. Glass: 0.48, 0.52, 0.58, 0.64, 0.70, 0.55. `OnHover` foreground stays opaque; Glass uses a stronger border rim and full-strength panel shadow. |
