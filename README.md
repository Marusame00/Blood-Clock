# Blood Clock

An analogue clock written in [Blood](https://blood-lang.org/), drawn as a dithered
pixel-art watch face on a native `pkg/ui` canvas.

The face is a cream dial with a fine dot-matrix weave, black hour and minute hands,
a red second hand with a red centre pin, a dithered metal rim, a starfield behind it
and a red bloom trailing the second hand. Everything is emitted as triangles into a
`ui.canvas` and pushed through `View.tris`.

![The clock window](docs/screenshot.png)

![Close-up of the dial](docs/dial.png)

## Build

Needs the Blood toolchain on `PATH` plus the MSVC linker environment (`LIB`/`INCLUDE`).

The window clock is its own package under `ui/`, because the GUI-subsystem link flag is
package-level and the terminal clock must keep its console:

```sh
cd ui
blood check
blood lint
blood test
blood build clockui.main -o ../clockui.exe
```

## Run

```sh
./clockui.exe
```

`clockui.exe` links as a GUI-subsystem binary on Windows, so launching it never opens a
console window. The terminal-only clock is a separate entry point in the parent package:

```sh
blood build clock.main -o clock.exe
./clock.exe
```

## Layout

| File | Purpose |
| --- | --- |
| `ui/ui.blood` | Native window, canvas face, `clockui.main` |
| `ui/package.blood` | UI package manifest, GUI-subsystem link flag |
| `main.blood` | Terminal clock, `clock.main` |
| `package.blood` | Terminal clock package manifest |
| `docs/` | Screenshots used by this README |
| `AGENTS.md` | Notes for agents working in this directory |

## Notes

- `clockui.exe` is linked with `-Wl,/SUBSYSTEM:WINDOWS` from `ui/package.blood`, so it
  runs without a console window. `clock.exe` stays a console binary.
- The Windows D3D12 backend caps a frame at 4096 triangles (`MAX_TRIS` in
  `d3d12_win.c`); anything past that is silently dropped. A test asserts the frame
  stays under the cap.
- `Cmds.after` timers do not fire under `ui.app.run` in Blood 0.0.24, so the clock
  repaints from the runner loop instead. Reported upstream as
  [anomalyco/blood#8482](https://github.com/anomalyco/blood/issues/8482).
