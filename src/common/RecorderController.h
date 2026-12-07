#pragma once
#include "RecorderBackend.h"

namespace matrix {
class RecorderController {
public:
    explicit RecorderController(RecorderBackend& backend);
    bool initialize();
    bool start(const RecorderConfig& config);
    bool stop();
    RecorderSnapshot status() const;
private:
    RecorderBackend& backend_;
    bool ready_;
};
}
