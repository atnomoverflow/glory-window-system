#pragma once
#include "GloryWindowSystem/Core.hpp"
#include "GloryWindowSystem/LibLazyLoader.hpp"
#include <memory>
#include <xkbcommon/xkbcommon-compose.h>
#include <xkbcommon/xkbcommon.h>
extern "C" {
#include "fractional-scale-v1-client-protocol.h"
#include "idle-inhibit-unstable-v1-client-protocol.h"
#include "pointer-constraints-unstable-v1-client-protocol.h"
#include "relative-pointer-unstable-v1-client-protocol.h"
#include "viewporter-client-protocol.h"
#include "wayland-client-protocol.h"
#include "xdg-activation-v1-client-protocol.h"
#include "xdg-decoration-unstable-v1-client-protocol.h"
#include "xdg-shell-client-protocol.h"
#include <wayland-client.h>
}

namespace GloryWindowSystem {
// Display
using wl_display_connect_t = struct wl_display *(*)(const char *);
using wl_display_disconnect_t = void (*)(struct wl_display *);
using wl_display_flush_t = int (*)(struct wl_display *);
using wl_display_roundtrip_t = int (*)(struct wl_display *);

// Additional display-related
using wl_display_cancel_read_t = void (*)(struct wl_display *);
using wl_display_dispatch_pending_t = int (*)(struct wl_display *);
using wl_display_read_events_t = int (*)(struct wl_display *);
using wl_display_get_fd_t = int (*)(struct wl_display *);
using wl_display_prepare_read_t = int (*)(struct wl_display *);
using wl_display_dispatch_t = int (*)(struct wl_display *);
// Proxy
using wl_proxy_marshal_t = void (*)(struct wl_proxy *, uint32_t, ...);
using wl_proxy_add_listener_t = int (*)(struct wl_proxy *, void (**)(void),
                                        void *);
using wl_proxy_destroy_t = void (*)(struct wl_proxy *);
using wl_proxy_marshal_constructor_t =
    struct wl_proxy *(*)(struct wl_proxy *, uint32_t,
                         const struct wl_interface *, ...);
using wl_proxy_marshal_constructor_versioned_t =
    struct wl_proxy *(*)(struct wl_proxy *, uint32_t,
                         const struct wl_interface *, uint32_t, ...);
using wl_proxy_get_user_data_t = void *(*)(struct wl_proxy *);
using wl_proxy_set_user_data_t = void (*)(struct wl_proxy *, void *);
using wl_proxy_set_tag_t = void (*)(struct wl_proxy *, const char *const *);
using wl_proxy_get_tag_t = const char *const *(*)(struct wl_proxy *);
using wl_proxy_get_version_t = uint32_t (*)(struct wl_proxy *);
using wl_proxy_marshal_flags_t =
    struct wl_proxy *(*)(struct wl_proxy *, uint32_t,
                         const struct wl_interface *, uint32_t, uint32_t, ...);

// Egl
using wl_egl_window_create_t = struct wl_egl_window *(*)(struct wl_surface *,
                                                         int, int);
;
using wl_egl_window_destroy_t = void (*)(struct wl_egl_window *);
;
using wl_egl_window_resize_t = void (*)(struct wl_egl_window *, int, int, int,
                                        int);
;

// xkb
using xkb_context_new_t = struct xkb_context *(*)(enum xkb_context_flags);
using xkb_context_unref_t = void (*)(struct xkb_context *);
using xkb_keymap_new_from_string_t =
    struct xkb_keymap *(*)(struct xkb_context *, const char *,
                           enum xkb_keymap_format,
                           enum xkb_keymap_compile_flags);
using xkb_keymap_unref_t = void (*)(struct xkb_keymap *);
using xkb_keymap_mod_get_index_t = xkb_mod_index_t (*)(struct xkb_keymap *,
                                                       const char *);
using xkb_keymap_key_repeats_t = int (*)(struct xkb_keymap *, xkb_keycode_t);
using xkb_keymap_key_get_syms_by_level_t = int (*)(struct xkb_keymap *,
                                                   xkb_keycode_t,
                                                   xkb_layout_index_t,
                                                   xkb_level_index_t,
                                                   const xkb_keysym_t **);
using xkb_state_new_t = struct xkb_state *(*)(struct xkb_keymap *);
using xkb_state_unref_t = void (*)(struct xkb_state *);
using xkb_state_key_get_syms_t = int (*)(struct xkb_state *, xkb_keycode_t,
                                         const xkb_keysym_t **);
using xkb_state_update_mask_t = enum xkb_state_component (*)(
    struct xkb_state *, xkb_mod_mask_t, xkb_mod_mask_t, xkb_mod_mask_t,
    xkb_layout_index_t, xkb_layout_index_t, xkb_layout_index_t);
using xkb_state_key_get_layout_t = xkb_layout_index_t (*)(struct xkb_state *,
                                                          xkb_keycode_t);
using xkb_state_mod_index_is_active_t = int (*)(struct xkb_state *,
                                                xkb_mod_index_t,
                                                enum xkb_state_component);
using xkb_keysym_to_utf32_t = uint32_t (*)(xkb_keysym_t);
using xkb_keysym_to_utf8_t = int (*)(xkb_keysym_t, char *, size_t);

// libdecor

struct libdecor;
struct libdecor_frame;
struct libdecor_state;
struct libdecor_configuration;

enum libdecor_error {
  LIBDECOR_ERROR_COMPOSITOR_INCOMPATIBLE,
  LIBDECOR_ERROR_INVALID_FRAME_CONFIGURATION,
};

enum libdecor_window_state {
  LIBDECOR_WINDOW_STATE_NONE = 0,
  LIBDECOR_WINDOW_STATE_ACTIVE = 1,
  LIBDECOR_WINDOW_STATE_MAXIMIZED = 2,
  LIBDECOR_WINDOW_STATE_FULLSCREEN = 4,
  LIBDECOR_WINDOW_STATE_TILED_LEFT = 8,
  LIBDECOR_WINDOW_STATE_TILED_RIGHT = 16,
  LIBDECOR_WINDOW_STATE_TILED_TOP = 32,
  LIBDECOR_WINDOW_STATE_TILED_BOTTOM = 64
};

enum libdecor_capabilities {
  LIBDECOR_ACTION_MOVE = 1,
  LIBDECOR_ACTION_RESIZE = 2,
  LIBDECOR_ACTION_MINIMIZE = 4,
  LIBDECOR_ACTION_FULLSCREEN = 8,
  LIBDECOR_ACTION_CLOSE = 16
};

struct libdecor_interface {
  void (*error)(struct libdecor *, enum libdecor_error, const char *);
  void (*reserved0)(void);
  void (*reserved1)(void);
  void (*reserved2)(void);
  void (*reserved3)(void);
  void (*reserved4)(void);
  void (*reserved5)(void);
  void (*reserved6)(void);
  void (*reserved7)(void);
  void (*reserved8)(void);
  void (*reserved9)(void);
};

struct libdecor_frame_interface {
  void (*configure)(struct libdecor_frame *, struct libdecor_configuration *,
                    void *);
  void (*close)(struct libdecor_frame *, void *);
  void (*commit)(struct libdecor_frame *, void *);
  void (*dismiss_popup)(struct libdecor_frame *, const char *, void *);
  void (*reserved0)(void);
  void (*reserved1)(void);
  void (*reserved2)(void);
  void (*reserved3)(void);
  void (*reserved4)(void);
  void (*reserved5)(void);
  void (*reserved6)(void);
  void (*reserved7)(void);
  void (*reserved8)(void);
  void (*reserved9)(void);
};
using libdecor_state_new_t = struct libdecor_state *(*)(int, int);
using libdecor_state_free_t = void (*)(struct libdecor_state *);

using libdecor_new_t = struct libdecor *(*)(struct wl_display *,
                                            const struct libdecor_interface *);
using libdecor_unref_t = void (*)(struct libdecor *);
using libdecor_get_fd_t = int (*)(struct libdecor *);
using libdecor_dispatch_t = int (*)(struct libdecor *, int);
using libdecor_frame_set_app_id_t = void (*)(struct libdecor_frame *,
                                             const char *);

using libdecor_decorate_t =
    struct libdecor_frame *(*)(struct libdecor *, struct wl_surface *,
                               const struct libdecor_frame_interface *, void *);
using libdecor_frame_unref_t = void (*)(struct libdecor_frame *);
using libdecor_frame_set_title_t = void (*)(struct libdecor_frame *,
                                            const char *);
using libdecor_frame_set_min_content_size_t = void (*)(struct libdecor_frame *,
                                                       int, int);
using libdecor_frame_set_max_content_size_t = void (*)(struct libdecor_frame *,
                                                       int, int);
using libdecor_frame_unset_capabilities_t =
    void (*)(struct libdecor_frame *, enum libdecor_capabilities);
using libdecor_frame_set_capabilities_t = void (*)(struct libdecor_frame *,
                                                   enum libdecor_capabilities);

using libdecor_frame_set_visibility_t = void (*)(struct libdecor_frame *,
                                                 bool visible);

using libdecor_configuration_get_window_state_t =
    bool (*)(struct libdecor_configuration *, enum libdecor_window_state *);
using libdecor_frame_move_t = void (*)(struct libdecor_frame *,
                                       struct wl_seat *, uint32_t);
using libdecor_configuration_get_content_size_t = bool (*)(
    struct libdecor_configuration *, struct libdecor_frame *, int *, int *);
using libdecor_frame_commit_t = void (*)(struct libdecor_frame *,
                                         struct libdecor_state *,
                                         struct libdecor_configuration *);
using libdecor_frame_set_minimized_t = void (*)(struct libdecor_frame *);
using libdecor_frame_set_maximized_t = void (*)(struct libdecor_frame *);
using libdecor_frame_unset_maximized_t = void (*)(struct libdecor_frame *);
using libdecor_frame_set_fullscreen_t = void (*)(struct libdecor_frame *,
                                                 struct wl_output *);
using libdecor_frame_unset_fullscreen_t = void (*)(struct libdecor_frame *);
using libdecor_frame_is_floating_t = bool (*)(struct libdecor_frame *);
using libdecor_frame_map_t = void (*)(struct libdecor_frame *);
using libdecor_frame_get_xdg_surface_t =
    struct xdg_surface *(*)(struct libdecor_frame *);
using libdecor_frame_get_xdg_toplevel_t =
    struct xdg_toplevel *(*)(struct libdecor_frame *);

// Registry
using wl_registry_bind_t = void *(*)(struct wl_registry *, uint32_t,
                                     const struct wl_interface *, uint32_t);
using wl_registry_add_listener_t = int (*)(struct wl_registry *, const void *,
                                           void *);

// Compositor
using wl_compositor_create_surface_t =
    struct wl_surface *(*)(struct wl_compositor *);

// Surface
using wl_surface_commit_t = void (*)(struct wl_surface *);
using wl_surface_attach_t = void (*)(struct wl_surface *, struct wl_buffer *,
                                     int32_t, int32_t);
using wl_surface_damage_t = void (*)(struct wl_surface *, int32_t, int32_t,
                                     int32_t, int32_t);
using wl_surface_add_listener_t = int (*)(struct wl_surface *, const void *,
                                          void *);
using wl_surface_set_user_data_t = void (*)(struct wl_surface *, void *);
// XDG Shell
using xdg_wm_base_get_xdg_surface_t =
    struct xdg_surface *(*)(struct xdg_wm_base *, struct wl_surface *);
using xdg_surface_get_toplevel_t =
    struct xdg_toplevel *(*)(struct xdg_surface *);
using xdg_surface_ack_configure_t = void (*)(struct xdg_surface *, uint32_t);
using xdg_toplevel_set_title_t = void (*)(struct xdg_toplevel *, const char *);
using xdg_toplevel_set_min_size_t = void (*)(struct xdg_toplevel *, int32_t,
                                             int32_t);
using xdg_toplevel_set_max_size_t = void (*)(struct xdg_toplevel *, int32_t,
                                             int32_t);

// Input
using wl_seat_add_listener_t = int (*)(struct wl_seat *, const void *, void *);
using wl_seat_get_keyboard_t = struct wl_keyboard *(*)(struct wl_seat *);
using wl_seat_get_pointer_t = struct wl_pointer *(*)(struct wl_seat *);

// Keyboard
using wl_keyboard_add_listener_t = int (*)(struct wl_keyboard *, const void *,
                                           void *);

// Pointer
using wl_pointer_add_listener_t = int (*)(struct wl_pointer *, const void *,
                                          void *);

// Shared Memory
using wl_shm_create_pool_t = struct wl_shm_pool *(*)(struct wl_shm *, int32_t,
                                                     int32_t);
using wl_cursor_theme_load_t = struct wl_cursor_theme *(*)(const char *, int,
                                                           struct wl_shm *);
using wl_cursor_theme_destroy_t = void (*)(struct wl_cursor_theme *);
using wl_cursor_theme_get_cursor_t =
    struct wl_cursor *(*)(struct wl_cursor_theme *, const char *);
using wl_cursor_image_get_buffer_t =
    struct wl_buffer *(*)(struct wl_cursor_image *);

// Wayland protocol function pointers (loaded dynamically)
class GLORY_API WaylandAPI {
public:
  // Core Wayland functions
  class Display {
  public:
    wl_display_disconnect_t disconnect;
    wl_display_flush_t flush;
    wl_display_roundtrip_t roundtrip;
    wl_display_cancel_read_t cancel_read;
    wl_display_dispatch_pending_t dispatch_pending;
    wl_display_read_events_t read_events;
    wl_display_get_fd_t get_fd;
    wl_display_prepare_read_t PrepareRead;
    wl_display_dispatch_t dispatch;
    wl_display_connect_t connect; // Add this line

