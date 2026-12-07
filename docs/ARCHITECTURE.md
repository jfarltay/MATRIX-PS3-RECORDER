# Architecture

## Layers
1. XMB-facing launcher/configuration UI (planned).
2. Recorder controller: validates settings, tracks state, enforces duration limits.
3. Backend interface: abstracts start/stop/status and capability discovery.
4. PS3 backend: first candidate is an adapter to an installed webMAN MOD recorder.

## Recording integration
The documented webMAN MOD command `/videorec.ps3` toggles in-game recording. A toggle is not an idempotent start or stop operation. MATRIX must therefore maintain a verified state and never blindly retry a toggle after a timeout. If state cannot be established, return an error and ask the user to check the console.

The documented default shortcut is SELECT + R3 when the relevant webMAN MOD shortcut is enabled. MATRIX should not claim ownership of this key combination while webMAN MOD is configured to use it. The proposed default remains disabled until the user explicitly enables it and conflicts are checked.

## Safety and reliability rules
- Fail closed if backend capability detection fails.
- Do not advertise unsupported resolution/FPS options.
- Do not write to USB until the mount point and writable state are verified.
- Keep game-audio-only scope; no microphone capture.
- Never claim a successful recording until the backend reports a confirmed state.
