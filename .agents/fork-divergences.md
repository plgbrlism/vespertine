# Fork divergence ledger

Source of truth for intentional Moonflower divergences. Read before resolving any upstream conflict.

## State

| Field | Value |
|---|---|
| Fork branch | `garden`, tracks `origin/garden` |
| Product branch | `master`, tracks `origin/master` |
| Upstream ref | `upstream/main` |
| Upstream remote | `noctalia-dev/noctalia` |
| Last synced SHA | `b6a727bcd` (2026-12-22) |
| Previous synced SHA | `0018fbb1c` (2026-12-18) |
| Merge base | `76637f9d4` |
| Last reviewed | 2026-12-22 |
| Method | `git cherry-pick -x` + ledger SHA; merge-base stays stale by design |

Cherry-picks do not move the merge base. Use the last-synced SHA, not ahead/behind counts, to find new work.

## Divergences

| Path | Moonflower divergence | Invariants | Upstream commits | Disposition | Last reviewed |
|---|---|---|---|---|---|
| `lib/ui/controls/button.{h,cpp}` | press morph radii, asymmetric rest radii, clamp, scale plumbing | SHP-CLAMP-001, SHP-SCALE-001, PHASE-002 | `83b42809f`, `7111f2f4`, `2feffcaf` | adapt `83b42809f`, skip others | 2026-12-06 |
| `lib/ui/controls/slider.{h,cpp}`, `range_slider.{h,cpp}`, `lib/ui/builders.cpp` | Moonflower XS 7-Box layout, stop dots, `setScale()` | SHP-SCALE-001, INV-02 | none new | preserve | 2026-12-06 |
| `lib/ui/controls/toggle.{h,cpp}`, `checkbox.{h,cpp}` | animated halo, centered glyph, state layer | PHASE-002, INV-02 | none new | preserve | 2026-12-06 |
| `lib/ui/controls/input.cpp` | fork text path | PHASE-002, INV-02 | `c00c210fc`, `293c62657` | adapt | 2026-12-06 |
| `lib/ui/controls/segmented.{h,cpp}` | separators removed, tab/ghost palettes | INV-02 | `66e7d017d` | adapt | 2026-12-06 |
| `lib/ui/style.{h,cpp}`, `lib/ui/palette.h` | DesignSystem, Density, corner shape, M3 palette | INV-06, CFG-REFACTOR | `2feffcaf`, `c1249d5d` | skip | 2026-12-06 |
| `lib/render` fractional scale | scale plumbing and pixel-grid snapping | SHP-SCALE-001, INV-01 | `42d39b416`, `91d4a386e`, `8ed1da7a9`, `893de5260` | adapt | 2026-12-06 |
| `lib/render` blur, `src/shell/panel/panel_manager.cpp` | compositor blur aligned with reveal transform | INV-03, INV-04, PHASE-002 | `3ac0dd640`, `95540308b`, `ee0d1004a` | adapt | 2026-12-06 |
| `src/config/*`, `src/app/application_services.cpp` | `[motion]`, `[accessibility]`, `[shell]`, migration v24 | INV-07, INV-09, CFG-REFACTOR | `2f3e3c4f`, `c1249d5d` | skip | 2026-12-06 |
| `src/shell/bar/bar.cpp` | smart layer option, motion migration, null-config guard | INV-02, PHASE-002 | `184d2a156`, `96f4227fe`, `a81e34e7` | adapt `184d2a156`, `a81e34e7` already applied | 2026-12-06 |
| `src/shell/control_center/tabs/*` | control center redesign, forecast alignment, Wi-Fi rows | INV-02 | `6246c873c`, `9887f3d45`, `79f78cf6` | adapt; `79f78cf6` already applied | 2026-12-06 |
| `src/shell/dock/*` | dock model and magnification changes | INV-02 | `0d4a48d1b`, `ee0d1004a` | adapt | 2026-12-06 |
| `src/scripting/plugin_*` | INV-08 plugin trust boundary, lint tolerances | INV-08 | `32a05d256`, `2ddbb8b64`, `66e7d017d`, `2b5d1517a` | adapt; `2b5d1517a` already applied | 2026-12-06 |
| `src/theme/*`, `assets/templates/*` | M3 palettes and protected atomic writes | INV-06 | `87c63f1cc`, `8535e35c8`, `d2909a2d6` | adapt; `d2909a2d6` already applied | 2026-12-06 |
| `moonflower/`, `.agents/`, `AGENTS.md` | spec workflow, facts, skills, upstream docs | none | none | fork-only, never merge | 2026-12-06 |

## Needs-customize queue