    Display()
        : disconnect(nullptr), flush(nullptr), roundtrip(nullptr),
          cancel_read(nullptr), dispatch_pending(nullptr), read_events(nullptr),
          get_fd(nullptr), PrepareRead(nullptr), dispatch(nullptr),
          connect(nullptr) {}
  };

  class Proxy {
  public:
    wl_proxy_marshal_t Marshal;
    wl_proxy_add_listener_t AddListener;
    wl_proxy_destroy_t Destroy;
    wl_proxy_marshal_constructor_t MarshalConstructor;
    wl_proxy_marshal_constructor_versioned_t ConstructorVersioned;
    wl_proxy_get_user_data_t GetUserData;
    wl_proxy_set_user_data_t SetUserData;
    wl_proxy_set_tag_t SetTag;
    wl_proxy_get_tag_t GetTag;
    wl_proxy_marshal_flags_t MarshalFlags;
    wl_proxy_get_version_t GetVersion;

    Proxy()
        : Marshal(nullptr), AddListener(nullptr), Destroy(nullptr),
          MarshalConstructor(nullptr), ConstructorVersioned(nullptr),
          GetUserData(nullptr), SetUserData(nullptr), SetTag(nullptr),
          GetTag(nullptr), MarshalFlags(nullptr), GetVersion(nullptr) {}
  };

