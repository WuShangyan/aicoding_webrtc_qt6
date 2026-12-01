#include "ixrtc_engine.h"

#include <memory>

namespace {

class XRTCEngineImpl final : public IXRTCEngine {};

}  // namespace

IXRTCEngine::~IXRTCEngine() = default;

std::unique_ptr<IXRTCEngine> IXRTCEngine::Create() {
    return std::make_unique<XRTCEngineImpl>();
}
