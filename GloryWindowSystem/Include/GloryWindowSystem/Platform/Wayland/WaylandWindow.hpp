#pragma once
#include "GloryWindowSystem/helper.hpp"
#include "GloryWindowSystem/Internal/Image.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandObjects.hpp"
#include <GloryWindowSystem/Input.hpp>
#include <GloryWindowSystem/LibLazyLoader.hpp>
#include <GloryWindowSystem/Types.hpp>
#include <GloryWindowSystem/Window.hpp>
#include <GloryWindowSystem/WindowHints.hpp>
#include <unordered_set>

namespace GloryWindowSystem {

struct KeyMapping;

struct WaylandMonitorScale {
  uint32_t scale = 1; // Changed to uint32_t for consistency
  WlOutputPtr output;
};

struct WaylandWindowState {
  // Current window properties - use consistent types
  uint32_t width = 800;
  uint32_t height = 600;
  uint32_t minWidth = 100; // More reasonable minimum
  uint32_t minHeight = 100;
  uint32_t maxWidth = UINT32_MAX; // Allow unlimited by default
  uint32_t maxHeight = UINT32_MAX;
  uint32_t fbWidth = 800; // Framebuffer dimensions
  uint32_t fbHeight = 600;

  // Aspect ratio (if constrained)
  uint32_t numer = 0; // Initialize to 0 (unconstrained)
  uint32_t denom = 0;

  struct {
    uint32_t width = 800;
    uint32_t height = 600;
    bool maximized;
    bool fullscreen;
    bool activated;
  } pending;

  std::string title = "Glory Window";

  // State flags - group logically
  struct StateFlags {
    bool configured = false;
    bool visible = false;
    bool transparent = false; // Fixed typo: "isTransperent"
    bool scaleFramebuffer = false;
    bool maximized = false;
    bool fullscreen = false;
    bool activated = false;
    bool valid = false;
    bool focused = false;
    bool floating = false;
  } state;

  // Window configuration
  struct WindowConfig {
    bool resizable = true;
    bool decorated = true;
    bool autoIconify = true;
  } config;
  // Framebuffer configuration
  FramebufferConfig framebuffer;

  // Context configuration
  ContextConfig context;

  std::string waylandAppId;
  // Wayland objects
  WlSurfacePtr surface;
  XdgSurfacePtr xdg_surface;
  XdgToplevelPtr xdg_toplevel;
  XdgActivationTokenV1Ptr xdg_activiation_token;
  // Buffer management
  ShmBuffer shmBuffer;
  uint32_t bufferScale;
  // frame buffer scaling
  WpFractionalScaleV1Ptr fractionalScale;
  uint32_t scalingNumerator;
  WpViewportPtr scalingViewport;
  Monitor *monitor;
  std::unordered_set<WaylandMonitorScale *>
      monitorsScale; // Changed from vector
  ZwpIdleInhibitorV1Ptr idleInhibitor;

  struct {
    bool enabled;
    WlBufferPtr buffer;
    WlFallbackEdge top, bottom, left, right;
    WlSurfacePtr focus;
    void reset() {
      if (enabled) {
        top.reset();
        bottom.reset();
        left.reset();
        right.reset();
        focus.reset();
        buffer.reset();
        enabled = false;
      }
    }
  } fallback;

  void resert() {
    // Reset top-level window components
    xdg_activiation_token.reset();
    xdg_toplevel.reset();
    xdg_surface.reset();
    surface.reset();

    // Reset scaling and fractional scale
    fractionalScale.reset();
    scalingViewport.reset();

    // Reset idle inhibitor
    idleInhibitor.reset();

    // Reset fallback
    fallback.reset();

    // Clear other state
    waylandAppId.clear();
  }
  uint32_t getMaxScale() const {
    uint32_t maxScale = 1;
    for (const auto *monitor : monitorsScale) {
      if (monitor->scale > maxScale) {
        maxScale = monitor->scale;
      }
    }
    return maxScale;
  }
};
class WaylandWindow : public IWindow {
  friend class WaylandMonitor;

public:
  Platform m_platformId = Platform::Wayland;

  // Manager-compatible constructors
  WaylandWindow(const std::string &title, const WindowConfig &config,
                const FramebufferConfig &fbConfig,
                const ContextConfig &contextConfig);
  // Optional: helper
  // static std::unique_ptr<IWindow>
  // CreateInstance(const std::string &title, const WindowConfig &config,
  //                const FramebufferConfig &fbConfig,
  //                const ContextConfig &contextConfig);
  virtual ~WaylandWindow() { Terminate(); }

  // Manual initialization
  bool CreateBuffer(int width, int height);
  void Terminate();
  void PresentBuffer();
  void DestroyBuffer();

  void Close();

