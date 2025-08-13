#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandAPI.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandContext.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandGlobaleState.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandMonitor.hpp"
#include "GloryWindowSystem/WindowSystemManager.hpp"
#include <GloryWindowSystem/Event.hpp>
#include <GloryWindowSystem/Internal/Math.hpp>
#include <GloryWindowSystem/Logger.hpp>
#include <GloryWindowSystem/Types.hpp>
#include <GloryWindowSystem/Window.hpp>
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <format>
#include <iostream>
#include <memory>
#include <random>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/timerfd.h>
// Defining structs

const constexpr uint8_t GWS_BORDER_SIZE = 4;
const constexpr uint8_t GWS_CAPTION_HEIGHT = 24;

/*
struct KeyMapping {
  int linuxKey;     // e.g., KEY_A, KEY_ENTER
  KeyCode gloryKey; // e.g., GLORY_KEY_A, GLORY_KEY_ENTER
};
constexpr KeyMapping keyMappings[] = {
    {KEY_GRAVE, KeyCode::GLORY_KEY_GRAVE_ACCENT},
    {KEY_1, KeyCode::GLORY_KEY_1},
    {KEY_2, KeyCode::GLORY_KEY_2},
    {KEY_3, KeyCode::GLORY_KEY_3},
    {KEY_4, KeyCode::GLORY_KEY_4},
    {KEY_5, KeyCode::GLORY_KEY_5},
    {KEY_6, KeyCode::GLORY_KEY_6},
    {KEY_7, KeyCode::GLORY_KEY_7},
    {KEY_8, KeyCode::GLORY_KEY_8},
    {KEY_9, KeyCode::GLORY_KEY_9},
    {KEY_0, KeyCode::GLORY_KEY_0},
    {KEY_MINUS, KeyCode::GLORY_KEY_MINUS},
    {KEY_EQUAL, KeyCode::GLORY_KEY_EQUAL},
    {KEY_BACKSPACE, KeyCode::GLORY_KEY_BACKSPACE},
    {KEY_TAB, KeyCode::GLORY_KEY_TAB},
    {KEY_Q, KeyCode::GLORY_KEY_Q},
    {KEY_W, KeyCode::GLORY_KEY_W},
    {KEY_E, KeyCode::GLORY_KEY_E},
    {KEY_R, KeyCode::GLORY_KEY_R},
    {KEY_T, KeyCode::GLORY_KEY_T},
    {KEY_Y, KeyCode::GLORY_KEY_Y},
    {KEY_U, KeyCode::GLORY_KEY_U},
    {KEY_I, KeyCode::GLORY_KEY_I},
    {KEY_O, KeyCode::GLORY_KEY_O},
    {KEY_P, KeyCode::GLORY_KEY_P},
    {KEY_LEFTBRACE, KeyCode::GLORY_KEY_LEFT_BRACKET},
    {KEY_RIGHTBRACE, KeyCode::GLORY_KEY_RIGHT_BRACKET},
    {KEY_ENTER, KeyCode::GLORY_KEY_ENTER},
    {KEY_LEFTCTRL, KeyCode::GLORY_KEY_LEFT_CONTROL},
    {KEY_A, KeyCode::GLORY_KEY_A},
    {KEY_S, KeyCode::GLORY_KEY_S},
    {KEY_D, KeyCode::GLORY_KEY_D},
    {KEY_F, KeyCode::GLORY_KEY_F},
    {KEY_G, KeyCode::GLORY_KEY_G},
    {KEY_H, KeyCode::GLORY_KEY_H},
    {KEY_J, KeyCode::GLORY_KEY_J},
    {KEY_K, KeyCode::GLORY_KEY_K},
    {KEY_L, KeyCode::GLORY_KEY_L},
    {KEY_SEMICOLON, KeyCode::GLORY_KEY_SEMICOLON},
    {KEY_APOSTROPHE, KeyCode::GLORY_KEY_APOSTROPHE},
    {KEY_LEFTSHIFT, KeyCode::GLORY_KEY_LEFT_SHIFT},
    {KEY_BACKSLASH, KeyCode::GLORY_KEY_BACKSLASH},
    {KEY_Z, KeyCode::GLORY_KEY_Z},
    {KEY_X, KeyCode::GLORY_KEY_X},
    {KEY_C, KeyCode::GLORY_KEY_C},
    {KEY_V, KeyCode::GLORY_KEY_V},
    {KEY_B, KeyCode::GLORY_KEY_B},
    {KEY_N, KeyCode::GLORY_KEY_N},
    {KEY_M, KeyCode::GLORY_KEY_M},
    {KEY_COMMA, KeyCode::GLORY_KEY_COMMA},
    {KEY_DOT, KeyCode::GLORY_KEY_PERIOD},
    {KEY_SLASH, KeyCode::GLORY_KEY_SLASH},
    {KEY_RIGHTSHIFT, KeyCode::GLORY_KEY_RIGHT_SHIFT},
    {KEY_KPASTERISK, KeyCode::GLORY_KEY_KP_MULTIPLY},
    {KEY_LEFTALT, KeyCode::GLORY_KEY_LEFT_ALT},
    {KEY_SPACE, KeyCode::GLORY_KEY_SPACE},
    {KEY_CAPSLOCK, KeyCode::GLORY_KEY_CAPS_LOCK},
    {KEY_F1, KeyCode::GLORY_KEY_F1},
    {KEY_F2, KeyCode::GLORY_KEY_F2},
    {KEY_F3, KeyCode::GLORY_KEY_F3},
    {KEY_F4, KeyCode::GLORY_KEY_F4},
    {KEY_F5, KeyCode::GLORY_KEY_F5},
    {KEY_F6, KeyCode::GLORY_KEY_F6},
    {KEY_F7, KeyCode::GLORY_KEY_F7},
    {KEY_F8, KeyCode::GLORY_KEY_F8},
    {KEY_F9, KeyCode::GLORY_KEY_F9},
    {KEY_F10, KeyCode::GLORY_KEY_F10},
    {KEY_NUMLOCK, KeyCode::GLORY_KEY_NUM_LOCK},
    {KEY_SCROLLLOCK, KeyCode::GLORY_KEY_SCROLL_LOCK},
    {KEY_KP7, KeyCode::GLORY_KEY_KP_7},
    {KEY_KP8, KeyCode::GLORY_KEY_KP_8},
    {KEY_KP9, KeyCode::GLORY_KEY_KP_9},
    {KEY_KPMINUS, KeyCode::GLORY_KEY_KP_SUBTRACT},
    {KEY_KP4, KeyCode::GLORY_KEY_KP_4},
    {KEY_KP5, KeyCode::GLORY_KEY_KP_5},
    {KEY_KP6, KeyCode::GLORY_KEY_KP_6},
    {KEY_KPPLUS, KeyCode::GLORY_KEY_KP_ADD},
    {KEY_KP1, KeyCode::GLORY_KEY_KP_1},
    {KEY_KP2, KeyCode::GLORY_KEY_KP_2},
    {KEY_KP3, KeyCode::GLORY_KEY_KP_3},
    {KEY_KP0, KeyCode::GLORY_KEY_KP_0},
    {KEY_KPDOT, KeyCode::GLORY_KEY_KP_DECIMAL},
    {KEY_F11, KeyCode::GLORY_KEY_F11},
    {KEY_F12, KeyCode::GLORY_KEY_F12},
    {KEY_KPENTER, KeyCode::GLORY_KEY_KP_ENTER},
    {KEY_RIGHTCTRL, KeyCode::GLORY_KEY_RIGHT_CONTROL},
    {KEY_KPSLASH, KeyCode::GLORY_KEY_KP_DIVIDE},
    {KEY_RIGHTALT, KeyCode::GLORY_KEY_RIGHT_ALT},
    {KEY_HOME, KeyCode::GLORY_KEY_HOME},
    {KEY_UP, KeyCode::GLORY_KEY_UP},
    {KEY_PAGEUP, KeyCode::GLORY_KEY_PAGE_UP},
    {KEY_LEFT, KeyCode::GLORY_KEY_LEFT},
    {KEY_RIGHT, KeyCode::GLORY_KEY_RIGHT},
    {KEY_END, KeyCode::GLORY_KEY_END},
    {KEY_DOWN, KeyCode::GLORY_KEY_DOWN},
    {KEY_PAGEDOWN, KeyCode::GLORY_KEY_PAGE_DOWN},
    {KEY_INSERT, KeyCode::GLORY_KEY_INSERT},
    {KEY_DELETE, KeyCode::GLORY_KEY_DELETE},
    {KEY_PAUSE, KeyCode::GLORY_KEY_PAUSE}};
*/