| Upstream SHA | Subject | Path | Reason |
|---|---|---|---|
| `d2909a2d6` | fix(theme): support protected outputs while preserving atomic writes | `src/theme/*` | already applied as `4445da548`, verify then skip |
| `2b5d1517a` | feat(plugins): make plugins lint report what the manifest loader tolerates | `src/scripting/plugin_lint.*` | already applied as `345e51b66`, verify then skip |
| `4ac6ff818` | chore(flake): update flake.lock | `flake.lock` | already applied with resolved diff, verify then skip |
| `58c4cb1cc` | chore: i18n update | `assets/translations/*` | already applied with resolved diff, verify then skip |
| `42d39b416` | fix(render): lock logical-to-buffer scale during fractional-scale resizes | `lib/render/*` | SHP-SCALE-001 |
| `91d4a386e` | fix(render): skip buffer-pixel snapping during scale transforms | `lib/render/*` | SHP-SCALE-001 |
| `3ac0dd640` | fix(blur): fit blur regions to the drawn shape | `lib/render/*` | panel reveal blur |
| `95540308b` | fix(blur): keep effect object for empty blur regions | `lib/render/*` | panel reveal blur |
| `ee0d1004a` | fix(dock): keep empty blur region while auto-hidden | `src/shell/dock/*` | dock blur state |
| `83b42809f` | fix(ui): draw button badges opaque | `lib/ui/controls/button.cpp` | Moonflower button redesign |
| `c00c210fc` | fix(ui): preserve selection and undo history across Input preedit | `lib/ui/controls/input.cpp` | fork text path |
| `293c62657` | fix(ui): center caret of empty centered Input | `lib/ui/controls/input.cpp` | fork text path |
| `66e7d017d` | feat(plugins): expose ui.segmented exclusive button group to luau | `src/scripting/*`, `lib/ui/controls/segmented.cpp` | INV-08, Moonflower segmented |
| `6246c873c` | refactor(control-center): make Wi-Fi rows collapsible | `src/shell/control_center/tabs/network_tab.cpp` | fork control center |
| `9887f3d45` | feat(network): edit Wi-Fi autoconnect priority | `src/shell/control_center/tabs/network_tab.cpp` | fork control center |
| `184d2a156` | fix: guard Bar::reload() against null ConfigService | `src/shell/bar/bar.cpp` | fork bar wiring |
| `28af2135e` | fix(wallpaper): scope favorite theme overrides | `src/config/config_overrides.cpp` | 4 conflicts, INV-07 |
| `ea8902243` | feat(launcher): add a Start Menu layout | `src/shell/launcher/launcher_panel.cpp` | 10 conflicts |
| `b836a9920` | fix(render): keep queued frames cancellable | `lib/render/animation/animation_manager.cpp` | spring tick core |
| `94a91443a` | fix(render): keep images synced with texture reloads | `lib/render/core/async_texture_cache.*`, `lib/ui/controls/image.cpp` | 11 conflicts |
| `eb5fdb2fb` | chore(toolkit): describe behavior without naming consumers | `lib/ui/palette.h`, `lib/ui/style.h`, `lib/wayland/*` | 6 conflicts, INV-06 |
| `7c6dd914d` | perf(capture): request screenshots from all monitors concurrently | `src/capture/screenshot_service.*` | 10 conflicts, capture redesign |
| `b680c086b` | feat(capture): integrate native Umbriel screenshots and region selection | `src/capture/screenshot_service.*` | 5 conflicts, `CaptureBatch` replaces the fork batch model |

## Triage 2026-12-06

66 commits after `d7f9a82d1`, synced through `b27a87ee4`. All decisions applied.

| Class | Count | Action |
|---|---:|---|
| APPLIED | 4 | verify pair, skip |
| SKIP | 1 | superseded by applied fork commit |
| CLEAN | 4 | `git cherry-pick -x` |
| I18N | 4 | merge by key, fork catalogs modified |
| DOC | 15 | cherry-pick if docs/CI only, no `moonflower/` paths |
| ADAPT | 37 | `spec-design` -> approve -> edit -> test -> review |
| FINAL | 1 | flake.lock bump after first fetch, applied last |