  class Cursor {
  public:
    wl_cursor_theme_load_t theme_load;
    wl_cursor_theme_destroy_t theme_destroy;
    wl_cursor_theme_get_cursor_t theme_get_cursor;
    wl_cursor_image_get_buffer_t image_get_buffer;

    Cursor()
        : theme_load(nullptr), theme_destroy(nullptr),
          theme_get_cursor(nullptr), image_get_buffer(nullptr) {}
  };

  // Registry functions
  class Registry {
  public:
    wl_registry_bind_t bind;
    wl_registry_add_listener_t add_listener;

    Registry() : bind(nullptr), add_listener(nullptr) {}
  };

  // Compositor functions
  class Compositor {
  public:
    wl_compositor_create_surface_t CreateSurface;

    Compositor() : CreateSurface(nullptr) {}
  };

  // Surface functions
  class Surface {
  public:
    wl_surface_commit_t Commit;
    wl_surface_attach_t Attach;
    wl_surface_damage_t Damage;
    wl_surface_add_listener_t AddListener;
    wl_surface_set_user_data_t SetUserData;
    Surface()
        : Commit(nullptr), Attach(nullptr), Damage(nullptr),
          AddListener(nullptr), SetUserData(nullptr) {}
  };

  // XDG Shell namespace
  class XDG {
  public:
    class WM {
    public:
      xdg_wm_base_get_xdg_surface_t GetXdgSurface;