// Static member definitions (add these to your .cpp file)
// std::shared_ptr<WaylandGlobalState>

std::shared_ptr<GloryWindowSystem::EventBus>
    GloryWindowSystem::WaylandWindow::m_event_bus = nullptr;

// Static listener definitions

const wl_buffer_listener GloryWindowSystem::WaylandWindow::bufferListener_ = {
    .release = ReleaseBuffer};

const xdg_surface_listener
    GloryWindowSystem::WaylandWindow::xdgSurfaceListener_ = {
        .configure = XdgSurfaceConfigure};
void EmptyConfigureBounds(void *data, struct xdg_toplevel *, int32_t, int32_t) {
}
void EmptyWmCapabilities(void *data, struct xdg_toplevel *, struct wl_array *) {
}
const xdg_toplevel_listener
    GloryWindowSystem::WaylandWindow::xdgToplevelListener_ = {
        .configure = XdgToplevelConfigure,
        .close = XdgToplevelClose,
        .configure_bounds = EmptyConfigureBounds,
        .wm_capabilities = EmptyWmCapabilities};

const wl_surface_listener
    GloryWindowSystem::WaylandWindow::nativeSurfaceListener_ = {
        .enter = SurfaceEnter, .leave = SurfaceLeave};

const wp_fractional_scale_v1_listener
    GloryWindowSystem::WaylandWindow::fractionalScaleListener_ = {
        .preferred_scale = FractionalScalePreferredScale};
const xdg_activation_token_v1_listener
    GloryWindowSystem::WaylandWindow::xdgActivationTokenListener_ = {

};

// Manager-compatible constructor
GloryWindowSystem::WaylandWindow::WaylandWindow(
    const std::string &title, const WindowConfig &config,
    const FramebufferConfig &fbConfig, const ContextConfig &contextConfig)
    : IWindow(Platform::Wayland),
      m_windowState(std::make_unique<WaylandWindowState>()) {

  // Store all configuration in window state
  m_windowState->title = title;
  m_windowState->width = config.width;
  m_windowState->height = config.height;
  m_windowState->fbWidth = config.width;
  m_windowState->fbHeight = config.height;
  m_windowState->state.focused = config.focused;
  m_windowState->state.floating = config.floating;
  m_windowState->state.visible = config.visible;

  m_windowState->config.resizable = config.resizable;
  m_windowState->config.decorated = config.decorated;
  m_windowState->config.autoIconify = config.autoIconify;

  // Store framebuffer config
  m_windowState->framebuffer = fbConfig;

  // Store context config
  m_windowState->context = contextConfig;

  m_windowState->waylandAppId = config.waylandAppId;

  // Auto-create the window
  if (Create()) {
    m_windowState->state.valid = true;
    if (config.visible) {
      Show();
    }
  }
}
GloryWindowSystem::Monitor *
GloryWindowSystem::WaylandWindow::GetMonitor() const {
  return m_windowState->monitor;
}