| SHA | Class | Subject |
|---|---|---|
| `e7e434e5e` | DOC | docs: better splitting in subpages |
| `e0edd282b` | ADAPT | fix(control-center): decode home media art at its drawn size |
| `f910857fe` | SKIP | Revert "fix(theme): write template outputs atomically" |
| `5777a370c` | DOC | docs(shell): remove "moved to" sections |
| `d2909a2d6` | APPLIED | fix(theme): support protected outputs while preserving atomic writes |
| `17e51bdbc` | I18N | i18n: update + new swedish translation |
| `c00c210fc` | ADAPT | fix(ui): preserve selection and undo history across Input preedit (#5567) |
| `293c62657` | ADAPT | fix(ui): center the caret of an empty centered Input |
| `87c63f1cc` | ADAPT | feat(theme): support for dark and light theme in a single template |
| `42d39b416` | ADAPT | fix(render): lock logical-to-buffer scale during fractional-scale resizes |
| `8ed1da7a9` | ADAPT | fix(wayland): set viewport source only with a matching buffer |
| `e8061a1a6` | ADAPT | perf: share wallpaper textures and icon plans, free idle GPU and launcher memory |
| `2b5d1517a` | APPLIED | feat(plugins): make `plugins lint` report what the manifest loader tolerates |
| `4ac6ff818` | APPLIED | chore(flake): update flake.lock |
| `646d6a15a` | ADAPT | fix(wallpaper): keep KDE transitions above Plasma desktop |
| `83b42809f` | ADAPT | fix(ui): draw button badges opaque |
| `893de5260` | ADAPT | fix(wayland): match viewport source crop to the swapped EGL buffer |
| `e02e6176f` | I18N | i18n: add Thai (th) catalog and language option |
| `3344e3df6` | ADAPT | fix(launcher): close on repeated panel-toggle with context |
| `9821cc374` | ADAPT | feat(virtual-grid): add a horizontal content inset that counts as background |
| `66e7d017d` | ADAPT | feat(plugins): expose ui.segmented exclusive button group to luau (#5525) |
| `b32f18bed` | ADAPT | fix(desktop-widgets): route keys to focused editor surface (#5597) |
| `9887f3d45` | ADAPT | feat(network): edit Wi-Fi autoconnect priority from the Network tab |
| `feeb7afb3` | CLEAN | fix(i18n): return empty text for an empty key |
| `59732700a` | ADAPT | settings: default plugin store sort to most recommended, show spinner while catalog loads |
| `6246c873c` | ADAPT | refactor(control-center): make Wi-Fi rows collapsible like Bluetooth devices |
| `65ad12fde` | ADAPT | feat(ui): support sections in virtual grids |
| `91d4a386e` | ADAPT | fix(render): skip buffer-pixel snapping during scale transforms (#5593) |
| `8535e35c8` | ADAPT | perf(theme): apply templates after the wallpaper transition finishes |
| `954c74ef5` | DOC | docs(security): add trusted maintainer signing key |
| `d8a0204aa` | ADAPT | docs(README): link maintainers |
| `be84266f1` | DOC | ci(release): enforce approved OpenPGP tag signatures |
| `08c4d5094` | DOC | chore: just format |
| `32a05d256` | CLEAN | fix(plugins): match installed plugins by manifest id, not repo subdir |
| `9c0d842d5` | ADAPT | fix(screenshot): make annotation Copy and Save finish the delivery |
| `8e6569162` | ADAPT | feat(text): rasterize color markup in full color |
| `11159d153` | ADAPT | feat(ui): add body-size text option to ContextMenuControl |
| `58c4cb1cc` | APPLIED | chore: i18n update |
| `576f71171` | I18N | i18n: add missing config-get and config-set action strings |
| `a9e812ed7` | I18N | i18n: translate glyph picker categories |
| `ee0d1004a` | ADAPT | fix(dock): keep an empty blur region while auto-hidden (#5545) |
| `95540308b` | ADAPT | fix(blur): keep the effect object for empty blur regions and release it only when compositor blur is off |
| `3ac0dd640` | ADAPT | fix(blur): fit blur regions to the drawn shape instead of rounding outward |
| `2ade1c4a6` | ADAPT | fix(i18n): retain catalogs through process teardown |
| `6d69f39cd` | ADAPT | fix(settings): size picker rows to fit their text |
| `8edd53891` | ADAPT | ui(settings): simplify widget picker rows |
| `6529ee274` | DOC | docs(installation): update aerynOS moss guidance |
| `2ddbb8b64` | ADAPT | fix(plugins): prevent local source browsing crashes |
| `16e4fbe50` | CLEAN | fix(glyph-picker): scroll to selected glyph on initial layout (#5639) |
| `0d4a48d1b` | ADAPT | fix(dock): limit magnification input padding to hover (#5648) |
| `a63b55034` | ADAPT | feat(ui): add read-only selectable labels (#5647) |
| `88d257fd2` | ADAPT | feat(ui): add selectableLabel builder (#5652) |
| `ee1cdf57a` | ADAPT | feat(wayland): consume umbriel-toplevel-icon-v1 for dock, taskbar, and switcher (#5651) |
| `3db7b86b6` | DOC | chore(lint): move the clang-tidy header filter into .clang-tidy (#5490) |
| `94c8b6b3b` | DOC | ci: shrink the ccache and link faster |
| `ba8189fbb` | DOC | ci: tidy only changed sources on PRs and run Fedora on main only |
| `9b13e702c` | DOC | ci: reject tool credit lines in commit messages |
| `dfc72ba91` | DOC | docs: add missing mango layer options |
| `337425646` | DOC | ci: check only what a squash merge keeps for tool credits |
| `da30b2e5e` | DOC | ci: trust the workspace before diffing in the tidy step |
| `cddb53b5d` | DOC | ci: tidy the sources that include changed headers on PRs |
| `184d2a156` | ADAPT | fix: guard Bar::reload() against null ConfigService pointer (#5658) |
| `2cf300a7e` | CLEAN | fix(hyprland): resync active workspaces after moving a workspace to another monitor (#5637) |
| `63988d77e` | ADAPT | fix(sysmon): exclude reserved blocks from disk used percent (#5621) |
| `8ec4e50f1` | DOC | ci: diff tidy targets against the merge commit's first parent |

Special rules:

| SHA | Rule |
|---|---|
| `2ade1c4a6` | drop the `ARCHITECTURE.md` hunk, never modify that file |
| `f910857fe` | superseded by applied `d2909a2d6` |
| `e02e6176f`, `a9e812ed7` | fork catalogs modified, merge by key |
| `e8061a1a6`, `ee1cdf57a` | large multi-surface, split review by subsystem |
| `32a05d256` | conflict on fork test style, resolved and applied |

## Applied low-risk batch 2026-12-06

23 commits applied as `cherry-pick -x`. Conflicts resolved:

| Commit | File | Resolution |
|---|---|---|
| `e7e434e5e` | `docs/user/bar/index.mdx` | kept fork detail, added `auto_hide_delay_ms` and `auto_hide_reserve_space` |
| `5777a370c` | `docs/user/configuration/shell.mdx` | kept fork settings docs |
| `17e51bdbc` | `assets/translations/sv.json` | upstream Swedish catalog, reinserted 4 fork settings keys |
| `32a05d256` | `tests/plugin_lifecycle_test.cpp` | fork `expect` style, added `other/plugin` case |

Verification: `just build debug` pass; 4 targeted meson tests pass.

## ADAPT applied 2026-12-06

| Commit | File | Resolution | Verification |
|---|---|---|---|
| `e0edd282b` | `src/shell/control_center/tabs/home_tab.cpp` | clean cherry-pick, `m_mediaArt->layout()` in Layout | spec-review pass |
| `c00c210fc` | `tests/input_composition_test.cpp` | kept fork `require`, added upstream `PangoRenderer` and `TEST_CHECK`, removed duplicate success print | `input_composition` pass, spec-review pass |
| `293c62657` | `lib/ui/controls/input.cpp` | clean cherry-pick | `input_composition` pass, spec-review pass |
| `87c63f1cc` | `assets/templates/luciole/colors.toml`, docs | clean cherry-pick | 3 template/theme tests pass, spec-review pass |
| `42d39b416` | `render_context.cpp`, `render_target.*`, `surface.*`, cairo test | kept fork `ScaledRenderer::bufferScale()`, dropped `m_frameTextScale` and explicit bufferScale arg until `CairoTextRenderer::draw` gains the parameter, deferred upstream test requiring missing `render_math.h` | `cairo_text_renderer`, `wayland_output_scale` pass, spec-review pass |
| `8ed1da7a9` | `surface.{h,cpp}`, `backdrop_surface.cpp` | clean cherry-pick after index amendment for `src/shell/backdrop/` | `wayland_output_scale`, `compositor_template_config` pass, spec-review pass |
| `e8061a1a6` | 26 files across render, wallpaper, launcher, notification, icon | kept upstream per-call blur scratch, dropped dead fork `renderBackdropFrame`; took upstream notification bounds constants; index amended for 6 directories | `notification_history_image_bounds`, `cairo_text_renderer`, `wayland_output_scale` pass, spec-review pass |
| `646d6a15a` | `wallpaper.cpp`, KDE docs | clean cherry-pick after index amendment for `src/shell/wallpaper/` | `wayland_output_scale`, `compositor_template_config` pass, spec-review pass |
| `83b42809f` | `lib/ui/controls/button.cpp` | clean cherry-pick, opaque badge fill | `button_layout`, `button_shape`, `button_row_group`, `design_system` pass, spec-review pass |
| `893de5260` | `gles_render_backend.cpp`, `render_target.h`, `surface.{h,cpp}`, backdrop files | took upstream `<optional>`/`<utility>` includes, kept fork `bufferScale()` | full build pass, 3 scale tests pass, spec-review pass |

## Remaining ADAPT applied

| Commit | Resolution |
|---|---|
| `3344e3df6`, `9821cc374`, `b32f18bed`, `9887f3d45`, `59732700a`, `65ad12fde`, `6d69f39cd`, `8edd53891`, `ee0d1004a`, `95540308b`, `3ac0dd640`, `0d4a48d1b`, `a63b55034`, `88d257fd2`, `184d2a156`, `63988d77e` | applied with per-commit build/test review |
| `66e7d017d` | API level kept at 57 in fork chain, not upstream 60; added missing `test_check.h` include |
| `6246c873c` | adapted expandable-row helpers to fork `Collapsible` and `ButtonProps` APIs |
| `8535e35c8` | added `requires_path` to config struct, schema and template root; updated roundtrip golden floats |
| `8e6569162` | no `CairoTextRenderer::draw` signature change upstream; explicit bufferScale arg permanently dropped |
| `11159d153` | dropped upstream `entry.glyph` support absent from fork |
| `2ade1c4a6` | `ARCHITECTURE.md` hunk reverted per AGENTS.md |
| `9c0d842d5` | ported deprecated screenshot-key removals into merged schema/registry, deleted stale split files |
| `ee1cdf57a` | adapted raw-icon, text-scale, blur-region and test constructor APIs to fork |
| `b27a87ee4` | flake.lock bumped to upstream lock after second fetch |

Final verification: `just build debug` pass; `just test debug` 224 pass / 0 fail; `just role-alpha-check` pass at baseline 43; `just lint debug` and `just format-check` still report pre-existing fork diagnostics.

## Triage 2026-12-13

43 commits after `b27a87ee4`, up to `e5c771ee5`. No already-applied commit.

| Class | Count | Action |
|---|---:|---|
| CLEAN | 5 | `git cherry-pick -x` |
| DOC | 5 | cherry-pick, no `moonflower/` path |
| I18N | 2 | merge by key, fork catalogs modified |
| ADAPT | 31 | `spec-design` -> approve -> edit -> test -> review |
| SKIP | 0 | none yet; `713f38e6e` and `52bfe4476` are skip candidates |

| SHA | Class | Subject |
|---|---|---|
| `077ddb546` | DOC | chore(license): clarify copyright holder attribution |
| `1ccc64115` | ADAPT | fix(desktop): recolor the analog clock when the palette changes (#5513) |
| `1c560d1e3` | ADAPT | fix(wallpaper): use the current path on a new output's first configure (#5548) |
| `3992a8272` | DOC | chore(protocol): clarify copyright holder attribution |
| `8c11839ba` | ADAPT | fix(scroll): fall back to scrollmsg for logout and keyboard layout under scroll (#5596) |
| `20fb32e92` | ADAPT | fix(panel): honour keyboard_focus on_demand when a focus grab is available (#5638) |
| `4c0efff16` | ADAPT | fix(lock-keys): retry LED discovery when a scan finds no LEDs (#5586) |
| `20a15df67` | ADAPT | perf(theme): skip template hooks when outputs are unchanged (#5669) |
| `bd4a95468` | CLEAN | feat(ui): allow opt-in Super shortcut recording (#5670) |
| `6025fe656` | CLEAN | fix(location): keep the transport cache in a per-user cache directory (#5605) |
| `47ef2e9ae` | ADAPT | fix(ci): lint PR files through just lint with one clang-tidy process per file |
| `f94e13f09` | ADAPT | fix(umbriel): filter windows by their current output (#5693) |
| `3cf0148da` | DOC | docs(plugins): use a positional selector in the Umbriel workspace-switch example |
| `5c5a024e5` | ADAPT | fix(select): grab the dropdown with the press serial of the opening click (#5523) |
| `713f38e6e` | ADAPT | ui: unify focus, selection and hover colors (#5699) |
| `eb26a8620` | ADAPT | fix(ui): round the correct outer corners of segmented buttons in RTL (#5607) |
| `cfa65169a` | ADAPT | fix(switcher): let Umbriel's follows_focus decide pointer warp (#5672) |
| `e72ec4ffa` | ADAPT | fix(templates): drop invalid Helix ui.background (#5673) |
| `2be6fa3ff` | ADAPT | fix(tests): use simpler floats for toml (#5507) |
| `6b136026d` | I18N | chore: i18n update |
| `e0a437411` | CLEAN | chore(version): bump version |
| `2ca58992f` | ADAPT | fix(tests): isolate plugin file cache test from host HOME (#5709) |
| `6465dad5b` | ADAPT | fix(theme): use tertiary container for wallpaper generated hover color |
| `78341335a` | ADAPT | feat(shell): add app icon source preference (#5719) |
| `5793801a9` | CLEAN | feat(wayland): expose xdg_toplevel suspended state (#5677) |
| `3de8094d7` | CLEAN | fix(bar): clip battery fill to the body shape and refine the nub (#5731) |
| `7468f8f8b` | DOC | docs: add Leap 16.1 installation (#5736) |
| `f571fccfa` | ADAPT | refactor(settings): share one template tile between built-in and community templates (#5749) |
| `5e06dde3a` | DOC | docs(hyprland): fix workspace rules link (#5707) |
| `52bfe4476` | ADAPT | fix(theme): make the shadow role black in all modes (#5757) |
| `81e42307e` | ADAPT | fix(control-center): remove blurry text shadow and improve home card scrim contrast (#5460) |
| `06fafcdcb` | ADAPT | fix(panel): skip close reveal animation when shell animations are disabled (#5722) |
| `bfa487e69` | ADAPT | fix(calendar): show reminder lead times in hours and days (#5723) |
| `eaef23adf` | ADAPT | fix(bluetooth-ui) Center loading icon connections (#5703) |
| `40243c90b` | ADAPT | fix(control-center): report the correct scale for rotated outputs (#5578) |
| `92e0fb211` | ADAPT | refactor(capture): remove unused region overlay key handler (#5453) |
| `4953dcdae` | ADAPT | fix(taskbar): order Umbriel tabs by their place in the group (#5636) |
| `c248cf144` | ADAPT | feat(ui): selectAll prop on ui.input (#5555) |
| `054999362` | ADAPT | fix(kde): filter the taskbar by monitor (#5283) |
| `bbca5bacc` | ADAPT | feat(notification): default toast layer to overlay (#5718) |
| `23772cb5c` | ADAPT | feat(plugins): add colorize prop to ui.image (#5546) |
| `8acaa217a` | ADAPT | feat(media): add "while playing" title scroll mode (#5550) |
| `e5c771ee5` | I18N | chore: i18n update |

Special rules:

| SHA | Rule |
|---|---|
| `713f38e6e`, `52bfe4476` | skip candidates, decide at design |
| `e72ec4ffa` | ledger path `assets/templates/*`, one file |
| `6b136026d`, `e5c771ee5` | merge by key, fork catalogs modified |
| `713f38e6e`, `52bfe4476`, `78341335a` | high risk, split review |

## Applied 2026-12-13 batch A

| SHA | Class | Result |
|---|---|---|
| `077ddb546` | DOC | clean pick |
| `3992a8272` | DOC | clean pick |
| `bd4a95468` | CLEAN | clean pick |
| `6025fe656` | CLEAN | clean pick |
| `3cf0148da` | DOC | clean pick |
| `6b136026d` | I18N | conflict in `fr.json`, `ko.json`, `th.json`; merged by key, took upstream Thai catalog |
| `e0a437411` | SKIP | fork owns `VERSION` 5.4.1; upstream bump 5.7.0 rejected |
| `5793801a9` | CLEAN | clean pick |
| `3de8094d7` | CLEAN | clean pick |
| `7468f8f8b` | DOC | clean pick |
| `5e06dde3a` | DOC | clean pick |
| `e5c771ee5` | I18N | clean pick |

Verification: `just build debug` pass; `just test debug` 224 pass / 0 fail. Build dir was stale from the rebranded branch, reconfigured first.

## Applied 2026-12-13 batch B

22 ADAPT commits applied by cherry-pick:

| SHA | Result |
|---|---|
| `1ccc64115` | clean pick |
| `1c560d1e3` | clean pick |
| `8c11839ba` | clean pick |
| `20fb32e92` | clean pick |
| `4c0efff16` | clean pick |
| `20a15df67` | clean pick; `src/theme/*` ledger path, tests pass |
| `47ef2e9ae` | clean pick |
| `f94e13f09` | clean pick |
| `5c5a024e5` | clean pick |
| `cfa65169a` | clean pick |
| `e72ec4ffa` | clean pick; ledger `assets/templates/*` |
| `2be6fa3ff` | conflict in `config_schema_roundtrip_test.cpp`; took upstream simpler floats |
| `2ca58992f` | clean pick |
| `81e42307e` | conflict in `role-alpha-baseline.txt`; kept fork baseline, later lowered to 41 |
| `bfa487e69` | clean pick |
| `eaef23adf` | clean pick |
| `40243c90b` | clean pick |
| `92e0fb211` | clean pick |
| `4953dcdae` | clean pick |
| `054999362` | clean pick |
| `bbca5bacc` | clean pick |
| `8acaa217a` | clean pick |

Verification: `just build debug` pass; `just test debug` 224 pass / 0 fail (first run had one flaky `template_apply_notify` failure, passed on rerun and alone); `just role-alpha-check` pass at baseline 41; `just lint` pass on all changed C++ files; `just format-check` reports pre-existing fork diagnostics only, none on changed lines.

## Applied 2026-12-13 batch C

| SHA | Result |
|---|---|
| `06fafcdcb` | conflict in `panel_manager.cpp`; kept fork early-out and added `MotionService::enabled()` check |
| `c248cf144` | conflict in `plugin_api.h`; `selectAll` as API 58 |
| `23772cb5c` | conflict in `plugin_api.h`; image `colorize` as API 59 |
| `6465dad5b` | conflict in `fixed_palette.{cpp,h}`; took tertiary container hover |
| `78341335a` | delete/modify conflicts; ported schema field and settings entry to fork files |

## Decisions 2026-12-13 (final)

| SHA | Final decision | Note |
|---|---|---|
| `713f38e6e` | SKIP | Moonflower owns focus, selection, and hover color roles |
| `52bfe4476` | SKIP | Moonflower palettes own shadow roles; 20+ palette conflicts |
| `78341335a` | ADAPTED | applied in batch C |
| `eb26a8620` | SKIP | Moonflower Button computes grouped radii from row position |
| `6465dad5b` | ADAPTED | applied in batch C |
| `f571fccfa` | SKIP | fork keeps its own template store tile |
| `06fafcdcb` | ADAPTED | applied in batch C |
| `c248cf144` | ADAPTED | applied in batch C, plugin API 58 |
| `23772cb5c` | ADAPTED | applied in batch C, plugin API 59 |

## Index amendments 2026-12-13

| Path | Section | Reason |
|---|---|---|
| `src/theme/fixed_palette.{cpp,h}` | Theme and palette | Unblock `6465dad5b` |
| `src/theme/builtin_palettes.cpp` | Theme and palette | Unblock `52bfe4476` (later skipped) |
| `src/shell/panel/panel_manager.cpp` | Shell panels | Unblock `06fafcdcb` |
| `src/scripting/plugin_api.h`, `src/scripting/ui/ui_tree_reconciler.cpp` | Scripting | Unblock `c248cf144`, `23772cb5c` |

## Sync 2026-12-18

31 picks applied from 36 commits. 5 commits deferred.

| Class | SHAs |
|---|---|
| CLEAN | `97360a3ad`, `2bc3704f7`, `b436abf02` |
| DOC | `52d3feb3c`, `0018fbb1c` |
| I18N | `4732e6088`, `a10e378c2` |
| ADAPT | `10b7ee800`, `79e2356ca`, `6e6778726`, `72fc2ebbd`, `54efbf213`, `babd3aef8`, `c60e600f0`, `000f66115`, `a7117a5f4`, `c30329afc`, `1382918e3`, `102ad37c5`, `ff89abd23`, `863f733f4`, `193d8644a`, `262048187`, `8ab2beb97`, `9776e88e8`, `c828a5139`, `d479d8d80`, `6082556b1`, `54fe4b43c`, `ace7e0ed5`, `f1a043b72` |

Conflict resolutions:

| SHA | File | Resolution |
|---|---|---|
| `10b7ee800` | `src/net/http_client.cpp` | Kept fork post-transfer map. Took response size cap. |
| `babd3aef8` | `stepper.cpp`, `desktop_entry_launch_test.cpp` | Kept no-separator design. Used `expectArgs`. |
| `c60e600f0` | `src/scripting/plugin_api.h` | Glyph-object API 60. |
| `000f66115` | schema and settings split files | Ported to fork files. Kept fork notification wording. |
| `c30329afc` | `src/config/schema/config_schema_system.cpp` | Ported audio field to `config_schema.cpp`. |
| `102ad37c5` | `VERSION` | Took upstream 5.8.0 on `garden`. |
| `ff89abd23` | `meson.build` | Took upstream third-party warning args. |
| `863f733f4` | `docs/user/desktop/wallpaper.mdx` | Took upstream text. |
| `ace7e0ed5` | `lib/render/animation/motion_service.h` | Kept both includes. |

Follow-up fixes for `-Werror` and fork APIs:

| File | Fix |
|---|---|
| `lib/ui/controls/button.cpp` | Use fork `Image::setSourceFile` signature. |
| `src/shell/bar/bar.cpp` | Rename shadowed `instance` to `barInstance`. |
| `src/shell/notification/notification_toast.cpp` | Use fork `ButtonProps::radius` and `Image` signature. |
| `src/compositors/*/*_runtime.cpp`, `src/theme/firefox_theme/native_messaging.cpp` | Make `optional<json>` conversion explicit. |
| `tests/clipboard_service_test.cpp` | Map `TEST_CHECK` to fork `expect`. |
| `tests/desktop_entry_launch_test.cpp` | Use fork `expectArgs`. |

Verification: `just build debug` pass. `just test debug` 225 pass / 0 fail. `just role-alpha-check` pass at 41.

## Sync 2026-12-22 batch 1

Upstream `b6a727bcd`. 34 commits triaged: 33 ADAPT, 1 CLEAN.

| Result | Count |
|---|---:|
| Applied in batch 1 | 12 |
| Deferred | 2 |
| Remaining batches | 20 |

Applied: `179e892c4`, `a20b4c797`, `2ceac56dd`, `991d07a53`, `5f21f1c7e`, `aa6407d86`, `1de664eb0`, `f3b001886`, `558209818`, `e344d7085`, `1e839fb88`, `98966b3fb`.

Deferred:

| SHA | Subject | Reason |
|---|---|---|
| `71d8fa4c0` | fix(capture): ignore repeated screenshot requests | 3 capture-service conflicts, fork capture path |
| `7c6dd914d` | perf(capture): request screenshots from all monitors concurrently | 10 capture-service conflicts |

Conflict notes:

| SHA | File | Resolution |
|---|---|---|
| `f3b001886` | `src/dbus/tray/tray_service.h` | Kept 2-arg `MenuToggleCallback`. Merged caller passes `contentScale`. |
| `98966b3fb` | `tests/caldav_client_test.cpp` | Mapped upstream `TEST_CHECK` to fork `expect` and kept `ok` return. |

Index amendments:

| Path | Section | Reason |
|---|---|---|
| `src/capture/screenshot_service.cpp` | Services | Capture conflict review |
| `src/dbus/tray/` | Services | Tray callback conflict |

## Sync 2026-12-22 step 1

Applied: `3f0ad9ada`, `d62939930`, `41301948b`, `b6a727bcd`.

| SHA | Note |
|---|---|
| `41301948b` | Doc conflict. Kept the fork Nix note. Added the upstream readines text. Rebranded to Vespertine. |
| `120e7b3de` | Deferred. Rewrites the location HTTP path. The fork keeps the cached-download path and the per-user cache dir. |

Verification: `just build debug` pass. `just test debug` 229 pass / 0 fail.

## Sync 2026-12-22 step 2

Applied: `83dee930e`, `0f8cb731f`, `f112674cd`.

| SHA | Note |
|---|---|
| `83dee930e` | Test conflict. Kept fork early-return style. `longWordWrapsEvenlyCase` returns void. |
| `0f8cb731f` | Include conflict in `bar.cpp`. Kept both includes. |
| `f112674cd` | `ARCHITECTURE.md` conflict. Kept the fork file unchanged per hard rule. |

Test adaptations:

| File | Change |
|---|---|
| `tests/button_layout_test.cpp` | Glyph y 5.5 to 7.5. The glyph centers on measured line height. The position stays fractional. |
| `tests/cairo_text_renderer_test.cpp` | Call the void upstream case in fork style. |

Verification: `just build debug` pass. Button shape, layout, row group, style, design system, output scale, and cairo text tests pass.

## Sync 2026-12-22 step 3

Applied: `08398deff`, `da4c47081`, `1087960d6`, `89d70af60`.

| SHA | Note |
|---|---|
| `08398deff` | Test include conflict. Kept both includes. |
| `89d70af60` | Used `config.theme`, not upstream `m_config.activeTheme()`. Rebranded the test namespace to `vespertine::theme`. |
| `ae3b4aec4` | Deferred. Upstream drops the scale argument and adds an activation token. The fork keeps the scale-aware tray callback. |
| `1087960d6` | Adapted upstream test env names to the `VESPERTINE_` prefix. |

Verification: `just build debug` pass. `just test debug` 231 pass / 0 fail.

## Sync 2026-12-22 step 4

Applied: `a444dfe2f`. Skipped: `419882e4a`.

| SHA | Decision | Reason |
|---|---|---|
| `a444dfe2f` | ADAPTED | Removed fzy from the build and the docs. Kept Material Color Utilities. Restored `ARCHITECTURE.md` unchanged. |
| `419882e4a` | SKIP | Replaces the vendored Material Color Utilities. Moonflower palette generation depends on it. This needs a separate design project. |

Remaining from this upstream tip: `120e7b3de`, `ae3b4aec4`, and the capture cluster `71d8fa4c0`, `7c6dd914d`, `464523485`, `b680c086b`.

## Sync 2026-12-22 final batch

| SHA | Decision | Note |
|---|---|---|
| `120e7b3de` | ADAPTED | Kept the fork cached-download path and per-user cache dir. Ported route detection, debounce, and re-resolve. |
| `ae3b4aec4` | ADAPTED | Kept the scale-aware tray callback. Ported the activation token provider. |
| `464523485` | ADAPTED | Ported worker save. Dropped color-picker declarations absent from the fork. |
| `71d8fa4c0` | SKIP | The non-color-picker part only removes fork cancellation checks. |
| `7c6dd914d` | DEFERRED | 10 capture state-machine conflicts. Needs one capture design. |
| `b680c086b` | DEFERRED | Replaces the fork batch model with `CaptureBatch`. 5 conflicts. Needs the same design. |

## Sync history

| Date | Upstream SHA | Result | Notes |
|---|---|---|---|
| 2026-11-20 | `230768446` | 64 patch-identical, 38 patch-different | decisions recorded in `moonflower/upstream/*.md` |
| 2026-11-26 | `d7f9a82d1` | cherry-picked through 2026-11-26 | 22 unpushed commits on `garden` |
| 2026-12-06 | `b27a87ee4` | sync complete | 4 duplicates, 1 skip, 61 cherry-picks; last-synced SHA advanced |
| 2026-12-13 | `e5c771ee5` | sync complete | 43 commits: 38 picks, 5 skips; 224 tests pass; role-alpha 41 |
| 2026-12-18 | `0018fbb1c` | sync complete with 5 deferred | 36 commits: 31 picks, 5 needs-customize; 225 tests pass; role-alpha 41 |
| 2026-12-22 | `b6a727bcd` | partial sync | 2 needs-customize, 2 skip (`419882e4a`, `71d8fa4c0`); 233 tests pass; role-alpha 41 |

## Triage 2026-12-18

36 commits after `e5c771ee5`, up to `0018fbb1c`. No already-applied commit.

| Class | Count | Action |
|---|---:|---|
| ADAPT | 29 | `spec-design` -> approve -> edit -> test -> review |
| CLEAN | 3 | `git cherry-pick -x` |
| DOC | 2 | cherry-pick |
| I18N | 2 | merge by key |
| SKIP | 0 | none yet |

| SHA | Class | Subject |
|---|---|---|
| `10b7ee800` | ADAPT | fix(http): prevent empty POST requests from freezing the shell (#5783) |
| `79e2356ca` | ADAPT | chore(flake): update flake.lock |
| `28af2135e` | ADAPT | fix(wallpaper): scope favorite theme overrides to the active wallpaper (#5785) |
| `6e6778726` | ADAPT | fix(launcher): prevent calculator crashes on libqalculate 5.10.0 (#5788) |
| `72fc2ebbd` | ADAPT | fix(plugins): keep the entry snapshot in watch and async callbacks |
| `54efbf213` | ADAPT | fix(plugins): keep context in notification actions and publish the focused output to scripts |
| `babd3aef8` | ADAPT | fix(launch): apply launch_apps_custom_command around the terminal command (#5793) |
| `c60e600f0` | ADAPT | feat(plugins): allow `ui.button`, `ui.segmented` to accept `ui.glyph`/`ui.image` nodes in their `glyph` option (#5601) |
| `000f66115` | ADAPT | feat(screenshot): preview and actions in the saved notification (#5735) |
| `52d3feb3c` | DOC | docs(plugins): document the runAsync timeout argument (#5771) |
| `a7117a5f4` | ADAPT | Move some files in /tmp to $XDG_CACHE_HOME (#5746) |
| `c30329afc` | ADAPT | feat(audio): group playback streams on dedicated virtual sinks (#5794) |
| `1382918e3` | ADAPT | fix(lockscreen): retry fingerprint verification after a thermal cutoff (#5421) |
| `4732e6088` | I18N | chore(i18n): update |
| `102ad37c5` | ADAPT | chore(version): bump version |
| `ff89abd23` | ADAPT | build: enable werror in every just mode and add just warnings |
| `863f733f4` | ADAPT | fix(wallpaper): preserve selection when toggling favorites (#5824) |
| `a10e378c2` | I18N | fix(i18n): add the missing screenshot notification and setting strings (#5812) |
| `193d8644a` | ADAPT | fix(switcher): close windows without a wlr toplevel handle (#5809) |
| `ea8902243` | ADAPT | feat(launcher): add a Start Menu layout (#5826) |
| `262048187` | ADAPT | fix(bar): skip destroyed instances in workspace peek hide timer |
| `97360a3ad` | CLEAN | fix(text-input): drop bufferless wl_surface commits that broke viewport crop on NVIDIA |
| `b836a9920` | ADAPT | fix(render): keep queued frames and animation completions cancellable |
| `8ab2beb97` | ADAPT | fix(ui): respect popup dismissal and discard obsolete menu actions |
| `9776e88e8` | ADAPT | fix(i18n): make concurrent language reads safe |
| `94a91443a` | ADAPT | fix(render): keep images synchronized with texture reloads |
| `2bc3704f7` | CLEAN | fix(render): preserve source identity during thumbnail decoding |
| `c828a5139` | ADAPT | fix(input): isolate touch gestures from mouse state |
| `d479d8d80` | ADAPT | fix(input): respect disabled fields and composition cancellation |
| `6082556b1` | ADAPT | fix(input): recognize printable Unicode key symbols |
| `b436abf02` | CLEAN | fix(ui): keep virtual list rows aligned with scrolling and clicks |
| `54fe4b43c` | ADAPT | fix(core): preserve consecutive file changes across dispatches |
| `ace7e0ed5` | ADAPT | fix(ui): pause spinners while motion is disabled |
| `f1a043b72` | ADAPT | refactor(wayland): reuse pending toplevel dimensions |
| `eb5fdb2fb` | ADAPT | chore(toolkit): describe behavior without naming consumers |
| `0018fbb1c` | DOC | docs: direct support and questions to GitHub issues instead of Discord |

## Architecture catch-up 2026-12-26

| Upstream commit | Decision | Note |
|---|---|---|
| `42d39b416` | ADAPTED | Applied logical-to-buffer scale lock. Kept fork font-size text scale in draw calls. |
| `eb26a8620` | OBSOLETE | Fork `Flex::applyRowGroupingRow` already handles RTL row positions. |
| `f571fccfa` | REJECTED | Upstream inline template grid conflicts with Moonflower settings summary/browse UX and template store tile. |
| `71d8fa4c0` | ADAPTED | Applied repeated-request guard. Dropped color-picker hunks absent from fork. |
| `7c6dd914d` | ADAPTED | Applied concurrent capture batch path. Kept fork without color picker. |
| `b680c086b` | ADAPTED | Applied native Umbriel screenshots. Dropped color-picker hunks. |
| `8bad26b02` | ADAPTED | Applied native remembered-region selector. Kept Vespertine CLI names. |
| `8d0b311c9` | ADAPTED | Applied Umbriel screen capture v1. Dropped color-picker hunks. |
| `454e206eb` | ADAPTED | Applied region preferences on Umbriel. |