      WM() : GetXdgSurface(nullptr) {}
    };

    class Surface {
    public:
      xdg_surface_get_toplevel_t get_toplevel;
      xdg_surface_ack_configure_t ack_configure;

      Surface() : get_toplevel(nullptr), ack_configure(nullptr) {}
    };

    class Toplevel {
    public:
      xdg_toplevel_set_title_t set_title;
      xdg_toplevel_set_min_size_t set_min_size;
      xdg_toplevel_set_max_size_t set_max_size;

      Toplevel()
          : set_title(nullptr), set_min_size(nullptr), set_max_size(nullptr) {}
    };

    WM wm;
    Surface surface;
    Toplevel toplevel;
  };

  class Xkb {
  public:
    xkb_context_new_t context_new;
    xkb_context_unref_t context_unref;
    xkb_keymap_new_from_string_t keymap_new_from_string;
    xkb_keymap_unref_t keymap_unref;
    xkb_keymap_mod_get_index_t keymap_mod_get_index;
    xkb_keymap_key_repeats_t keymap_key_repeats;
    xkb_keymap_key_get_syms_by_level_t keymap_key_get_syms_by_level;
    xkb_state_new_t state_new;
    xkb_state_unref_t state_unref;
    xkb_state_key_get_syms_t state_key_get_syms;
    xkb_state_update_mask_t state_update_mask;
    xkb_state_key_get_layout_t state_key_get_layout;
    xkb_state_mod_index_is_active_t state_mod_index_is_active;
    xkb_keysym_to_utf32_t keysym_to_utf32;
    xkb_keysym_to_utf8_t keysym_to_utf8;

