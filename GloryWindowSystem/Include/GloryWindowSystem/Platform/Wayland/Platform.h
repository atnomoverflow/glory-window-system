// WaylandInit.hpp - Template specialization implementation
#pragma once
#include <iostream>

#ifdef GLORY_WAYLAND
#include "GloryWindowSystem/DataStrucure.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandContext.hpp"
#include "GloryWindowSystem/Window.hpp"

namespace GloryWindowSystem {

// Template specialization implementation using WaylandContext
template <>
inline bool InitPlatform<std::shared_ptr<WaylandWindow>>(
    WindowNode<std::shared_ptr<WaylandWindow>>& windows) {
    
    std::cout << "InitPlatform<WaylandWindow> - Starting Wayland initialization" << std::endl;
    
    try {
        // Get the WaylandContext singleton and initialize it
        auto context = WaylandContext::GetInstance();
        if (!context) {
            GWS_ERROR(GWSErrorCode::InitializationFailed,
                      "Failed to get WaylandContext instance",
                      "Could not create context singleton");
            return false;
        }
        
        // Initialize the context with the window node
        if (!context->Initialize(windows)) {
            GWS_ERROR(GWSErrorCode::InitializationFailed,
                      "Failed to initialize Wayland context",
                      "Context initialization failed");
            return false;
        }
        
        std::cout << "InitPlatform<WaylandWindow> - Successfully initialized" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        GWS_ERROR(GWSErrorCode::InitializationFailed,
                  "Exception during Wayland initialization", 
                  e.what());
        return false;
    } catch (...) {
        GWS_ERROR(GWSErrorCode::InitializationFailed,
                  "Unknown exception during Wayland initialization",
                  "An unknown error occurred");
        return false;
    }
}

} // namespace GloryWindowSystem

#endif // GLORY_WAYLAND