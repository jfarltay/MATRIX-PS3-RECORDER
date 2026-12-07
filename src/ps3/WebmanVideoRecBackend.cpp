#include "WebmanVideoRecBackend.h"

namespace matrix {
WebmanVideoRecBackend::WebmanVideoRecBackend()
    : initialized_(false) {
    state_.status = RecorderStatus::Unavailable;
    state_.elapsed_seconds = 0;
    state_.last_error = 0;
    state_.backend_ready = false;
}

bool WebmanVideoRecBackend::initialize() {
    // TODO(backend): detect webMAN MOD and verify its recorder capability.
    // Do not infer availability from the presence of a web server alone.
    initialized_ = false;
    state_.status = RecorderStatus::Unavailable;
    state_.backend_ready = false;
    return false;
}

bool WebmanVideoRecBackend::is_available() const {
    return initialized_ && state_.backend_ready;
}

bool WebmanVideoRecBackend::start(const RecorderConfig&) {
    // Intentionally fail closed until command transport, status detection,
    // and start/stop de-duplication are implemented and tested.
    state_.last_error = -1;
    state_.status = RecorderStatus::Unavailable;
    return false;
}

bool WebmanVideoRecBackend::stop() {
    state_.last_error = -1;
    return false;
}

RecorderSnapshot WebmanVideoRecBackend::snapshot() const {
    return state_;
}

const char* WebmanVideoRecBackend::name() const {
    return "webMAN MOD adapter (stub)";
}
}
