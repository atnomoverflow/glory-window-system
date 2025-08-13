#pragma once
#include "GloryWindowSystem/helper.hpp"

#include "GloryWindowSystem/Platform/Wayland/WaylandAPI.hpp"

namespace GloryWindowSystem {

// RAII wrapper for Wayland objects
template <typename T, void (*Deleter)(T *)> class WaylandObject {
private:
  T *obj_;

public:
  WaylandObject() : obj_(nullptr) {}
  explicit WaylandObject(T *obj) : obj_(obj) {}

  ~WaylandObject() {
    if (obj_) {
      Deleter(obj_);
    }
  }

  // Move semantics
  WaylandObject(WaylandObject &&other) noexcept : obj_(other.obj_) {
    other.obj_ = nullptr;
  }

  WaylandObject &operator=(WaylandObject &&other) noexcept {
    if (this != &other) {
      if (obj_) {
        Deleter(obj_);
      }
      obj_ = other.obj_;
      other.obj_ = nullptr;
    }
    return *this;
  }

  // Delete copy operations
  WaylandObject(const WaylandObject &) = delete;
  WaylandObject &operator=(const WaylandObject &) = delete;

  T *get() const { return obj_; }
  T *release() {
    T *temp = obj_;
    obj_ = nullptr;
    return temp;
  }

  void reset(T *obj = nullptr) {
    if (obj_) {
      Deleter(obj_);
    }
    obj_ = obj;
  }

  operator bool() const { return obj_ != nullptr; }
  T *operator->() const { return obj_; }
};


// Core Wayland Objects
using WlDisplayPtr = WaylandObject<wl_display, [](wl_display *display) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->display && api->display->disconnect) {
    api->display->disconnect(display);
  }
}>;

using WlRegistryPtr = WaylandObject<wl_registry, [](wl_registry *registry) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(registry));
  }
}>;

using WlCompositorPtr =
    WaylandObject<wl_compositor, [](wl_compositor *compositor) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(compositor));
      }
    }>;

using WlSubCompositorPtr =
    WaylandObject<wl_subcompositor, [](wl_subcompositor *subcompositor) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(subcompositor));
      }
    }>;

using WlShmPtr = WaylandObject<wl_shm, [](wl_shm *shm) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(shm));
  }
}>;

using WlSeatPtr = WaylandObject<wl_seat, [](wl_seat *seat) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(seat));
  }
}>;

using WlOutputPtr = WaylandObject<wl_output, [](wl_output *output) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(output));
  }
}>;

using WlDataDeviceManagerPtr =
    WaylandObject<wl_data_device_manager, [](wl_data_device_manager *manager) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(manager));
      }
    }>;

// Surface Objects
using WlSurfacePtr = WaylandObject<wl_surface, [](wl_surface *surface) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(surface));
  }
}>;

using WlSubsurfacePtr =
    WaylandObject<wl_subsurface, [](wl_subsurface *subsurface) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(subsurface));
      }
    }>;

using WlRegionPtr = WaylandObject<wl_region, [](wl_region *region) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(region));
  }
}>;

// Buffer Objects
using WlBufferPtr = WaylandObject<wl_buffer, [](wl_buffer *buffer) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(buffer));
  }
}>;

using WlShmPoolPtr = WaylandObject<wl_shm_pool, [](wl_shm_pool *pool) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(pool));
  }
}>;

// Input Objects
using WlKeyboardPtr = WaylandObject<wl_keyboard, [](wl_keyboard *keyboard) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(keyboard));
  }
}>;

using WlPointerPtr = WaylandObject<wl_pointer, [](wl_pointer *pointer) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(pointer));
  }
}>;

using WlTouchPtr = WaylandObject<wl_touch, [](wl_touch *touch) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(touch));
  }
}>;

// Data Device Objects
using WlDataDevicePtr =
    WaylandObject<wl_data_device, [](wl_data_device *device) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(device));
      }
    }>;

using WlDataSourcePtr =
    WaylandObject<wl_data_source, [](wl_data_source *source) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(source));
      }
    }>;

