
#include "GloryWindowSystem/Platform/Wayland/WaylandGlobaleState.hpp"
#include "GloryWindowSystem/Core.hpp"
#include "GloryWindowSystem/Logger.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandAPI.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandContext.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandMonitor.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandObjects.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include "GloryWindowSystem/Types.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <sys/timerfd.h>

bool GloryWindowSystem::WaylandGlobalState::initialized_ = false;
std::string GloryWindowSystem::WaylandGlobalState::tag_ = std::format(
    "Glory-{}.{}.{}", GWS_VERSION_MAJOR, GWS_VERSION_MINOR, GWS_VERSION_PATCH);
GloryWindowSystem::WlDisplayPtr
    GloryWindowSystem::WaylandGlobalState::display_(nullptr);
GloryWindowSystem::WlRegistryPtr
    GloryWindowSystem::WaylandGlobalState::registry_(nullptr);
GloryWindowSystem::WlCompositorPtr
    GloryWindowSystem::WaylandGlobalState::compositor_(nullptr);
GloryWindowSystem::WlSubCompositorPtr
    GloryWindowSystem::WaylandGlobalState::subcompositor_(nullptr);
GloryWindowSystem::WlShmPtr
    GloryWindowSystem::WaylandGlobalState::shm_(nullptr);
GloryWindowSystem::WlSeatPtr
    GloryWindowSystem::WaylandGlobalState::seat_(nullptr);
GloryWindowSystem::WpViewporterPtr
    GloryWindowSystem::WaylandGlobalState::viewporter_(nullptr);
GloryWindowSystem::XdgWmBasePtr
    GloryWindowSystem::WaylandGlobalState::xdgWmBase_(nullptr);
GloryWindowSystem::LibDecorPtr
    GloryWindowSystem::WaylandGlobalState::libdecorContext_(nullptr);
// Input devices
GloryWindowSystem::WlKeyboardPtr
    GloryWindowSystem::WaylandGlobalState::keyboard_(nullptr);
GloryWindowSystem::WlPointerPtr
    GloryWindowSystem::WaylandGlobalState::pointer_(nullptr);
GloryWindowSystem::WlTouchPtr
    GloryWindowSystem::WaylandGlobalState::touch_(nullptr);
GloryWindowSystem::ZwpIdleInhibitManagerV1Ptr
    GloryWindowSystem::WaylandGlobalState::idleInhibitManager_(nullptr);
GloryWindowSystem::WpFractionalScaleManagerV1Ptr
    GloryWindowSystem::WaylandGlobalState::fractionalScaleManager_(nullptr);
GloryWindowSystem::XdgActivationV1Ptr
    GloryWindowSystem::WaylandGlobalState::activationManager_(nullptr);

std::shared_ptr<GloryWindowSystem::WaylandGlobalState>
    GloryWindowSystem::WaylandGlobalState::instance_ = nullptr;

const wl_registry_listener
    GloryWindowSystem::WaylandGlobalState::registryListener_ = {
        .global = GlobaleEnter, .global_remove = GlobaleRemover};

const wl_seat_listener GloryWindowSystem::WaylandGlobalState::seatListener_ = {
    .capabilities = [](void *, auto *, auto) {}, // Empty lambda
    .name = [](void *, auto *, auto) {}          // Empty lambda
};
const xdg_wm_base_listener
    GloryWindowSystem::WaylandGlobalState::xdgWmBaseListener_ = {
        .ping = XdgBasePing};
const wl_output_listener
    GloryWindowSystem::WaylandGlobalState::outputListener_ = {

};
void GloryWindowSystem::WaylandGlobalState::SeatName(void *data, wl_seat *seat,
                                                     const char *name) {
  // This function can be empty if you don't need seat names
  // But it MUST exist - it cannot be nullptr!
  if (name) {
    std::cout << "Seat name: " << name << std::endl;
  }
  // You can leave the function body empty if you don't need this functionality
}
std::shared_ptr<GloryWindowSystem::WaylandGlobalState>
GloryWindowSystem::WaylandGlobalState::GetInstance() {
  if (!instance_) {
    // Use private constructor helper or make_shared with custom deleter
    instance_ = std::shared_ptr<WaylandGlobalState>(new WaylandGlobalState());
  }
  return instance_;
}