void GloryWindowSystem::WaylandWindow::SetMonitor(Monitor *monitor,
                                                  int32_t xpos, int32_t ypos,
                                                  uint32_t width,
                                                  uint32_t height,
                                                  float refreshRate) {
  if (m_windowState->monitor == monitor) {
    if (!monitor)
      SetSize(width, height);

    return;
  }

  if (m_windowState->monitor)
    // TODO: implement release monitor
    ReleaseMonitor();

  m_windowState->monitor = monitor;

  if (m_windowState->monitor)
    // TODO: implement release monitor
    AcquireMonitor();
  else
    SetSize(width, height);
}

void GloryWindowSystem::WaylandWindow::AcquireMonitor() {

  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();

  // TODO: if we have libdecor
  // {
  //     libdecor_frame_set_fullscreen(libdecor.frame,
  //                                   monitor->wl.output);
  // }else
  if (m_windowState->xdg_toplevel.get()) {
    xdg_toplevel_set_fullscreen(m_windowState->xdg_toplevel.get(),
                                m_windowState->monitor->wl->output.get());
  }

  globalState->SetIdleInhibitor(m_windowState->surface.get(),
                                m_windowState->idleInhibitor.get(), true);

  if (m_windowState->fallback.enabled)
    DestroyFallbackDecoration();
}

// Remove the window and restore the original video mode
//
void GloryWindowSystem::WaylandWindow::ReleaseMonitor() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  // TODO: if we have libdecor
  //   libdecor_frame_unset_fullscreen(window->wl.libdecor.frame);
  // else
  if (m_windowState->xdg_toplevel.get())
    xdg_toplevel_unset_fullscreen(m_windowState->xdg_toplevel.get());

  globalState->SetIdleInhibitor(m_windowState->surface.get(),
                                m_windowState->idleInhibitor.get(), true);

  // if (!window->wl.libdecor.frame &&
  //   window->wl.xdg.decorationMode !=
  //   ZXDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE)
  if (m_windowState->config.decorated)
    CreateFallbackDecoration();
}
const std::string &GloryWindowSystem::WaylandWindow::GetTitle() {
  return m_windowState->title;
}
void GloryWindowSystem::WaylandWindow::SetTitle(const std::string &title) {

  m_windowState->title = title;
  // TODO: change it to libdecore if enabled later
  xdg_toplevel_set_title(m_windowState->xdg_toplevel.get(), title.c_str());
}

// TODO: Add set size
void GloryWindowSystem::WaylandWindow::SetSize(const uint32_t width,
                                               const uint32_t height) {
  // TODO: fix curent monitor
  if (m_windowState->monitor) {

  } else {
    if (!Resize(width, height))
      return;
    // TODO: handle libdecore when exist
    if (m_windowState->state.visible)
      // TODO: add even notification for setSize
      return;
  }
}

void GloryWindowSystem::WaylandWindow::GetSize(uint32_t *width,
                                               uint32_t *height) {

  std::cout << m_windowState->height << "------------------------------"
            << m_windowState->width;
  if (width)
    *width = m_windowState->width;
  if (height)
    *height = m_windowState->height;
}

// helper function

// buffer helper
wl_buffer *
GloryWindowSystem::WaylandWindow::CreateShmBuffer(const GWSImage *image) {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return nullptr;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();
  const std::size_t length = image->DataSize();
  int fd = CreateShmFile();
  if (fd < 0) {
    GWS_ERROR(
        GWSErrorCode::PlatformError, "Wayland: Failed to create buffer.",
        std::format("Wayland: Failed to create buffer file of size %d: %s",
                    length, strerror(errno)));
    return nullptr;
  }

  void *data = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (data == MAP_FAILED) {
    GWS_ERROR(GWSErrorCode::PlatformError, "Wayland: Failed to map file",
              std::format("Wayland: Failed to map file: %s", strerror(errno)));

    close(fd);
    return nullptr;
  }

  WlShmPoolPtr pool(wl_shm_create_pool(globalState->GetShm(), fd, length));
  close(fd);

  image->CopyToBgra(data);

  struct wl_buffer *buffer =
      wl_shm_pool_create_buffer(pool.get(), 0, image->width, image->height,
                                image->width * 4, WL_SHM_FORMAT_ARGB8888);
  munmap(data, length);
  pool.reset();

  return buffer;
}
// farmae buffer helper
void GloryWindowSystem::WaylandWindow::ResizeFrameBuffer() {

  if (m_windowState->fractionalScale) {
    m_windowState->fbHeight =
        m_windowState->height * m_windowState->scalingNumerator / 120;
    m_windowState->fbWidth =
        m_windowState->width * m_windowState->scalingNumerator / 120;
  } else {
    m_windowState->fbHeight =
        m_windowState->height * m_windowState->bufferScale;
    m_windowState->fbWidth = m_windowState->width * m_windowState->bufferScale;
  }
  // TODO: if egl handle egl resize

  if (m_windowState->state.transparent)
    SetContentAreaOpaque();
}