using WlDataOfferPtr = WaylandObject<wl_data_offer, [](wl_data_offer *offer) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(offer));
  }
}>;

// XDG Shell Objects
using XdgWmBasePtr = WaylandObject<xdg_wm_base, [](xdg_wm_base *wm_base) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(wm_base));
  }
}>;

using XdgSurfacePtr = WaylandObject<xdg_surface, [](xdg_surface *surface) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(surface));
  }
}>;

using XdgToplevelPtr = WaylandObject<xdg_toplevel, [](xdg_toplevel *toplevel) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(toplevel));
  }
}>;

using XdgPopupPtr = WaylandObject<xdg_popup, [](xdg_popup *popup) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(popup));
  }
}>;

using XdgPositionerPtr =
    WaylandObject<xdg_positioner, [](xdg_positioner *positioner) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(positioner));
      }
    }>;

// XDG Decoration Objects
using ZxdgDecorationManagerV1Ptr = WaylandObject<
    zxdg_decoration_manager_v1, [](zxdg_decoration_manager_v1 *manager) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(manager));
      }
    }>;

using ZxdgToplevelDecorationV1Ptr = WaylandObject<
    zxdg_toplevel_decoration_v1, [](zxdg_toplevel_decoration_v1 *decoration) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(decoration));
      }
    }>;

// Viewporter Objects
using WpViewporterPtr =
    WaylandObject<wp_viewporter, [](wp_viewporter *viewporter) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(viewporter));
      }
    }>;

using WpViewportPtr = WaylandObject<wp_viewport, [](wp_viewport *viewport) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->proxy && api->proxy->Destroy) {
    api->proxy->Destroy(reinterpret_cast<wl_proxy *>(viewport));
  }
}>;

// Fractional Scale Objects
using WpFractionalScaleManagerV1Ptr =
    WaylandObject<wp_fractional_scale_manager_v1,
                  [](wp_fractional_scale_manager_v1 *manager) {
                    auto api = WaylandAPI::GetInstance();
                    if (api && api->proxy && api->proxy->Destroy) {
                      api->proxy->Destroy(
                          reinterpret_cast<wl_proxy *>(manager));
                    }
                  }>;

using WpFractionalScaleV1Ptr =
    WaylandObject<wp_fractional_scale_v1, [](wp_fractional_scale_v1 *scale) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(scale));
      }
    }>;

// Idle Inhibit Objects
using ZwpIdleInhibitManagerV1Ptr = WaylandObject<
    zwp_idle_inhibit_manager_v1, [](zwp_idle_inhibit_manager_v1 *manager) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(manager));
      }
    }>;

using ZwpIdleInhibitorV1Ptr =
    WaylandObject<zwp_idle_inhibitor_v1, [](zwp_idle_inhibitor_v1 *inhibitor) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(inhibitor));
      }
    }>;

// Pointer Constraints Objects
using ZwpPointerConstraintsV1Ptr = WaylandObject<
    zwp_pointer_constraints_v1, [](zwp_pointer_constraints_v1 *constraints) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(constraints));
      }
    }>;

using ZwpLockedPointerV1Ptr = WaylandObject<
    zwp_locked_pointer_v1, [](zwp_locked_pointer_v1 *locked_pointer) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(locked_pointer));
      }
    }>;

using ZwpConfinedPointerV1Ptr = WaylandObject<
    zwp_confined_pointer_v1, [](zwp_confined_pointer_v1 *confined_pointer) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(confined_pointer));
      }
    }>;

// Relative Pointer Objects
using ZwpRelativePointerManagerV1Ptr =
    WaylandObject<zwp_relative_pointer_manager_v1,
                  [](zwp_relative_pointer_manager_v1 *manager) {
                    auto api = WaylandAPI::GetInstance();
                    if (api && api->proxy && api->proxy->Destroy) {
                      api->proxy->Destroy(
                          reinterpret_cast<wl_proxy *>(manager));
                    }
                  }>;

