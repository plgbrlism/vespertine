# Vespertine

Vespertine is a native Wayland desktop shell built on Wayland and OpenGL ES. It has no Qt or GTK dependency.

Vespertine is a fork of [Noctalia](https://github.com/noctalia-dev/noctalia). It keeps the Noctalia shell, configuration, IPC, and plugin API compatible. It adds the Moonflower design system on top.

## Moonflower

Moonflower is the design language of this fork. It combines Material Design 2, Material 3 Expressive, and Liquid Glass ideas. It stays lightweight. It does not copy heavy physics.

Moonflower changes motion, shape, color, density, and control appearance. It keeps upstream behavior when Moonflower does not say otherwise.

Read the Moonflower documents in [`moonflower/`](moonflower/). Start with [`moonflower/spec.md`](moonflower/spec.md). The pending architectural sync work is in [`moonflower/roadmap.md`](moonflower/roadmap.md).

## Compatibility

- Configuration keys follow Noctalia unless a Moonflower document lists a difference.
- IPC commands and plugin API follow Noctalia.
- Runtime environment variables keep compatibility with Noctalia names.
- Upstream fixes and features sync from Noctalia on the `garden` branch.

## Build

Use Meson and Just:

```sh
just configure
just build
just run
```

Run the tests with:

```sh
just test debug
```

Nix users can build with:

```sh
nix build .#default
```

## License

MIT License. See [LICENSE](LICENSE) for details.

## Credits

Vespertine is based on Noctalia. See [CREDITS.md](CREDITS.md) for attribution.
