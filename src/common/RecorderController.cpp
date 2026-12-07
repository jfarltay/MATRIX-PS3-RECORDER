#include "RecorderController.h"

namespace matrix {
RecorderController::RecorderController(RecorderBackend& backend)
    : backend_(backend), ready_(false) {}

bool RecorderController::initialize() {
    ready_ = backend_.initialize() && backend_.is_available();
    return ready_;
}

bool RecorderController::start(const RecorderConfig& config) {
    if (!ready_ || !backend_.is_available()) return false;
    const RecorderSnapshot current = backend_.snapshot();
    if (current.status == RecorderStatus::Recording ||
        current.status == RecorderStatus::Starting ||
        current.status == RecorderStatus::Stopping) {
        return false;
    }
    return backend_.start(config);
}

bool RecorderController::stop() {
    if (!ready_ || !backend_.is_available()) return false;
    const RecorderSnapshot current = backend_.snapshot();
    if (current.status != RecorderStatus::Recording) return false;
    return backend_.stop();
}

RecorderSnapshot RecorderController::status() const {
    return backend_.snapshot();
}
}