    Xkb()
        : context_new(nullptr), context_unref(nullptr),
          keymap_new_from_string(nullptr), keymap_unref(nullptr),
          keymap_mod_get_index(nullptr), keymap_key_repeats(nullptr),
          keymap_key_get_syms_by_level(nullptr), state_new(nullptr),
          state_unref(nullptr), state_key_get_syms(nullptr),
          state_update_mask(nullptr), state_key_get_layout(nullptr),
          state_mod_index_is_active(nullptr), keysym_to_utf32(nullptr),
          keysym_to_utf8(nullptr) {}
  };

  class LibDecor {
  public:
    libdecor_state_free_t StateFree;
    libdecor_state_new_t StateNew;
    libdecor_dispatch_t Dispatch;
    libdecor_frame_set_app_id_t frame_set_app_id;
    libdecor_get_fd_t get_fd;
    libdecor_new_t new_context;
    libdecor_unref_t unref;
    libdecor_decorate_t decorate;
    libdecor_frame_unref_t frame_unref;
    libdecor_frame_set_title_t frame_set_title;
    libdecor_frame_set_min_content_size_t frame_set_min_content_size;
    libdecor_frame_set_max_content_size_t frame_set_max_content_size;
    libdecor_frame_unset_capabilities_t frame_unset_capabilities;
    libdecor_frame_set_capabilities_t frame_set_capabilities;
    libdecor_frame_set_visibility_t frame_set_visibility;
    libdecor_configuration_get_window_state_t configuration_get_window_state;
    libdecor_frame_move_t frame_move;
    libdecor_configuration_get_content_size_t configuration_get_content_size;
    libdecor_frame_commit_t frame_commit;
    libdecor_frame_set_minimized_t frame_set_minimized;
    libdecor_frame_set_maximized_t frame_set_maximized;
    libdecor_frame_unset_maximized_t frame_unset_maximized;
    libdecor_frame_set_fullscreen_t frame_set_fullscreen;
    libdecor_frame_unset_fullscreen_t frame_unset_fullscreen;
    libdecor_frame_is_floating_t frame_is_floating;
    libdecor_frame_map_t frame_map;
    libdecor_frame_get_xdg_surface_t frame_get_xdg_surface;
    libdecor_frame_get_xdg_toplevel_t frame_get_xdg_toplevel;

