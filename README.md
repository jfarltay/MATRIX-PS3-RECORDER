# MATRIX PS3 RECORDER

A homebrew project for recording PS3 gameplay, with an XMB-facing launcher/configuration layer and an in-game recording backend.

> **Status: early development / prototype scaffold.** This repository is not yet a working PKG or SPRX. No recording backend, encoder, or compatibility claim is considered complete until it is implemented and tested on real hardware.

## Goals
- In-game start/stop controls with configurable shortcuts.
- Save recordings to internal HDD, with USB support where the backend and filesystem permit it.
- Game audio capture only; microphone capture is out of scope.
- Configurable quality and frame-rate profiles, exposed only when the active backend supports them.
- Arabic user guide and clear diagnostics.
- CFW-first development, with HFW + HEN compatibility investigated separately.

## Current implementation
- Project layout, configuration schema, backend interface, and test plan are being established.
- The first integration target is the documented webMAN MOD video-recorder interface. This is an integration path, not a claim that this project already contains its own encoder.
- webMAN MOD documents `/videorec.ps3` as an in-game recording toggle and documents `SELECT + R3` as its default shortcut when enabled. MATRIX must detect/configure this carefully to avoid shortcut conflicts.

## Important limitations
- PS3 recording is resource-intensive and may not work in every title, especially titles with unusual rendering paths or limited memory.
- 720p/1080p and 60 FPS are targets, not guaranteed output modes. Actual output depends on the recorder backend, game, console model, and available memory.
- PS2 gameplay recording is not assumed supported.
- HFW alone is not equivalent to CFW for homebrew execution; HEN activation and firmware-specific testing are required.
- Do not install experimental builds on a console containing important data without a backup.

## Planned layout
- `src/common/`: shared state and configuration.
- `src/ps3/`: PS3-specific backend interfaces and integrations.
- `config/`: default settings and key bindings.
- `docs/`: architecture, build notes, Arabic guide, and hardware test plan.

## Build status
A reproducible build requires a compatible PS3 homebrew toolchain/SDK and a real backend implementation. Build instructions will be finalized after the target SDK and CI environment are verified.

## License
License selection is pending. Do not redistribute third-party SDK components or binaries.


## Bootstrap build added
A PSL1GHT Makefile and GitHub Actions workflow now attempt a reproducible CEX homebrew package build. The first executable is deliberately a diagnostic bootstrap and exits; it is not yet the full graphical recorder application.

Editable XMB artwork is in `assets/xmb/`. The build converts it into `ICON0.PNG` and `PIC1.PNG` package assets. An original 48 kHz WAV signature tone is generated and bundled under `USRDIR/assets`; it is an in-app source asset, not an XMB-native `SND0.AT3` track.

**Recording is not implemented in this bootstrap.** The webMAN MOD adapter remains fail-closed. No video/audio capture, in-game PRX injection, quality/FPS mode, or CFW/HEN compatibility has been verified. The build workflow must pass and the resulting package must be tested on hardware before it can be called installable/reliable.