bool GloryWindowSystem::WaylandWindow::Resize(uint32_t width, uint32_t height) {
  height = GWSmax<uint32_t>(height, uint32_t(1));
  width = GWSmax<uint32_t>(width, uint32_t(1));
  if (width == m_windowState->width && height == m_windowState->height)
    return false;
  m_windowState->width = width;
  m_windowState->height = height;
  ResizeFrameBuffer();

  if (m_windowState->scalingViewport) {
    wp_viewport_set_destination(m_windowState->scalingViewport.get(),
                                m_windowState->width, m_windowState->height);
  }

  if (m_windowState->fallback.enabled) {
    wp_viewport_set_destination(m_windowState->fallback.top.viewport.get(),
                                m_windowState->width, GWS_CAPTION_HEIGHT);
    wl_surface_commit(m_windowState->fallback.top.surface.get());

    wp_viewport_set_destination(m_windowState->fallback.left.viewport.get(),
                                GWS_BORDER_SIZE,
                                m_windowState->height + GWS_CAPTION_HEIGHT);
    wl_surface_commit(m_windowState->fallback.left.surface.get());

    wl_subsurface_set_position(m_windowState->fallback.right.subSurface.get(),
                               m_windowState->width, -GWS_CAPTION_HEIGHT);
    wp_viewport_set_destination(m_windowState->fallback.right.viewport.get(),
                                GWS_BORDER_SIZE,
                                m_windowState->height + GWS_CAPTION_HEIGHT);
    wl_surface_commit(m_windowState->fallback.right.surface.get());

    wl_subsurface_set_position(m_windowState->fallback.bottom.subSurface.get(),
                               -GWS_BORDER_SIZE, m_windowState->height);
    wp_viewport_set_destination(m_windowState->fallback.bottom.viewport.get(),
                                m_windowState->width + GWS_BORDER_SIZE * 2,
                                GWS_BORDER_SIZE);
    wl_surface_commit(m_windowState->fallback.bottom.surface.get());
  }
  return true;
}
void GloryWindowSystem::WaylandWindow::SetContentAreaOpaque() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  WlRegionPtr region(wl_compositor_create_region(globalState->GetCompositor()));

  if (!region.get())
    return;

  wl_region_add(region.get(), 0, 0, m_windowState->width,
                m_windowState->height);
  wl_surface_set_opaque_region(m_windowState->surface.get(), region.get());
  region.reset();
}
// fallback decoration helers
void GloryWindowSystem::WaylandWindow::CreateFallbackEdge(
    WlFallbackEdge *edge, wl_surface *parent, wl_buffer *buffer, int32_t x,
    int32_t y, uint32_t width, uint32_t height) {

  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();

  edge->surface.reset(WaylandAPI::GetInstance()->compositor->CreateSurface(
      globalState->GetCompositor()));
  WaylandAPI::GetInstance()->surface->SetUserData(edge->surface.get(), this);
  auto tag = (m_windowState->waylandAppId.c_str());
  WaylandAPI::GetInstance()->proxy->SetTag((wl_proxy *)edge->surface.get(),
                                           &tag);
  edge->subSurface.reset(wl_subcompositor_get_subsurface(
      globalState->GetSubcompositor(), edge->surface.get(), parent));
  wl_subsurface_set_position(edge->subSurface.get(), x, y);
  edge->viewport.reset(wp_viewporter_get_viewport(globalState->GetViewporter(),
                                                  edge->surface.get()));
  wp_viewport_set_destination(edge->viewport.get(), width, height);
  WaylandAPI::GetInstance()->surface->Attach(edge->surface.get(), buffer, 0, 0);

  WlRegionPtr region(wl_compositor_create_region(globalState->GetCompositor()));
  wl_region_add(region.get(), 0, 0, width, height);

  wl_surface_set_opaque_region(edge->surface.get(), region.get());
  wl_surface_commit(edge->surface.get());
  region.reset();
}
void GloryWindowSystem::WaylandWindow::CreateFallbackDecoration() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();

  GWSImage image = GWSImage::CreateSolid(1, 1, {224, 224, 224, 255});
  if (!globalState->GetViewporter()) {
    return;
  }

  if (!m_windowState->fallback.buffer)
    m_windowState->fallback.buffer.reset(CreateShmBuffer(&image));
  if (!m_windowState->fallback.buffer)
    return;

  // Top border
  CreateFallbackEdge(&m_windowState->fallback.top, m_windowState->surface.get(),
                     m_windowState->fallback.buffer.get(), 0,
                     -GWS_CAPTION_HEIGHT, m_windowState->width,
                     GWS_CAPTION_HEIGHT);

  // Bottom border
  CreateFallbackEdge(
      &m_windowState->fallback.bottom, m_windowState->surface.get(),
      m_windowState->fallback.buffer.get(), 0, m_windowState->height,
      m_windowState->width, GWS_CAPTION_HEIGHT);

  // Left border
  CreateFallbackEdge(&m_windowState->fallback.left,
                     m_windowState->surface.get(),
                     m_windowState->fallback.buffer.get(), -GWS_CAPTION_HEIGHT,
                     0, GWS_CAPTION_HEIGHT, m_windowState->height);

  // Right border
  CreateFallbackEdge(&m_windowState->fallback.right,
                     m_windowState->surface.get(),
                     m_windowState->fallback.buffer.get(), m_windowState->width,
                     0, GWS_CAPTION_HEIGHT, m_windowState->height);
  // TODO: add fallback edge create

  m_windowState->fallback.enabled = true;
}
void GloryWindowSystem::WaylandWindow::DestroyFallbackDecoration() {
  if (!m_windowState->fallback.enabled) {
    return;
  }
  m_windowState->fallback.top.reset();
  m_windowState->fallback.bottom.reset();
  m_windowState->fallback.left.reset();
  m_windowState->fallback.right.reset();
  m_windowState->fallback.buffer.reset();

  m_windowState->fallback.enabled = false;
}

