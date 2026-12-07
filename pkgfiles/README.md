# XMB package assets

The build workflow creates the package-facing PNG files from the editable SVG artwork in `assets/xmb/`. The WAV signature tone is bundled as an application asset. XMB's native background-music slot requires an ATRAC3 `SND0.AT3`; no unverified encoder is bundled, so the WAV is not falsely labelled as an XMB-compatible AT3 file.
