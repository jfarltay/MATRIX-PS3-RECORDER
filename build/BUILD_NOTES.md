# Build notes

This project currently contains portable C++ interfaces and a deliberately non-functional backend stub.

Before producing a PKG/SPRX:
1. Select and document the exact PS3 SDK/toolchain (for example, an open-source homebrew toolchain where licensing permits).
2. Add PS3-specific entry points and required metadata.
3. Implement capability detection and safe command transport.
4. Implement reliable recording-state confirmation and timeout handling.
5. Add packaging scripts only after a clean build is reproducible.
6. Test on physical hardware and publish toolchain/version details.

Do not treat this scaffold as an installable build.
