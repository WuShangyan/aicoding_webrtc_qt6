#ifndef WEBRTC_ENGINE_IXRTC_ENGINE_H_
#define WEBRTC_ENGINE_IXRTC_ENGINE_H_

#include <memory>

#include "xrtc_engine_export.h"

class XRTC_ENGINE_EXPORT IXRTCEngine {
public:
    virtual ~IXRTCEngine() = 0;

    static std::unique_ptr<IXRTCEngine> Create();
};

#endif  // WEBRTC_ENGINE_IXRTC_ENGINE_H_
