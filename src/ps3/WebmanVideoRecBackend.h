#pragma once
#include "RecorderBackend.h"

namespace matrix {
// Adapter boundary for an installed, compatible webMAN MOD recorder.
// The implementation must not silently send toggle commands twice.
class WebmanVideoRecBackend : public RecorderBackend {
public:
    WebmanVideoRecBackend();
    bool initialize() override;
    bool is_available() const override;
    bool start(const RecorderConfig& config) override;
    bool stop() override;
    RecorderSnapshot snapshot() const override;
    const char* name() const override;
private:
    RecorderSnapshot state_;
    bool initialized_;
};
}
