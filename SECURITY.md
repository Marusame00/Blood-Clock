# Security Policy

## Reporting a vulnerability

Report privately through GitHub's [private vulnerability
reporting](https://github.com/Marusame00/Blood-Clock/security/advisories/new) on
this repository. Please do not open a public issue for a security problem.

Include what you can: the version or commit, your platform, what you did, what
happened, and what you expected. A proof of concept helps but is not required.

This is a single-maintainer hobby project, so there is no response-time
commitment. Reports are read as they arrive, and a fix or an explanation is
published as a release note when one is ready. If a report is valid you are
credited in the advisory unless you ask not to be.

## Supported versions

Only the latest release and the current `main` are supported. Fixes are not
backported to older tags.

| Version | Supported |
|---|---|
| 1.0.0 (latest release) | yes |
| `main` | yes |
| older tags | no |

## What this software does

Blood Clock is a local desktop program. It draws a clock and does not talk to a
network service.

- `clock.exe` and `clockui.exe` read the system clock and draw to a native
  window. They open no sockets and read no files beyond their own resources.
- `clock3d.exe` hosts a WebView2 window showing a bundled Three.js scene and a
  GLB model. Both are embedded in the executable at build time. It opens no
  external browser, runs no server, and makes no network request. WebView2 keeps
  its profile under `%LOCALAPPDATA%\BloodClock3D`.
- Nothing here collects telemetry, and nothing is sent anywhere.

## Known limitations

These are deliberate and are not vulnerabilities in themselves:

- **Native code is not sandboxed.** The `ui` and `ui.app` packages are granted
  `allow_ffi`, and `ui/package.blood` declares native symbols. Blood's
  permission model does not constrain native code once it runs, so the process
  has the full access of the user who started it.
- **Compiled binaries are committed** (`clock.exe`, `clockui.exe`,
  `clock3d.exe`) so the releases can be downloaded without a toolchain. They are
  build outputs, not reviewed source; build from source if you need to trust
  them.
- **Blood is pre-alpha.** The compiler and standard library have no backward
  compatibility before 1.0, and the ownership checker has known gaps. Do not
  treat a clean `blood check` as a security proof.
- **No cryptographic code.** This project does not use `std.crypto`, TLS or any
  hashing, so the unaudited state of those libraries does not apply here.

## Scope

In scope: memory-safety bugs in the Blood sources, a way to make the program
read or write files it should not, a way to make `clock3d.exe` load remote
content or escape the bundled scene, and anything in the release binaries that
differs from what the tagged source builds.

Out of scope: the Blood compiler and standard library themselves (report those
to [anomalyco/blood](https://github.com/anomalyco/blood)), the WebView2 runtime
and Three.js (report upstream), and findings that need an already-compromised
machine or physical access.
