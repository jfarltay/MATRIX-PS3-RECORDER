#pragma once
#include <stdint.h>

namespace matrix {
enum class RecorderStatus : uint8_t {
    Unavailable = 0,
    Idle,
    Starting,
    Recording,
    Stopping,
    Error
};

enum class RecorderDestination : uint8_t { Hdd = 0, Usb = 1 };
enum class AudioSource : uint8_t { GameOnly = 0 };

struct RecorderSnapshot {
    RecorderStatus status;
    uint32_t elapsed_seconds;
    int32_t last_error;
    bool backend_ready;
};
}
