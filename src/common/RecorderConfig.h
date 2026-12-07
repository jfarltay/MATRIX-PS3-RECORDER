#pragma once
#include <stdint.h>

namespace matrix {
enum class Destination : uint8_t { Hdd = 0, Usb = 1 };
enum class TargetFps : uint8_t { Fps30 = 30, Fps60 = 60 };
enum class VideoProfile : uint8_t {
    BackendDefault = 0,
    Low,
    Standard,
    High
};

struct RecorderConfig {
    Destination destination;
    TargetFps target_fps;
    VideoProfile profile;
    uint32_t duration_limit_seconds; // 0 means manual stop
    bool game_audio_only;            // microphone capture is intentionally unsupported
    bool shortcut_enabled;
};
}