  // Window Properties
  virtual void SetTitle(const std::string &title) override;
  virtual const std::string &GetTitle() override;
  virtual void SetSize(const uint32_t width, const uint32_t height) override;
  virtual void GetSize(uint32_t *width, uint32_t *height) override;
  virtual void SetPosition(const int32_t x, const int32_t y) override;
  virtual void GetPosition(int32_t &x, int32_t &y) override;
  virtual void GetFrameSize(int32_t *left, int32_t *top, int32_t *right,
                            int32_t *bottom) override;

  // Window State
  virtual void Show() override;
  virtual void Hide() override;
  virtual void Iconify() override;
  virtual void Maximize() override;
  virtual void Restore() override;
  virtual bool IsVisible() override;
  virtual bool IsIconified() override;
  virtual bool IsMaximized() override;
  virtual bool ShouldClose() override;
  virtual void SetShouldClose(const bool shouldClose) override;

  // Window Focus
  virtual void Focus() override;
  virtual bool IsFocused() override;
  virtual std::shared_ptr<EventBus> GetEventBuss() override;

  // Graphics Context
  // TODO: imlement some of the graphics api
  // virtual void MakeContextCurrent() override;
  // virtual void *GetCurrentContext() override;
  virtual void SwapBuffers() override;
  // virtual void SetSwapInterval(int interval) override;
  // virtual bool IsExtensionSupported(const char *extension) override;
  // virtual void *GetProcAddress(const char *procname) override;

  // === Additional WaylandWindow specific methods ===

  // GLFW-style drawing API - User controls drawing
  void *GetFramebuffer();
  size_t GetFramebufferByteSize() const;
  void GetFramebufferDimensions(int *width, int *height) const;
  bool IsFramebufferReady() const;

  // Resize handling
  void AckConfigureEvent();

  // Window state queries
  bool ShouldClose() const;
  bool IsVisible() const;
  bool IsConfigured() const;

  // Event handling
  void PollEvents() override;
  std::shared_ptr<EventBus> GetEventBus() { return m_event_bus; }
  // Monitor
  virtual Monitor *GetMonitor() const override;
  virtual void SetMonitor(Monitor *monitor, int32_t xpos, int32_t ypos,
                          uint32_t width, uint32_t height,
                          float refreshRate) override;

private:
  // Per-window data
  std::unique_ptr<WaylandWindowState> m_windowState;

  // we need to create them on init
  static std::shared_ptr<EventBus> m_event_bus;
  // std::unique_ptr<Input> m_input;

  bool m_shouldClose;

  // Initialization
  bool Create();

  // ======================= helpers
  void AcquireMonitor();
  void ReleaseMonitor();
  void SetContentAreaOpaque();
  wl_buffer *CreateShmBuffer(const GWSImage *image);
  void ResetPending();
  // buffer helper
  void ResizeFrameBuffer();
  bool Resize(uint32_t height, uint32_t width);
  void UpdateBufferScaleFromMonitors();
  // fallback helper
  void CreateFallbackDecoration();
  void CreateFallbackEdge(WlFallbackEdge *edge, wl_surface *parent,
                          wl_buffer *buffer, int32_t x, int32_t y,
                          uint32_t width, uint32_t height);
  void DestroyFallbackDecoration();
  bool CreateNativeSurface();
  // Wayland protocol listeners (static callbacks)
  // XDG shell listeners
  static void XdgSurfaceConfigure(void *data, xdg_surface *xdg_surface,
                                  uint32_t serial);
  static void XdgToplevelConfigure(void *data, xdg_toplevel *xdg_toplevel,
                                   int32_t width, int32_t height,
                                   wl_array *states);
  static void XdgToplevelClose(void *data, xdg_toplevel *xdg_toplevel);
  static void
  XdgActivationHandleDone(void *data,
                          struct xdg_activation_token_v1 *activationToken,
                          const char *token);
  // XDG WM Base listeners

  void XdgUpdateResolutionLimit();
  bool XdgCreateShellObjects();

  bool CreateShellObjects();
  void DestroyShellObjects();
  // Buffer listeners
  static void ReleaseBuffer(void *data, wl_buffer *buffer);

  static void SurfaceEnter(void *data, wl_surface *surface, wl_output *output);
  static void SurfaceLeave(void *data, wl_surface *surface, wl_output *output);
  static void FractionalScalePreferredScale(
      void *data, wp_fractional_scale_v1 *fractional_scale, uint32_t scale);

  // Static listener structures
  static const wl_buffer_listener bufferListener_;
  static const xdg_surface_listener xdgSurfaceListener_;
  static const xdg_toplevel_listener xdgToplevelListener_;
  // TODO: need to be initated and function implemented
  static const wl_surface_listener nativeSurfaceListener_;
  static const wp_fractional_scale_v1_listener fractionalScaleListener_;
  static const xdg_activation_token_v1_listener xdgActivationTokenListener_;
};
} // namespace GloryWindowSystem