void GloryWindowSystem::WaylandWindow::SetPosition(const int32_t x,
                                                   const int32_t y) {
  GWS_ERROR(GWSErrorCode::NoSupportedFeature, "Feature Not supported",
            "Wayland Do not support setting widnow position");
}
void GloryWindowSystem::WaylandWindow::GetPosition(int32_t &x, int32_t &y) {
  GWS_ERROR(GWSErrorCode::NoSupportedFeature, "Feature Not supported",
            "Wayland Do not support getting widnow position");
}

void GloryWindowSystem::WaylandWindow::Close() {
  m_windowState->shmBuffer = ShmBuffer{};
  m_windowState->xdg_toplevel.reset();
  m_windowState->xdg_surface.reset();
  m_windowState->surface.release();
  m_shouldClose = true;
}

bool GloryWindowSystem::WaylandWindow::CreateNativeSurface() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return false;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();
  m_windowState->surface.reset(
      wl_compositor_create_surface(globalState->GetCompositor()));
  if (!m_windowState->surface) {
    GWS_ERROR(GWSErrorCode::WindowCreationFailed,
              "Failed to create Wayland surface", "");
    return false;
  }

  std::string tag = globalState->GetTag();
  const char *tag_c = tag.c_str();
  waylandAPI->proxy->SetTag((wl_proxy *)m_windowState->surface.get(), &tag_c);
  wl_surface_add_listener(m_windowState->surface.get(), &nativeSurfaceListener_,
                          this);
  if (!m_windowState->state.transparent) {
    SetContentAreaOpaque();
  }

  if (globalState->GetFractionalScaleManager()) {
    if (m_windowState->state.scaleFramebuffer) {
      m_windowState->scalingViewport.reset(wp_viewporter_get_viewport(
          globalState->GetViewporter(), m_windowState->surface.get()));
      wp_viewport_set_destination(m_windowState->scalingViewport.get(),
                                  m_windowState->width, m_windowState->height);
      m_windowState->fractionalScale.reset(
          wp_fractional_scale_manager_v1_get_fractional_scale(
              globalState->GetFractionalScaleManager(),
              m_windowState->surface.get()));
      wp_fractional_scale_v1_add_listener(m_windowState->fractionalScale.get(),
                                          &fractionalScaleListener_, this);
    }
  }
  return true;
}

// Window creation

bool GloryWindowSystem::WaylandWindow::Create() {

  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return false;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();
  if (!globalState->IsInitialized()) {
    return false;
  }

  // Create Wayland surface
  if (!CreateNativeSurface()) {
    return false;
  }

  // Create XDG shell objects
  if (!XdgCreateShellObjects()) {
    return false;
  }

  // Wait for configure event
  while (!m_windowState->state.configured) {
    if (waylandAPI->display->dispatch(globalState->GetDisplay()) == -1) {
      return false;
    }
  }

  // Create initial buffer AFTER configuration
  if (!CreateBuffer(m_windowState->width, m_windowState->height)) {
    return false;
  }

  // Present the initial buffer
  PresentBuffer();

  return true;
}

// Buffer management
bool GloryWindowSystem::WaylandWindow::CreateBuffer(int width, int height) {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return false;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();

  return m_windowState->shmBuffer.Create(width, height, globalState->GetShm());
}
void GloryWindowSystem::WaylandWindow::GetFrameSize(int32_t *left, int32_t *top,
                                                    int32_t *right,
                                                    int32_t *bottom) {
  if (m_windowState->fallback.enabled) {
    if (top)
      top = (int32_t *)GWS_CAPTION_HEIGHT;
    if (left)
      left = (int32_t *)GWS_BORDER_SIZE;
    if (right)
      right = (int32_t *)GWS_BORDER_SIZE;
    if (bottom)
      bottom = (int32_t *)GWS_BORDER_SIZE;
  }
}

void *GloryWindowSystem::WaylandWindow::GetFramebuffer() {
  return m_windowState->shmBuffer.Data();
}

size_t GloryWindowSystem::WaylandWindow::GetFramebufferByteSize() const {
  return m_windowState->shmBuffer.Size();
}

void GloryWindowSystem::WaylandWindow::GetFramebufferDimensions(
    int *width, int *height) const {
  if (width)
    *width = m_windowState->fbWidth;
  if (height)
    *height = m_windowState->fbHeight;
}

// TODO: Not sure if this correct
bool GloryWindowSystem::WaylandWindow::IsFramebufferReady() const {
  return m_windowState->shmBuffer.Buffer() != nullptr &&
         m_windowState->shmBuffer.Data() != nullptr;
}

void GloryWindowSystem::WaylandWindow::PresentBuffer() {
  if (!m_windowState->shmBuffer.Buffer() || !m_windowState->surface.get()) {
    return;
  }

  // Attach buffer and commit to present the user's drawing
  wl_surface_attach(m_windowState->surface.get(),
                    m_windowState->shmBuffer.Buffer(), 0, 0);
  wl_surface_damage(m_windowState->surface.get(), 0, 0, m_windowState->width,
                    m_windowState->height);
  wl_surface_commit(m_windowState->surface.get());
}

void GloryWindowSystem::WaylandWindow::SwapBuffers() {
  if (!IsFramebufferReady()) {
    return;
  }
  PresentBuffer();
}