bool GloryWindowSystem::WaylandGlobalState::Initialize() {
  // Create timer file descriptors for event handling
  keyRepeatTimerfd_ =
      timerfd_create(CLOCK_MONOTONIC, TFD_CLOEXEC | TFD_NONBLOCK);
  if (keyRepeatTimerfd_ == -1) {
    // Log error but don't fail initialization
    keyRepeatTimerfd_ = -1;
  }

  cursorTimerfd_ = timerfd_create(CLOCK_MONOTONIC, TFD_CLOEXEC | TFD_NONBLOCK);
  if (cursorTimerfd_ == -1) {
    // Log error but don't fail initialization
    cursorTimerfd_ = -1;
  }

  // Initialize key repeat state
  keyRepeat_ = {};
  if (!ConnectToWaylandAPI())
    return false;
  if (!InitializeWayland())
    return false;
  return true;
}

bool GloryWindowSystem::WaylandGlobalState::InitializeWayland() {

  auto context = WaylandContext::GetInstance();
  if (!context) {
    // Handle error
    return false;
  }

  // Get needed components
  auto waylandAPI = context->GetAPI();
  // init api with librairy and symbole
  if (!waylandAPI->Init()) {
    return false;
  }

  registry_.reset(wl_display_get_registry(display_.get()));

  wl_registry_add_listener(registry_.get(), &registryListener_, NULL);
  // Sync so we got all registry objects
  waylandAPI->display->roundtrip(display_.get());

  // Sync so we got all initial output events
  waylandAPI->display->roundtrip(display_.get());

  if (!shm_) {
    GWS_ERROR(GWSErrorCode::InitializationFailed, "Failed to find wl_shm",
              "Wayland: Failed to find wl_shm in your compositor");
    return false;
  }

  return true;
}

bool GloryWindowSystem::WaylandGlobalState::ConnectToWaylandAPI() {

  if (initialized_)
    return true;

  auto api = WaylandAPI::GetInstance();

  if (!api) {
    GWS_ERROR(GWSErrorCode::OutOfMemory,
              "Failed to allocate WaylandAPI structure",
              "Failed to allocate enought memory for the client loader");
    return false;
  }

  wl_display *display = api->ConnectToWaylandDisplay();

  if (!display) {
    GWS_ERROR(GWSErrorCode::WaylandConnectionFailed,
              "Wayland connection failed",
              "wl_display_connect returned null — unable to connect to the "
              "Wayland compositor. "
              "Ensure a Wayland session is running and libwayland-client is "
              "functional.");
    return false;
  }

  display_.reset(display);

  initialized_ = true;
  return true;
}

GloryWindowSystem::WaylandGlobalState::WaylandGlobalState()
    : keyboardFocus_(nullptr), serial(0) {
  // Constructor body can be left empty or used to set up non-static defaults
}
GloryWindowSystem::WaylandGlobalState::~WaylandGlobalState() { Cleanup(); }

// getters
wl_display *GloryWindowSystem::WaylandGlobalState::GetDisplay() const {
  return display_.get();
}
wl_registry *GloryWindowSystem::WaylandGlobalState::GetRegistry() const {
  return registry_.get();
}
wl_compositor *GloryWindowSystem::WaylandGlobalState::GetCompositor() const {
  return compositor_.get();
}
wl_subcompositor *
GloryWindowSystem::WaylandGlobalState::GetSubcompositor() const {
  return subcompositor_.get();
}
wl_shm *GloryWindowSystem::WaylandGlobalState::GetShm() const {
  return shm_.get();
}
wl_seat *GloryWindowSystem::WaylandGlobalState::GetSeat() const {
  return seat_.get();
}
wp_viewporter *GloryWindowSystem::WaylandGlobalState::GetViewporter() const {
  return viewporter_.get();
}
xdg_wm_base *GloryWindowSystem::WaylandGlobalState::GetXdgWmBase() const {
  return xdgWmBase_.get();
}
xdg_activation_v1 *
GloryWindowSystem::WaylandGlobalState::GetXdgActivation() const {
  return activationManager_.get();
}
uint32_t GloryWindowSystem::WaylandGlobalState::GetSerial() const {
  return serial;
}
GloryWindowSystem::libdecor *GloryWindowSystem::WaylandGlobalState::GetLibDecorContext() const {
  return libdecorContext_.get();
}
// Input devices
wl_keyboard *GloryWindowSystem::WaylandGlobalState::GetKeyboard() const {
  return keyboard_.get();
}
wl_pointer *GloryWindowSystem::WaylandGlobalState::GetPointer() const {
  return pointer_.get();
}
wl_touch *GloryWindowSystem::WaylandGlobalState::GetTouch() const {
  return touch_.get();
}
GloryWindowSystem::WaylandWindow *
GloryWindowSystem::WaylandGlobalState::GetFoucsedWindow() const {
  return keyboardFocus_;
}
// Extensions
zwp_idle_inhibit_manager_v1 *
GloryWindowSystem::WaylandGlobalState::GetIdleInhibitorManager() const {
  return idleInhibitManager_.get();
}
wp_fractional_scale_manager_v1 *
GloryWindowSystem::WaylandGlobalState::GetFractionalScaleManager() const {
  return fractionalScaleManager_.get();
}

