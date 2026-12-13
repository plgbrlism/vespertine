<p align="center">
  <img src="https://assets.vespertine.dev/vespertine-logo.svg?v=2" alt="Vespertine Logo" style="width: 192px" />
</p>

<p align="center">
  <a href="https://docs.vespertine.dev/vespertine/getting-started/installation/">
    <img
      src="https://img.shields.io/badge/Install_Vespertine-FFF59B?style=for-the-badge&labelColor=FFF59B"
      alt="Install Vespertine"
      style="height: 50px"
    />
  </a>
</p>

<p><br/></p>

<p align="center">
  <a href="https://github.com/vespertine-dev/vespertine/commits">
    <img src="https://img.shields.io/github/last-commit/vespertine-dev/vespertine?style=for-the-badge&labelColor=FFF59B&color=FFF59B&logo=git&logoColor=070722&label=commit" alt="Last commit" />
  </a>
  <a href="https://github.com/vespertine-dev/vespertine/stargazers">
    <img src="https://img.shields.io/github/stars/vespertine-dev/vespertine?style=for-the-badge&labelColor=FFF59B&color=FFF59B&logo=github&logoColor=070722" alt="GitHub stars" />
  </a>
  <a href="https://docs.vespertine.dev">
    <img src="https://img.shields.io/badge/docs-FFF59B?style=for-the-badge&logo=gitbook&logoColor=070722&labelColor=FFF59B" alt="Documentation" />
  </a>
  <a href="https://discord.vespertine.dev">
    <img src="https://img.shields.io/badge/discord-FFF59B?style=for-the-badge&labelColor=FFF59B&logo=discord&logoColor=070722" alt="Discord" />
  </a>
</p>

# Vespertine

Vespertine is a native Wayland desktop shell. It gives you a polished and configurable Linux desktop. You do not need to stitch together a separate bar, launcher, notification daemon, lock screen, wallpaper tool, and settings UI.

Vespertine provides the shell layer around your compositor. It includes bars, widgets, a dock, a launcher, a control center, notifications, wallpaper, a lock screen, session actions, clipboard history, OSDs, tray integration, and desktop widgets. It uses Wayland and OpenGL ES directly. It has no Qt or GTK dependency. The UI, rendering, configuration, and IPC model form one cohesive shell. They are not a collection of unrelated panels and scripts.

## Why Vespertine?

Most Wayland setups leave the desktop shell to a stack of small tools. You get one bar, another launcher, another notification daemon, a lock screen, a wallpaper daemon, session action scripts, and a separate config format for each piece. This can be flexible. It also makes a complete desktop feel fragile and hard to keep visually consistent.

Vespertine solves this with one configurable shell layer. It owns the common desktop surfaces and services. It still fits compositor-driven Wayland workflows. It is for users who want the control of a custom desktop environment with fewer moving parts and a consistent UI.

Read our [ethos](https://vespertine.dev/ethos) to understand the values and philosophy of the project.

## Design language: Moonflower

Moonflower is the design language of this fork. It extends Noctalia with expressive motion, shape, and color. It also records the design taste that is not from upstream.

The Moonflower documents live in [`moonflower/`](moonflower/). Start with [`moonflower/spec.md`](moonflower/spec.md). They describe the differences from Noctalia upstream and the reason for each difference.

Moonflower is a work in progress. The fork keeps upstream behavior unless a document says otherwise.

## What It Includes

- Multi-monitor bars with configurable widgets, taskbar, workspaces, system tray, media, network, battery, brightness, weather, clipboard, and custom script-backed widgets.
- Dock, launcher, control center, notification toasts/history, wallpaper picker, OSD overlays, lock screen, session panel, and desktop widgets.
- TOML configuration with hot reload, GUI-managed overrides, theme/palette support, template application, and IPC for runtime control.
- Direct Wayland integration for layer-shell, session lock, idle behavior, clipboard, foreign toplevels, workspaces, fractional scaling, and compositor-specific workspace backends where needed.

## Wayland Compositor Support

Vespertine supports Wayland compositors that provide the layer-shell protocols it needs for shell surfaces. Workspace integration uses compositor-native backends where needed. It uses `ext-workspace-v1` on compositors that implement it.

Current compositor integrations include Niri, Hyprland, Sway, Scroll, Mango, Labwc, dwl, and other compatible Wayland compositors. Other compositors may run Vespertine. Workspace, window, output, or session-action integration can be reduced. It depends on the protocols and IPC they expose.

## Scope

Vespertine is a desktop shell. It is not a full desktop environment. It provides the visual and service layer around your Wayland compositor. Window management, compositor configuration, and standalone desktop applications belong elsewhere. Non-essential features live in plugins. See [SCOPE.md](SCOPE.md) for what the project takes on and declines.

## Build from source

Source dependencies, distro package commands, build modes, and install layouts live in [BUILDING.md](BUILDING.md).

## Configuration

A ready-to-use starting config with all defaults is at [example.toml](example.toml). The full configuration reference lives in the [documentation site](https://docs.vespertine.dev/vespertine/). The source MDX files are in [`docs/user/`](docs/user/). Sync them to a local docs checkout with `tools/sync-docs.sh`.

## Contributing

Developer notes, code style, contribution rules, testing, project layout, and debugging commands live in [CONTRIBUTING.md](CONTRIBUTING.md). [ARCHITECTURE.md](ARCHITECTURE.md) describes the architecture and its invariants.

See [MAINTAINERS.md](MAINTAINERS.md) for trusted release signers and the signature policy.

Bug reports, fixes, documentation updates, themes, and configuration examples are welcome. For general help and design discussion, join the community on [Discord](https://discord.vespertine.dev).

## Credits

Thank you to the [contributors](https://github.com/vespertine-dev/vespertine/graphs/contributors) and community members who test Vespertine, report issues, share configurations, and help shape the project.

## Donations

Donations are appreciated. They are completely optional.

<p>
  <a href="https://www.buymeacoffee.com/vespertine">
    <img src="https://img.shields.io/badge/Buy_Me_a_Coffee-FFF59B?style=for-the-badge&logo=buymeacoffee&logoColor=070722&labelColor=FFF59B" alt="Buy Me a Coffee">
  </a>
  <a href="https://ko-fi.com/vespertinedev">
    <img src="https://img.shields.io/badge/Ko--fi-FFF59B?style=for-the-badge&logo=kofi&logoColor=070722&labelColor=FFF59B" alt="Ko-fi">
  </a>
</p>

## License

MIT License. See [LICENSE](LICENSE) for details.

## Packaging

Distro packaging notes live in [PACKAGING.md](PACKAGING.md). They cover the description, dependencies, install layout, and Meson options.

## Star History

<p align="center">
  <a href="https://vespertine.dev/shell">
    <img src="https://api.vespertine.dev/stars-animated/vespertine" alt="Star History" />
  </a>
</p>