// Recommended: Simple but secure version
std::string GenerateShmName() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dis(0, 25);

  std::string name = "/wl_shm-";
  for (int i = 0; i < 6; ++i) {
    name += static_cast<char>('A' + dis(gen));
  }
  return name;
}

int GloryWindowSystem::CreateShmFile() {
  for (int retries = 100; retries > 0; --retries) {
    std::string name = GenerateShmName();

    int fd = shm_open(name.c_str(), O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd >= 0) {
      shm_unlink(name.c_str());
      return fd;
    }

    if (errno != EEXIST) {
      break;
    }
  }
  return -1;
}
void GloryWindowSystem::WaylandWindow::PollEvents() {
  auto context = WaylandContext::GetInstance();
  if (context) {
    context->PollEvents(0); // Non-blocking poll
  }
}
// XDG Surface listeners
void GloryWindowSystem::WaylandWindow::XdgSurfaceConfigure(
    void *data, xdg_surface *xdg_surface, uint32_t serial) {
  auto *window = static_cast<WaylandWindow *>(data);
  xdg_surface_ack_configure(xdg_surface, serial);
  if (window->m_windowState->state.activated !=
      window->m_windowState->pending.activated) {

    window->m_windowState->state.activated =
        window->m_windowState->pending.activated;
    if (window->m_windowState->state.activated &&
        window->m_windowState->monitor &&
        window->m_windowState->config.autoIconify) {
      xdg_toplevel_set_minimized(window->m_windowState->xdg_toplevel.get());
    }
  }
  if (window->m_windowState->state.maximized !=
      window->m_windowState->pending.maximized) {
    window->m_windowState->state.maximized =
        window->m_windowState->pending.maximized;
    // TODO: notify in case maximized
  }
  uint32_t width = window->m_windowState->pending.width,
           height = window->m_windowState->pending.height;
  window->m_windowState->state.fullscreen =
      window->m_windowState->pending.fullscreen;
  if (!window->m_windowState->state.fullscreen &&
      !window->m_windowState->state.maximized) {
    float targetRatio = static_cast<float>(window->m_windowState->numer) /
                        window->m_windowState->denom;
    float aspectRatio = static_cast<float>(width) / height;
    if (targetRatio > aspectRatio) {
      height = width / targetRatio;
    } else if (targetRatio < aspectRatio) {
      width = height * targetRatio;
    }
  }

  if (window->Resize(width, height)) {
    // TODO: notify on resize
    // TODO: notify on window change
  }
  if (!window->m_windowState->state.visible) {
    // TODO: need to be revisible if xdg mode change ???
    // Not sure ???
  }

  window->m_windowState->state.configured = true;
}

void GloryWindowSystem::WaylandWindow::ResetPending() {
  m_windowState->pending.activated = false;
  m_windowState->pending.maximized = false;
  m_windowState->pending.fullscreen = false;
}

void GloryWindowSystem::WaylandWindow::XdgToplevelConfigure(
    void *data, xdg_toplevel *xdgToplevel, int32_t width, int32_t height,
    wl_array *states) {
  auto *window = static_cast<WaylandWindow *>(data);

  uint32_t *content = static_cast<uint32_t *>(states->data);
  size_t count = states->size / sizeof(uint32_t);
  window->ResetPending();
  for (size_t i = 0; i < count; ++i) {
    switch (content[i]) {
    case XDG_TOPLEVEL_STATE_MAXIMIZED:
      window->m_windowState->pending.maximized = true;
      break;
    case XDG_TOPLEVEL_STATE_FULLSCREEN:
      window->m_windowState->pending.fullscreen = true;
      break;
    case XDG_TOPLEVEL_STATE_RESIZING:
      break;
    case XDG_TOPLEVEL_STATE_ACTIVATED:
      window->m_windowState->pending.activated = true;
      break;
    }
  }

  if (!(height && width)) {
    window->m_windowState->pending.width = window->m_windowState->width;
    window->m_windowState->pending.height = window->m_windowState->height;
    return;
  }

  if (window->m_windowState->fallback.enabled) {
    window->m_windowState->pending.width = GWSmax<uint32_t>(
        uint32_t(0), static_cast<uint32_t>(width) - GWS_BORDER_SIZE * 2);
    window->m_windowState->pending.height =
        GWSmax<uint32_t>(uint32_t(0), static_cast<uint32_t>(height) -
                                          GWS_BORDER_SIZE - GWS_CAPTION_HEIGHT);
    return;
  }
  window->m_windowState->pending.width = width;
  window->m_windowState->pending.height = height;
}

void GloryWindowSystem::WaylandWindow::XdgToplevelClose(
    void *data, xdg_toplevel *xdg_toplevel) {
  auto *window = static_cast<WaylandWindow *>(data);
  window->m_shouldClose = true;
}

void GloryWindowSystem::WaylandWindow::XdgUpdateResolutionLimit() {
  uint32_t minHeight, maxHeight, minWidth, maxWidth;
  if (m_windowState->config.resizable) {
    minHeight = m_windowState->minHeight;
    minWidth = m_windowState->minWidth;
    maxHeight = m_windowState->maxHeight;
    maxWidth = m_windowState->maxWidth;
    if (m_windowState->fallback.enabled) {
      minHeight += GWS_BORDER_SIZE * 2;
      minWidth += GWS_BORDER_SIZE + GWS_CAPTION_HEIGHT;
      maxHeight += GWS_BORDER_SIZE * 2;
      maxWidth += GWS_BORDER_SIZE + GWS_CAPTION_HEIGHT;
    }
  } else {
    minHeight = maxHeight = m_windowState->height;
    minWidth = maxWidth = m_windowState->width;
  }
  xdg_toplevel_set_min_size(m_windowState->xdg_toplevel.get(), minWidth,
                            minHeight);
  xdg_toplevel_set_max_size(m_windowState->xdg_toplevel.get(), maxWidth,
                            maxHeight);
}