std::string GloryWindowSystem::WaylandGlobalState::GetTag() { return tag_; }

void GloryWindowSystem::WaylandGlobalState::Cleanup() {
  // Close timer file descriptors
  if (keyRepeatTimerfd_ >= 0) {
    close(keyRepeatTimerfd_);
    keyRepeatTimerfd_ = -1;
  }

  if (cursorTimerfd_ >= 0) {
    close(cursorTimerfd_);
    cursorTimerfd_ = -1;
  }
  keyboard_.reset();
  pointer_.reset();
  touch_.reset();
  seat_.reset();
  idleInhibitManager_.reset();
  fractionalScaleManager_.reset();
  viewporter_.reset();
  xdgWmBase_.reset();
  subcompositor_.reset();
  shm_.reset();
  compositor_.reset();
  registry_.reset();
  display_.reset();
}

void GloryWindowSystem::WaylandGlobalState::SetIdleInhibitor(
    wl_surface *surface, zwp_idle_inhibitor_v1 *idleInhibitor, bool flag) {
  if (!flag && idleInhibitor) {
    zwp_idle_inhibitor_v1_destroy(idleInhibitor);
    idleInhibitor = nullptr;
    return;
  }
  idleInhibitor = zwp_idle_inhibit_manager_v1_create_inhibitor(
      idleInhibitManager_.get(), surface);

  if (!idleInhibitor) {
    GWS_WARNING(GWSErrorCode::WaylandProtocolError,
                "Wayland: failed to create idle inhibtor", "");
  }
}

// ========================= handling listener =========================
// Registry listeners
void GloryWindowSystem::WaylandGlobalState::GlobaleEnter(
    void *data, struct wl_registry *registry, uint32_t name,
    const char *interface, uint32_t version) {

  if (std::strcmp(interface, wl_compositor_interface.name) == 0) {
    compositor_.reset((wl_compositor *)wl_registry_bind(
        registry, name, &wl_compositor_interface,
        std::min(uint32_t(4), version)));
  } else if (std::strcmp(interface, wl_subcompositor_interface.name) == 0) {
    subcompositor_.reset((wl_subcompositor *)wl_registry_bind(
        registry, name, &wl_subcompositor_interface, 1));
  } else if (std::strcmp(interface, wl_shm_interface.name) == 0) {
    shm_.reset(
        (wl_shm *)wl_registry_bind(registry, name, &wl_shm_interface, 1));
  } else if (std::strcmp(interface, xdg_wm_base_interface.name) == 0) {
    xdgWmBase_.reset((xdg_wm_base *)wl_registry_bind(
        registry, name, &xdg_wm_base_interface, version));
    xdg_wm_base_add_listener(xdgWmBase_.get(), &xdgWmBaseListener_, data);
  } else if (std::strcmp(interface, wl_seat_interface.name) == 0) {
    if (!seat_.get()) {
      seat_.reset((wl_seat *)wl_registry_bind(
          registry, name, &wl_seat_interface, std::min(uint32_t(7), version)));
      if (seat_.get()) {
        auto context = WaylandContext::GetInstance();
        if (context && context->IsInitialized()) {
          auto waylandAPI = context->GetAPI();
          waylandAPI->input->seat.AddListener(seat_.get(), &seatListener_,
                                              data);
        }
      }
    }
  } else if (strcmp(interface, wl_output_interface.name) == 0) {
    WaylandMonitor::AddOutput(name, version);

  } else if (std::strcmp(interface, wp_viewporter_interface.name) == 0) {
    viewporter_.reset((wp_viewporter *)wl_registry_bind(
        registry, name, &wp_viewporter_interface, 1));
  } else if (strcmp(interface, zwp_idle_inhibit_manager_v1_interface.name) ==
             0) {
    idleInhibitManager_.reset((zwp_idle_inhibit_manager_v1 *)wl_registry_bind(
        registry_.get(), name, &zwp_idle_inhibit_manager_v1_interface, 1));

  } else if (strcmp(interface, wp_fractional_scale_manager_v1_interface.name) ==
             0) {
    fractionalScaleManager_.reset(
        (wp_fractional_scale_manager_v1 *)wl_registry_bind(
            registry_.get(), name, &wp_fractional_scale_manager_v1_interface,
            1));
  } else if (strcmp(interface, "xdg_activation_v1") == 0) {
    activationManager_.reset((xdg_activation_v1 *)wl_registry_bind(
        registry, name, &xdg_activation_v1_interface, 1));
  }
}

