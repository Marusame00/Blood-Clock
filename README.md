# Blood Clock

An analogue clock written in [Blood](https://blood-lang.org/), drawn as a dithered
pixel-art watch face on a native `pkg/ui` canvas.

The face is a cream dial with a fine dot-matrix weave, black hour and minute hands,
a red second hand with a red centre pin, a dithered metal rim, a starfield behind it
and a red bloom trailing the second hand. Everything is emitted as triangles into a
`ui.canvas` and pushed through `View.tris`.

## Build

Needs the Blood toolchain on `PATH` plus the MSVC linker environment (`LIB`/`INCLUDE`).

```sh
blood check
blood lint
blood test
blood build clockui.main -o clockui.exe
```

## Run

```sh
./clockui.exe
```

The terminal-only clock is a separate entry point:

```sh
blood build clock.main -o clock.exe
./clock.exe
```

## Layout

| File | Purpose |
| --- | --- |
| `ui.blood` | Native window, canvas face, `clockui.main` |
| `main.blood` | Terminal clock, `clock.main` |
| `package.blood` | Package manifest |
| `AGENTS.md` | Notes for agents working in this directory |

## Notes

- The Windows D3D12 backend caps a frame at 4096 triangles (`MAX_TRIS` in
  `d3d12_win.c`); anything past that is silently dropped. A test asserts the frame
  stays under the cap.
- `Cmds.after` timers do not fire under `ui.app.run` in Blood 0.0.24, so the clock
  repaints from the runner loop instead. Reported upstream as
  [anomalyco/blood#8482](https://github.com/anomalyco/blood/issues/8482).