bool GloryWindowSystem::WaylandWindow::XdgCreateShellObjects() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return false;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();

  m_windowState->xdg_surface.reset(xdg_wm_base_get_xdg_surface(
      globalState->GetXdgWmBase(), m_windowState->surface.get()));
  if (!m_windowState->xdg_surface) {
    GWS_ERROR(GWSErrorCode::WaylandProtocolError,
              "Wayland: failed to create xdg-surface",
              "Wayland: failed to create xdg-surface");
    return false;
  }
  xdg_surface_add_listener(m_windowState->xdg_surface.get(),
                           &xdgSurfaceListener_, this);
  m_windowState->xdg_toplevel.reset(
      xdg_surface_get_toplevel(m_windowState->xdg_surface.get()));
  if (!m_windowState->xdg_toplevel) {
    GWS_ERROR(GWSErrorCode::WaylandProtocolError,
              "Wayland: failed to create xdg-toplevel",
              "Wayland: failed to create xdg-toplevel");
    return false;
  }
  xdg_toplevel_add_listener(m_windowState->xdg_toplevel.get(),
                            &xdgToplevelListener_, this);
  if (m_windowState->waylandAppId != "")
    xdg_toplevel_set_app_id(m_windowState->xdg_toplevel.get(),
                            m_windowState->waylandAppId.c_str());
  xdg_toplevel_set_title(m_windowState->xdg_toplevel.get(),
                         m_windowState->title.c_str());

  if (m_windowState->monitor) {
    xdg_toplevel_set_fullscreen(m_windowState->xdg_toplevel.get(),
                                m_windowState->monitor->wl->output.get());
    globalState->SetIdleInhibitor(m_windowState->surface.get(),
                                  m_windowState->idleInhibitor.get(), true);
  } else {
    if (m_windowState->state.maximized)
      xdg_toplevel_set_maximized(m_windowState->xdg_toplevel.get());

    globalState->SetIdleInhibitor(m_windowState->surface.get(),
                                  m_windowState->idleInhibitor.get(), false);
  }

  XdgUpdateResolutionLimit();
  wl_surface_commit(m_windowState->surface.get());
  waylandAPI->display->roundtrip(globalState->GetDisplay());
  return true;
}

bool GloryWindowSystem::WaylandWindow::CreateShellObjects() {
  // if globale object for libdecor context is enabled do create Libdecorframe

  return XdgCreateShellObjects();
}
void GloryWindowSystem::WaylandWindow::DestroyShellObjects() {
  DestroyFallbackDecoration();
  // check if we are rending the decoration from server request to destory it
  m_windowState->xdg_toplevel.reset();
  m_windowState->xdg_surface.reset();
  // destroy the libedecor
}
void GloryWindowSystem::WaylandWindow::ReleaseBuffer(void *data,
                                                     wl_buffer *buffer) {
  (void)data;
  wl_buffer_destroy(buffer);
}

void GloryWindowSystem::WaylandWindow::UpdateBufferScaleFromMonitors() {

  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();
  if (wl_compositor_get_version(globalState->GetCompositor()) <
      WL_SURFACE_SET_BUFFER_SCALE_SINCE_VERSION) {
    return;
  }

  if (!m_windowState->state.scaleFramebuffer)
    return;

  // When using fractional scaling, the buffer scale should remain at 1
  if (m_windowState->fractionalScale)
    return;

  // Get the scale factor from the highest scale monitor.
  int32_t maxScale = m_windowState->getMaxScale();
  // Only change the framebuffer size if the scale changed.
  if (m_windowState->bufferScale != maxScale) {
    m_windowState->bufferScale = maxScale;
    wl_surface_set_buffer_scale(m_windowState->surface.get(), maxScale);

    // TODO: notifiy window scale
    ResizeFrameBuffer();

    // if (m_windowState->state.visible)
    //     TODO: notifiy window damge
  }
}

void GloryWindowSystem::WaylandWindow::SurfaceEnter(void *data,
                                                    wl_surface *surface,
                                                    wl_output *output) {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();
  if (!std::strcmp(*waylandAPI->proxy->GetTag((wl_proxy *)output),
                   globalState->GetTag().c_str()))
    return;
  auto window = static_cast<WaylandWindow *>(data);
  auto monitor =
      static_cast<WaylandMonitorScale *>(wl_output_get_user_data(output));
  if (!window || !monitor)
    return;
  window->m_windowState->monitorsScale.insert(monitor);

  window->UpdateBufferScaleFromMonitors();
}
void GloryWindowSystem::WaylandWindow::SurfaceLeave(void *data,
                                                    wl_surface *surface,
                                                    wl_output *output) {

  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  auto waylandAPI = context->GetAPI();

  if (!std::strcmp(waylandAPI->proxy->GetTag((wl_proxy *)output)[0],
                   globalState->GetTag().c_str()))
    return;
  auto window = static_cast<WaylandWindow *>(data);
  auto it = std::find_if(window->m_windowState->monitorsScale.begin(),
                         window->m_windowState->monitorsScale.end(),
                         [output](WaylandMonitorScale *scale) {
                           return scale && scale->output.get() == output;
                         });

  if (it != window->m_windowState->monitorsScale.end()) {
    // Remove this monitor from the set and delete the object
    window->m_windowState->monitorsScale.erase(it);
    delete *it; // Clean up the allocated WaylandMonitorScale
  }
  window->UpdateBufferScaleFromMonitors();
}

