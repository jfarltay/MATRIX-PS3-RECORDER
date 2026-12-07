# Hardware test plan

No compatibility matrix is complete until each test is performed on physical hardware.

| Area | Test | Pass condition |
|---|---|---|
| Detection | webMAN MOD present/absent | Correct ready/unavailable state |
| Start/stop | Start then stop in supported PS3 game | One recording starts and stops; no duplicate toggle |
| Shortcut | Conflicting shortcut enabled/disabled | MATRIX warns and does not steal an active binding |
| HDD | Save to internal HDD | File exists, non-zero size, playable |
| USB | USB absent/read-only/writable | Safe error for absent/read-only; valid save when writable |
| Audio | Game audio | Game audio present; no microphone track |
| Performance | 30 FPS target | No system instability; output inspected |
| Performance | 60 FPS target | Only report support if verified |
| Resolution | Backend-reported profiles | UI exposes only verified modes |
| Compatibility | CFW versions/models | Record exact model, firmware, CFW and backend versions |
| HFW/HEN | HEN enabled/disabled | No unsupported claim; record exact results |
| Game coverage | Multiple game engines | Record per-title pass/fail and notes |

## Required test record
- Console model:
- Firmware / CFW or HFW:
- HEN version and state (if applicable):
- webMAN MOD version/edition:
- Game title and ID:
- Destination and filesystem:
- Selected profile / FPS:
- Output file size and playback result:
- Stability notes:
