#pragma once
#include "GloryWindowSystem/Core.hpp"
#include "GloryWindowSystem/DataStrucure.hpp"
#include "GloryWindowSystem/WindowHints.hpp"
#include <GloryWindowSystem/Window.hpp>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>

#ifdef GLORY_WAYLAND
#include "GloryWindowSystem/Platform/Wayland/WaylandContext.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include <GloryWindowSystem/Platform/Wayland/Platform.h>

#endif
namespace GloryWindowSystem {
// Forward declarations for platform-specific context management
// T is Implementation of IWindow
template <typename T> class GLORY_API WindowSystemManager {
public:
  static bool Init() {
    std::cout << "WindowSystemManager::Init() called" << std::endl;
    std::cout << "Type T: " << typeid(T).name() << std::endl;
    std::cout << "m_initialized: " << m_initialized << std::endl;

    if (m_initialized) {
      return true; // Already initialized
    }

    std::cout << "About to call InitPlatform with type: "
              << typeid(std::shared_ptr<T>).name() << std::endl;

    try {
      m_initialized = InitPlatform<std::shared_ptr<T>>(m_windows);

      std::cout << "InitPlatform returned: " << m_initialized << std::endl;
    } catch (const std::exception &e) {
      std::cerr << "Exception in InitPlatform: " << e.what() << std::endl;
      return false;
    } catch (...) {
      std::cerr << "Unknown exception in InitPlatform" << std::endl;
      return false;
    }
    return true;
  }

  // Create window with explicit dimensions and title
  static std::shared_ptr<T> CreateWindow(uint32_t width, uint32_t height,
                                         const std::string &title) {
    WindowHints hints;
    hints.setWindowSize(static_cast<int>(width), static_cast<int>(height));
    return CreateWindow(title, hints);
  }

  // Create window with hints (recommended method)
  static std::shared_ptr<T>
  CreateWindow(const std::string &title,
               const WindowHints &hints = WindowHints{}) {
    if (!m_initialized) {
      return nullptr; // Should be initialized first
    }

    // Create window configuration from hints
    WindowConfig config = CreateWindowConfig(hints);
    FramebufferConfig fbConfig = CreateFramebufferConfig(hints);
    ContextConfig contextConfig = CreateContextConfig(hints);

#ifdef GLORY_WAYLAND
    // For Wayland, use the context to create windows
    if constexpr (std::is_same_v<T, WaylandWindow>) {
      auto context = WaylandContext::GetInstance();
      if (!context || !context->IsInitialized()) {
        GWS_ERROR(GWSErrorCode::InitializationFailed,
                  "Wayland context not initialized",
                  "Context must be initialized before creating windows");
        return nullptr;
      }

      auto window =
          context->CreateWindow(title, config, fbConfig, contextConfig);
      // Note: WaylandContext handles adding to window list internally
      return std::static_pointer_cast<T>(window);
    }
#endif

    // Create window with configuration
    auto window = std::make_shared<T>(title, config, fbConfig, contextConfig);
    if (window) {
      m_windows.PushFront(window);
      return window;
    }

    return nullptr;
  }

  // Set default hints for all new windows
  static void SetDefaultHints(const WindowHints &hints) {
    s_defaultHints = hints;
  }

  // Get current default hints
  static const WindowHints &GetDefaultHints() { return s_defaultHints; }

  // Update hints for existing window (if supported by platform)
  static bool UpdateWindowHints(const std::shared_ptr<T> &window,
                                const WindowHints &hints) {
    if (!window) {
      return false;
    }

    return window->UpdateFromHints(hints);
  }

  static bool DestroyWindow(const std::shared_ptr<T> &window) {
    if (!window) {
      return false;
    }
#ifdef GLORY_WAYLAND
    // For Wayland, the context handles window cleanup automatically
    if constexpr (std::is_same_v<T, WaylandWindow>) {
      // WaylandContext will handle removal from its internal list
      // We still need to remove from our list for consistency
      return m_windows.Delete(window);
    }
#endif
    // Call window's cleanup/destruction method if it exists
    window->Destroy();

    // Remove from our list
    return m_windows.Delete(window);
  }

  static void Terminate() {
#ifdef GLORY_WAYLAND
    // For Wayland, terminate the context first
    if constexpr (std::is_same_v<T, WaylandWindow>) {
      auto context = WaylandContext::GetInstance();
      if (context) {
        context->Terminate();
      }
    }
#endif
    // Destroy all remaining windows
    auto current = m_windows.GetHead();
    while (current) {
      if (current->GetValue()) {
        delete current->GetValue().get();
      }
      current = current->GetNext();
    }

    m_windows.Clear();
    m_initialized = false;
  }

  static bool IsInitialized() { return m_initialized; }

  static size_t GetWindowCount() {
#ifdef GLORY_WAYLAND
    if constexpr (std::is_same_v<T, WaylandWindow>) {
      auto context = WaylandContext::GetInstance();
      if (context && context->IsInitialized()) {
        return context->GetWindowCount();
      }
    }
#endif
    return m_windows.Size();
  }
#ifdef GLORY_WAYLAND
  static std::shared_ptr<WaylandContext> GetWaylandContext() {
    if constexpr (std::is_same_v<T, WaylandWindow>) {
      return WaylandContext::GetInstance();
    }
    return nullptr;
  }

  // static void SetMonitorCallback(WaylandMonitor::MonitorCallback callback) {
  //   if constexpr (std::is_same_v<T, WaylandWindow>) {
  //     auto context = WaylandContext::GetInstance();
  //     if (context && context->IsInitialized()) {
  //       context->SetMonitorCallback(callback);
  //     }
  //   }
  // }
#endif

private:
  WindowSystemManager() = default;
  ~WindowSystemManager() = default;

  // Prevent copying
  WindowSystemManager(const WindowSystemManager &) = delete;
  WindowSystemManager &operator=(const WindowSystemManager &) = delete;

  // Create configuration structures from hints
  static WindowConfig CreateWindowConfig(const WindowHints &hints) {
    WindowConfig config;
    config.width = hints.get<WindowHint::Width>();
    config.height = hints.get<WindowHint::Height>();
    config.resizable = hints.get<WindowHint::Resizable>();
    config.decorated = hints.get<WindowHint::Decorated>();
    config.focused = hints.get<WindowHint::Focused>();
    config.floating = hints.get<WindowHint::Floating>();
    config.maximized = hints.get<WindowHint::Maximized>();
    config.visible = hints.get<WindowHint::Visible>();
    config.autoIconify = hints.get<WindowHint::AutoIconify>();

#ifdef GLORY_WAYLAND
    config.waylandAppId = hints.get<WindowHint::WaylandAppId>();
#endif
#ifdef GLORY_X11
    config.x11ClassName = hints.get<WindowHint::X11ClassName>();
#endif
#ifdef GLORY_COCOA
    config.cocoaFrameName = hints.get<WindowHint::CocoaFrameName>();
#endif

    return config;
  }

  static FramebufferConfig CreateFramebufferConfig(const WindowHints &hints) {
    FramebufferConfig config;
    config.redBits = hints.get<WindowHint::RedBits>();
    config.greenBits = hints.get<WindowHint::GreenBits>();
    config.blueBits = hints.get<WindowHint::BlueBits>();
    config.alphaBits = hints.get<WindowHint::AlphaBits>();
    config.depthBits = hints.get<WindowHint::DepthBits>();
    config.stencilBits = hints.get<WindowHint::StencilBits>();
    config.samples = hints.get<WindowHint::Samples>();
    return config;
  }

  static ContextConfig CreateContextConfig(const WindowHints &hints) {
    ContextConfig config;
    config.majorVersion = hints.get<WindowHint::ContextVersionMajor>();
    config.minorVersion = hints.get<WindowHint::ContextVersionMinor>();
    config.forwardCompat = hints.get<WindowHint::OpenGLForwardCompat>();
    config.debugContext = hints.get<WindowHint::OpenGLDebugContext>();
    config.profile = hints.get<WindowHint::OpenGLProfile>();
    return config;
  }

  static WindowNode<std::shared_ptr<T>> m_windows;
  static bool m_initialized;
  static WindowHints s_defaultHints;
};
template <typename T>
WindowNode<std::shared_ptr<T>> WindowSystemManager<T>::m_windows;

template <typename T> bool WindowSystemManager<T>::m_initialized = false;

template <typename T> WindowHints WindowSystemManager<T>::s_defaultHints;

} // namespace GloryWindowSystem
// Platform-specific window backend selection
#ifdef GLORY_WAYLAND

using WindowBackend = GloryWindowSystem::WaylandWindow;
#endif

#ifdef GLORY_X11
#include <GloryWindowSystem/Platform/X11/X11Window.hpp>
using WindowBackend = GloryWindowSystem::X11Window;
#endif

#ifdef GLORY_COCOA
#include <GloryWindowSystem/Platform/Cocoa/CocoaWindow.hpp>
using WindowBackend = GloryWindowSystem::CocoaWindow;
#endif

#if defined(GLORY_COCOA) || defined(GLORY_WAYLAND) || defined(GLORY_X11)
// Final alias that works across all platforms
using WindowManager = GloryWindowSystem::WindowSystemManager<WindowBackend>;

#else
#error                                                                         \
    "No supported platform defined. Please define GLORY_WAYLAND, GLORY_X11, or GLORY_COCOA"
#endif