void GloryWindowSystem::WaylandWindow::FractionalScalePreferredScale(
    void *data, wp_fractional_scale_v1 *fractional_scale, uint32_t scale) {

  auto window = static_cast<WaylandWindow *>(data);

  window->m_windowState->scalingNumerator = scale;
  // TODO: notify scale
  window->ResizeFrameBuffer();

  // if (window->wl.visible)
  // TODO: notify window damage
}
void GloryWindowSystem::WaylandWindow::XdgActivationHandleDone(
    void *data, struct xdg_activation_token_v1 *activationToken,
    const char *token) {
  auto window = static_cast<WaylandWindow *>(data);

  if (activationToken != window->m_windowState->xdg_activiation_token.get())
    return;
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  xdg_activation_v1_activate(globalState->GetXdgActivation(), token,
                             window->m_windowState->surface.get());
  xdg_activation_token_v1_destroy(
      window->m_windowState->xdg_activiation_token.get());
  window->m_windowState->xdg_activiation_token.reset();
}

// TODO: Terminate function to be checked
void GloryWindowSystem::WaylandWindow::Terminate() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  if (!globalState->IsInitialized()) {
    return;
  }

  m_windowState->fallback.buffer.reset();

  m_event_bus.reset();
}
// Window State

void GloryWindowSystem::WaylandWindow::Show() {
  if (m_windowState->surface && !m_windowState->state.visible) {
    m_windowState->state.visible = true;
    // Don't auto-draw - let user control drawing
    CreateShellObjects();
  }
}
// TODO: Hide missing implenetation
void GloryWindowSystem::WaylandWindow::Hide() {
  if (m_windowState->state.visible) {
    m_windowState->state.visible = false;
    DestroyShellObjects();
    wl_surface_attach(m_windowState->surface.get(), NULL, 0, 0);
    wl_surface_commit(m_windowState->surface.get());
  }
}

void GloryWindowSystem::WaylandWindow::Maximize() {
  // if (m_windowState->libdecor.frame)
  //   libdecor_frame_set_maximized(m_windowState->libdecor.frame);
  // else
  if (m_windowState->xdg_toplevel.get())
    xdg_toplevel_set_maximized(m_windowState->xdg_toplevel.get());
  else
    m_windowState->state.maximized = true;
}
void GloryWindowSystem::WaylandWindow::Iconify() {
  // if (m_windowState->libdecor_frame.get())
  //   libdecor_frame_set_minimized(m_windowState->libdecor_frame.get());
  // else
  if (m_windowState->xdg_toplevel.get())
    xdg_toplevel_set_minimized(m_windowState->xdg_toplevel.get());
}
void GloryWindowSystem::WaylandWindow::Restore() {
  if (m_windowState->monitor) {
    // There is no way to unset minimized, or even to know if we are
    // minimized, so there is nothing to do in this case.
  } else {
    // We assume we are not minimized and act only on maximization

    if (m_windowState->state.maximized) {
      // if (m_windowState->libdecor_frame.get())
      //     libdecor_frame_unset_maximized(m_windowState->libdecor_frame);
      // else
      if (m_windowState->xdg_toplevel.get())
        xdg_toplevel_unset_maximized(m_windowState->xdg_toplevel.get());
      else
        m_windowState->state.maximized = false;
    }
  }
}
bool GloryWindowSystem::WaylandWindow::IsVisible() {
  return m_windowState->state.visible;
}
bool GloryWindowSystem::WaylandWindow::IsIconified() { return false; }
bool GloryWindowSystem::WaylandWindow::IsMaximized() {
  return m_windowState->state.maximized;
}
bool GloryWindowSystem::WaylandWindow::ShouldClose() { return m_shouldClose; }
void GloryWindowSystem::WaylandWindow::SetShouldClose(const bool shouldClose) {
  m_shouldClose = shouldClose;
};

// Window Focus
void GloryWindowSystem::WaylandWindow::Focus() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();

  if (!globalState->GetXdgActivation())
    return;

  if (m_windowState->xdg_activiation_token.get())
    m_windowState->xdg_activiation_token.reset();
  m_windowState->xdg_activiation_token.reset(
      xdg_activation_v1_get_activation_token(globalState->GetXdgActivation()));
  xdg_activation_token_v1_add_listener(
      m_windowState->xdg_activiation_token.get(), &xdgActivationTokenListener_,
      this);

  xdg_activation_token_v1_set_serial(m_windowState->xdg_activiation_token.get(),
                                     globalState->GetSerial(),
                                     globalState->GetSeat());

  WaylandWindow *requester = globalState->GetFoucsedWindow();
  if (requester) {
    xdg_activation_token_v1_set_surface(
        m_windowState->xdg_activiation_token.get(),
        requester->m_windowState->surface.get());

    if (!requester->m_windowState->waylandAppId.empty()) {
      xdg_activation_token_v1_set_app_id(
          m_windowState->xdg_activiation_token.get(),
          requester->m_windowState->waylandAppId.c_str());
    }
  }

  xdg_activation_token_v1_commit(m_windowState->xdg_activiation_token.get());
}
bool GloryWindowSystem::WaylandWindow::IsFocused() {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return false;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();

  return globalState->GetFoucsedWindow() == this;
}

// TODO: do i really need this
std::shared_ptr<GloryWindowSystem::EventBus>
GloryWindowSystem::WaylandWindow::GetEventBuss() {
  return m_event_bus;
}
