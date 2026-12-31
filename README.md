# Blood Clock

[![Blood scan](https://github.com/Marusame00/Blood-Clock/actions/workflows/blood-scan.yml/badge.svg)](https://github.com/Marusame00/Blood-Clock/actions/workflows/blood-scan.yml)

An analogue clock written in [Blood](https://blood-lang.org/), drawn as a dithered
pixel-art watch face on a native `pkg/ui` canvas.

The face is a cream dial with a fine dot-matrix weave, black hour and minute hands,
a red second hand with a red centre pin, a dithered metal rim, a starfield behind it
and a red bloom trailing the second hand. Everything is emitted as triangles into a
`ui.canvas` and pushed through `View.tris`.

![The clock window](docs/screenshot.png)

![The 3D clock](docs/clock3d.png)

## Windows x64 downloads

[Version 1.0.0](https://github.com/Marusame00/Blood-Clock/releases/tag/v1.0.0) includes `clockui.exe` (the pixel-art desktop clock) and `clock3d.exe` (the interactive 3D clock). Both use local time and open without a console. The 3D version needs the Microsoft Edge WebView2 Runtime and WebGL, but opens no external browser and needs no server or network. Drag to orbit, scroll to zoom, or press Space to toggle rotation.

## Building the 3D clock

Run `clock3d\build.cmd` from an x64 Visual Studio 2022 Build Tools developer prompt with the C++ workload, Windows SDK and Node.js 20 with npm. It fetches the pinned WebView2 SDK and npm dependencies, bundles Three.js and the GLB, and embeds them in `clock3d.exe` with the static loader. WebView2 stores its profile under `%LOCALAPPDATA%\BloodClock3D`.

The scene was built with [Bloodshot](https://github.com/anomalyco/bloodshot) at [89208b7](https://github.com/anomalyco/bloodshot/tree/89208b71ef7d430e171a3634c0dc9f8b89209539). The full film source is `clock3d/clock3d.blood.in` (the suffix keeps it out of the terminal clock package). `clock3d/clock3d.glb` is the frame-zero export. To regenerate it from the repository root in Git Bash, with Bloodshot's Windows prerequisites installed:

```bash
clock_dir="$PWD/clock3d"
git clone https://github.com/anomalyco/bloodshot.git ../bloodshot-v1
cd ../bloodshot-v1
git checkout 89208b71ef7d430e171a3634c0dc9f8b89209539
mkdir -p src/examples/studies
cp "$clock_dir/clock3d.blood.in" src/examples/studies/clock3d.blood
./scripts/bloodshot setup
source target/win/env.sh
./scripts/bloodshot verify clock3d
./target/clock3d.exe --export-glb "$clock_dir/clock3d.glb" --at f0
./target/clock3d.exe --size 640x360 --scale 1 -o target/clock3d.mp4
```

The optional movie uses the film timeline. The viewer instead rotates `part_65`, `part_66` and `part_67` from the exported 21:47:36 pose to the system time. If you change the scene order, check those node names before rebuilding.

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

## Security scan

The sources are scanned on every push and pull request by
[hashgraph-online/blood-scanner](https://github.com/hashgraph-online/blood-scanner)
`action-v0.12.2`, through `.github/workflows/blood-scan.yml`. The badge shows
whether the workflow passed or failed, not the score.

Local run of `blood-scanner 0.16.0` (rules 2.7.0) on 2026-12-31, commit `b3b4458`:

**69/100 (D)**, gate `review` — 0 critical, 0 high, 8 medium, 0 low.

The score is capped at 69 and cannot go higher while the project keeps native
code and committed binaries. Both are deliberate, so the cap is the honest
ceiling rather than something left to fix. Per dimension: security 49/49,
conformance 21/21, provenance 13/13, transparency 10/10, authority 7/18.

| Finding | Where | What it means |
|---|---|---|
| `NATIVE_BINARY_COMMITTED` (3) | `clock.exe`, `clockui.exe`, `clock3d.exe` | Build outputs are committed so releases download without a toolchain. They are not reviewed source; build from source if you need to trust them. |
| `FFI_DEP` (4) | `package.blood:6`, `ui/package.blood:12` | `ui` and `ui.app` are granted native calls, which is how the canvas reaches D3D12. |
| `FFI_SELF` | `ui/package.blood:13` | The UI package declares native symbols for the window and canvas. |

The `authority` dimension is 7/18 because Blood's permission model does not
constrain native code once it runs. That is a property of the language, not of
this project. See [SECURITY.md](SECURITY.md) for the reporting process and the
full list of deliberate limitations.

## Notes

- `clockui.exe` is linked with `-Wl,/SUBSYSTEM:WINDOWS` from `ui/package.blood`, so it
  runs without a console window. `clock.exe` stays a console binary.
- The Windows D3D12 backend caps a frame at 4096 triangles (`MAX_TRIS` in
  `d3d12_win.c`); anything past that is silently dropped. A test asserts the frame
  stays under the cap.
- `Cmds.after` timers do not fire under `ui.app.run` in Blood 0.0.24, so the clock
  repaints from the runner loop instead. Reported upstream as
  [anomalyco/blood#8482](https://github.com/anomalyco/blood/issues/8482).