    LibDecor()
        : StateFree(nullptr), StateNew(nullptr), Dispatch(nullptr),
          frame_set_app_id(nullptr), get_fd(nullptr), new_context(nullptr),
          unref(nullptr), decorate(nullptr), frame_unref(nullptr),
          frame_set_title(nullptr), frame_set_min_content_size(nullptr),
          frame_set_max_content_size(nullptr),
          frame_unset_capabilities(nullptr), frame_set_capabilities(nullptr),
          frame_set_visibility(nullptr),
          configuration_get_window_state(nullptr), frame_move(nullptr),
          configuration_get_content_size(nullptr), frame_commit(nullptr),
          frame_set_minimized(nullptr), frame_set_maximized(nullptr),
          frame_unset_maximized(nullptr), frame_set_fullscreen(nullptr),
          frame_unset_fullscreen(nullptr), frame_is_floating(nullptr),
          frame_map(nullptr), frame_get_xdg_surface(nullptr),
          frame_get_xdg_toplevel(nullptr) {}
  };

  // Input handling
  class Input {
  public:
    class Seat {
    public:
      wl_seat_add_listener_t AddListener;
      wl_seat_get_keyboard_t GetKeyboard;
      wl_seat_get_pointer_t GetPointer;

      Seat()
          : AddListener(nullptr), GetKeyboard(nullptr), GetPointer(nullptr) {}
    };

    class Keyboard {
    public:
      wl_keyboard_add_listener_t AddListener;

      Keyboard() : AddListener(nullptr) {}
    };

    class Pointer {
    public:
      wl_pointer_add_listener_t AddListener;

      Pointer() : AddListener(nullptr) {}
    };

    Seat seat;
    Keyboard keyboard;
    Pointer pointer;
  };

  class Egl {
  public:
    wl_egl_window_create_t Create;
    wl_egl_window_destroy_t Destroy;
    wl_egl_window_resize_t Resize;

    Egl() : Create(nullptr), Destroy(nullptr), Resize(nullptr) {}
  };

  // Shared memory
  class SHM {
  public:
    wl_shm_create_pool_t CreatePool;

    SHM() : CreatePool(nullptr) {}
  };

public:
  // Destructor
  ~WaylandAPI() = default;
  static std::shared_ptr<WaylandAPI> GetInstance();
  // Delete copy constructor and assignment operator
  WaylandAPI(const WaylandAPI &) = delete;
  WaylandAPI &operator=(const WaylandAPI &) = delete;

  // Move constructor and assignment operator
  WaylandAPI(WaylandAPI &&) = default;
  WaylandAPI &operator=(WaylandAPI &&) = default;

  // Cleanup method
  void Clean();
  bool Init();

  // Check if specific libraries are loaded
  bool IsWaylandClientLoaded() const;
  bool IsLibDecorAvailable() const;
  bool IsCursorAvailable() const;
  bool IsEGLAvailable() const;
  wl_display *ConnectToWaylandDisplay();

  // Member instances
  std::unique_ptr<Display> display;
  std::unique_ptr<Proxy> proxy;
  std::unique_ptr<Cursor> cursor;
  std::unique_ptr<Registry> registry;
  std::unique_ptr<Compositor> compositor;
  std::unique_ptr<Surface> surface;
  std::unique_ptr<XDG> xdg;
  std::unique_ptr<Xkb> xkb;
  std::unique_ptr<LibDecor> libdecor;
  std::unique_ptr<Input> input;
  std::unique_ptr<Egl> egl;
  std::unique_ptr<SHM> shm;

private:
  // Constructor - initialize all unique_ptrs
  WaylandAPI();

  // Load librariy
  bool LoadWaylandClientLib();
  bool LoadWaylandClientSymbol();
  bool LoadWaylandCursorLib();
  bool LoadWaylandCursorSymbol();

  // Load librariy symbols
  bool LoadWaylandEGLLib();
  bool LoadWaylandEGLSymbol();
  bool LoadXkbCommonLib();
  bool LoadXkbCommonSymbol();
  bool LoadDecorLib();
  bool LoadDecorLibSymbol();
  // Library loaders
  std::unique_ptr<LibraryLoader> clientLib_;
  std::unique_ptr<LibraryLoader> xkbLib_;
  std::unique_ptr<LibraryLoader> decorLib_;
  std::unique_ptr<LibraryLoader> eglLib_;
  std::unique_ptr<LibraryLoader> cursorLib_;
  std::unique_ptr<LibraryLoader> libdecorLib_;
  static std::shared_ptr<WaylandAPI> instance_;
  // Private helper methods
};

} // namespace GloryWindowSystem