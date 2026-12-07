#pragma once
#include "../common/RecorderState.h"
#include "../common/RecorderConfig.h"

namespace matrix {
class RecorderBackend {
public:
    virtual ~RecorderBackend() {}
    virtual bool initialize() = 0;
    virtual bool is_available() const = 0;
    virtual bool start(const RecorderConfig& config) = 0;
    virtual bool stop() = 0;
    virtual RecorderSnapshot snapshot() const = 0;
    virtual const char* name() const = 0;
};
}