void GloryWindowSystem::WaylandGlobalState::GlobaleRemover(
    void *data, wl_registry *registry, uint32_t id) {

  (void)data;
  (void)registry;
  WaylandMonitor::RemoveOutput(id);
  // TODO: we will use the monitor thing to handle notification of disconnected
}

// Xdg Base
void GloryWindowSystem::WaylandGlobalState::XdgBasePing(
    void *data, struct xdg_wm_base *xdg_wm_base, uint32_t serial) {
  (void)data;
  xdg_wm_base_pong(xdg_wm_base, serial);
}
// seat (inputs)
void GloryWindowSystem::WaylandGlobalState::SeatCapabilities(
    void *data, wl_seat *seat, uint32_t capabilities) {
  WaylandGlobalState *globalState = static_cast<WaylandGlobalState *>(data);

  // Handle keyboard capability
  if (capabilities & WL_SEAT_CAPABILITY_KEYBOARD) {
    if (!globalState->keyboard_.get()) {
      globalState->keyboard_.reset(wl_seat_get_keyboard(seat));
      // Set up keyboard listener here if you have one
    }
  } else {
    if (globalState->keyboard_.get()) {
      globalState->keyboard_.reset();
    }
  }

  // Handle pointer capability
  if (capabilities & WL_SEAT_CAPABILITY_POINTER) {
    if (!globalState->pointer_.get()) {
      globalState->pointer_.reset(wl_seat_get_pointer(seat));
      // Set up pointer listener here if you have one
    }
  } else {
    if (globalState->pointer_.get()) {
      globalState->pointer_.reset();
    }
  }

  // Handle touch capability
  if (capabilities & WL_SEAT_CAPABILITY_TOUCH) {
    if (!globalState->touch_.get()) {
      globalState->touch_.reset(wl_seat_get_touch(seat));
      // Set up touch listener here if you have one
    }
  } else {
    if (globalState->touch_.get()) {
      globalState->touch_.reset();
    }
  }
}

// ========================= handling listener =========================
void GloryWindowSystem::WaylandGlobalState::StartKeyRepeat(
    WaylandWindow *window, uint32_t scancode, uint32_t key, uint32_t mods) {
  if (keyRepeatTimerfd_ < 0 || !window) {
    return;
  }

  keyRepeat_.focusedWindow = window;
  keyRepeat_.scancode = scancode;
  keyRepeat_.key = key;
  keyRepeat_.mods = mods;

  // Set up timer for key repeat (500ms initial delay, then 33ms intervals)
  struct itimerspec timer = {};
  timer.it_value.tv_sec = 0;
  timer.it_value.tv_nsec = 500000000; // 500ms initial delay
  timer.it_interval.tv_sec = 0;
  timer.it_interval.tv_nsec = 33000000; // 33ms repeat interval (~30 Hz)

  timerfd_settime(keyRepeatTimerfd_, 0, &timer, NULL);
}

void GloryWindowSystem::WaylandGlobalState::StopKeyRepeat() {
  if (keyRepeatTimerfd_ < 0) {
    return;
  }

  // Disable the timer
  struct itimerspec timer = {};
  timerfd_settime(keyRepeatTimerfd_, 0, &timer, NULL);

  keyRepeat_ = {};
}