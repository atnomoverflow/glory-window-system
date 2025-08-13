#pragma once
#include "GloryWindowSystem/helper.hpp"

#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include <GloryWindowSystem/Platform/Wayland/WaylandObjects.hpp>

namespace GloryWindowSystem {
// Key repeat state access
struct KeyRepeatState {
  WaylandWindow *focusedWindow;
  uint32_t scancode;
  uint32_t key;
  uint32_t mods;
};
class GLORY_API WaylandGlobalState {

public:
  static std::shared_ptr<WaylandGlobalState> GetInstance();

  WaylandGlobalState();
  ~WaylandGlobalState();
  bool Initialize();
  static bool ConnectToWaylandAPI();
  static bool InitializeWayland();
  // delete copy constructor
  WaylandGlobalState(WaylandGlobalState &) = delete;
  // delete copy operator
  WaylandGlobalState operator=(WaylandGlobalState &) = delete;

  // getters
  wl_display *GetDisplay() const;
  wl_registry *GetRegistry() const;
  wl_compositor *GetCompositor() const;
  wl_subcompositor *GetSubcompositor() const;
  wl_shm *GetShm() const;
  wl_seat *GetSeat() const;
  wp_viewporter *GetViewporter() const;
  xdg_wm_base *GetXdgWmBase() const;
  xdg_activation_v1 *GetXdgActivation() const;
  uint32_t GetSerial() const;
  // Input devices
  wl_keyboard *GetKeyboard() const;
  wl_pointer *GetPointer() const;
  wl_touch *GetTouch() const;
  WaylandWindow *GetFoucsedWindow() const;

  // Extensions
  zwp_idle_inhibit_manager_v1 *GetIdleInhibitorManager() const;
  wp_fractional_scale_manager_v1 *GetFractionalScaleManager() const;

  static std::string GetTag();

  // Initialization and cleanup
  void Cleanup();
  bool IsInitialized() const { return initialized_; }
  void SetIdleInhibitor(wl_surface *surface,
                        zwp_idle_inhibitor_v1 *idleInhibitor, bool flag);
  // Timer access methods
  int GetKeyRepeatTimerFd() const { return keyRepeatTimerfd_; }
  int GetCursorTimerFd() const { return cursorTimerfd_; }
  libdecor *GetLibDecorContext() const;

  // Key repeat management
  void StartKeyRepeat(WaylandWindow *window, uint32_t scancode, uint32_t key,
                      uint32_t mods);
  void StopKeyRepeat();

  const KeyRepeatState &GetKeyRepeatState() const { return keyRepeat_; }

private:
  std::string GenrateTag() const;

  // ========================= handling listener =========================
  // Registry listeners
  static void GlobaleEnter(void *data, wl_registry *registry, uint32_t id,
                           const char *interface, uint32_t version);
  static void GlobaleRemover(void *data, wl_registry *registry, uint32_t id);

  // XDG base
  static void XdgBasePing(void *data, struct xdg_wm_base *xdg_wm_base,
                          uint32_t serial);
  // Seat listeners
  static void SeatCapabilities(void *data, wl_seat *seat,
                               uint32_t capabilities);
  static void SeatName(void *data, wl_seat *seat, const char *name);

  // ========================= handling listener =========================

private:
  static bool initialized_;
  // Timer file descriptors for event handling
  int keyRepeatTimerfd_;
  int cursorTimerfd_;
  WaylandWindow *keyboardFocus_;
  // Key repeat state
  KeyRepeatState keyRepeat_;

  uint32_t serial;
  // Core Wayland globals only
  static WlDisplayPtr display_;
  static WlRegistryPtr registry_;
  static WlCompositorPtr compositor_;
  static WlSubCompositorPtr subcompositor_;
  static WlShmPtr shm_;
  static WlSeatPtr seat_;
  static WpViewporterPtr viewporter_;
  static XdgWmBasePtr xdgWmBase_;
  static XdgActivationV1Ptr activationManager_;
  // Input devices
  static WlKeyboardPtr keyboard_;
  static WlPointerPtr pointer_;
  static WlTouchPtr touch_;
  static ZwpIdleInhibitManagerV1Ptr idleInhibitManager_;
  static WpFractionalScaleManagerV1Ptr fractionalScaleManager_;
  static LibDecorPtr libdecorContext_;

  // Extensions
  static const wl_registry_listener registryListener_;
  static const wl_seat_listener seatListener_;
  static const xdg_wm_base_listener xdgWmBaseListener_;
  static const wl_output_listener outputListener_;

  static std::string tag_;
  static std::shared_ptr<WaylandGlobalState> instance_;
};

} // namespace GloryWindowSystem