using ZwpRelativePointerV1Ptr = WaylandObject<
    zwp_relative_pointer_v1, [](zwp_relative_pointer_v1 *relative_pointer) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(relative_pointer));
      }
    }>;

// XDG Activation Objects
using XdgActivationV1Ptr =
    WaylandObject<xdg_activation_v1, [](xdg_activation_v1 *activation) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(activation));
      }
    }>;

using XdgActivationTokenV1Ptr =
    WaylandObject<xdg_activation_token_v1, [](xdg_activation_token_v1 *token) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->proxy && api->proxy->Destroy) {
        api->proxy->Destroy(reinterpret_cast<wl_proxy *>(token));
      }
    }>;

// Cursor Objects (these use special cursor library destructors)
using WlCursorThemePtr =
    WaylandObject<wl_cursor_theme, [](wl_cursor_theme *theme) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->cursor && api->cursor->theme_destroy) {
        api->cursor->theme_destroy(theme);
      }
    }>;

// EGL Window Objects (these use special EGL destructors)
using WlEglWindowPtr = WaylandObject<wl_egl_window, [](wl_egl_window *window) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->egl && api->egl->Destroy) {
    api->egl->Destroy(window);
  }
}>;

// XKB Objects (these use special XKB destructors)
using XkbContextPtr = WaylandObject<xkb_context, [](xkb_context *context) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->xkb && api->xkb->context_unref) {
    api->xkb->context_unref(context);
  }
}>;

using XkbKeymapPtr = WaylandObject<xkb_keymap, [](xkb_keymap *keymap) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->xkb && api->xkb->keymap_unref) {
    api->xkb->keymap_unref(keymap);
  }
}>;

using XkbStatePtr = WaylandObject<xkb_state, [](xkb_state *state) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->xkb && api->xkb->state_unref) {
    api->xkb->state_unref(state);
  }
}>;

// LibDecor Objects (these use special LibDecor destructors)
using LibDecorPtr = WaylandObject<libdecor, [](libdecor *context) {
  auto api = WaylandAPI::GetInstance();
  if (api && api->libdecor && api->libdecor->unref) {
    api->libdecor->unref(context);
  }
}>;

using LibDecorFramePtr =
    WaylandObject<libdecor_frame, [](libdecor_frame *frame) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->libdecor && api->libdecor->frame_unref) {
        api->libdecor->frame_unref(frame);
      }
    }>;

using LibDecorStatePtr =
    WaylandObject<libdecor_state, [](libdecor_state *state) {
      auto api = WaylandAPI::GetInstance();
      if (api && api->libdecor && api->libdecor->StateFree) {
        api->libdecor->StateFree(state);
      }
    }>;

int CreateShmFile();

class ShmBuffer {
public:
  ShmBuffer();
  ~ShmBuffer();
  // Move semantics
  ShmBuffer(ShmBuffer &&other) noexcept;
  ShmBuffer &operator=(ShmBuffer &&other) noexcept;
  // Delete copy operations
  ShmBuffer(const ShmBuffer &) = delete;
  ShmBuffer &operator=(const ShmBuffer &) = delete;

  bool Create(int width, int height, wl_shm *shm);
  void *Data() const;
  size_t Size() const;
  wl_buffer *Buffer() const;

private:
  void Clean() {
    buffer_.reset();

    if (data_ && data_ != MAP_FAILED) {
      munmap(data_, size_);
      data_ = nullptr;
    }

    if (fd_ >= 0) {
      close(fd_);
      fd_ = -1;
    }

    size_ = 0;
  }

private:
  void *data_;
  size_t size_;
  int fd_;
  WlBufferPtr buffer_;
};
struct WlFallbackEdge {
  WlSurfacePtr surface;
  WlSubsurfacePtr subSurface;
  WpViewportPtr viewport;

  // Reset all objects
  void reset() {
    viewport.reset();
    subSurface.reset();
    surface.reset();
  }
};
struct PlatformMonitor {
  WlOutputPtr output;
  uint32_t name;
  int32_t currentMode;
  int32_t x;
  int32_t y;
  int32_t scale;
};

} // namespace GloryWindowSystem