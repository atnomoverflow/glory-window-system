#include "GloryWindowSystem/Platform/Wayland/WaylandAPI.hpp"
#include <iostream>
#include <memory>
#ifdef __cplusplus
extern "C" {
#endif
// NOTE: Versions of wayland-scanner prior to 1.17.91 named every global array
// of wl_interface pointers 'types', making it impossible to combine several
// unmodified private-code files into a single compilation unit
// HACK: We override this name with a macro for each file, allowing them to
// coexist
#include <wayland-client-core.h>


// Override 'types' before including each protocol header
#define types fractional_scale_v1_types
#include "fractional-scale-v1-client-protocol-code.h"
#undef types

#define types idle_inhibit_v1_types
#include "idle-inhibit-unstable-v1-client-protocol-code.h"
#undef types

#define types pointer_constraints_v1_types
#include "pointer-constraints-unstable-v1-client-protocol-code.h"
#undef types

#define types relative_pointer_v1_types
#include "relative-pointer-unstable-v1-client-protocol-code.h"
#undef types

#define types viewporter_v1_types
#include "viewporter-client-protocol-code.h"
#undef types

#define types wayland_types
#include "wayland-client-protocol-code.h"
#undef types

#define types xdg_activation_v1_types
#include "xdg-activation-v1-client-protocol-code.h"
#undef types

#define types xdg_decoration_v1_types
#include "xdg-decoration-unstable-v1-client-protocol-code.h"
#undef types

#define types xdg_shell_types
#include "xdg-shell-client-protocol-code.h"
#undef types
#ifdef __cplusplus
}
#endif
std::shared_ptr<GloryWindowSystem::WaylandAPI>
    GloryWindowSystem::WaylandAPI::instance_ = nullptr;

std::shared_ptr<GloryWindowSystem::WaylandAPI>
GloryWindowSystem::WaylandAPI::GetInstance() {
  if (!instance_) {
    instance_ = std::shared_ptr<WaylandAPI>(new WaylandAPI());
  }
  return instance_;
}

GloryWindowSystem::WaylandAPI::WaylandAPI()
    : display(std::make_unique<Display>()), proxy(std::make_unique<Proxy>()),
      cursor(std::make_unique<Cursor>()),
      registry(std::make_unique<Registry>()),
      compositor(std::make_unique<Compositor>()),
      surface(std::make_unique<Surface>()), xdg(std::make_unique<XDG>()),
      xkb(std::make_unique<Xkb>()), libdecor(std::make_unique<LibDecor>()),
      input(std::make_unique<Input>()), egl(std::make_unique<Egl>()),
      shm(std::make_unique<SHM>()) {
  LoadWaylandClientLib();
}

void GloryWindowSystem::WaylandAPI::Clean() {
  libdecorLib_.reset();
  cursorLib_.reset();
  eglLib_.reset();
  decorLib_.reset();
  xkbLib_.reset();
  clientLib_.reset();
}

bool GloryWindowSystem::WaylandAPI::Init() {

  if (!LoadWaylandClientLib()) {
    return false;
  }
  if (!LoadWaylandClientSymbol()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed, "Failed to load librairy",
              "Wayland: Failed to load libwayland-client entry point");
    return false;
  }

  if (!LoadWaylandCursorLib()) {
    return false;
  }
  if (!LoadWaylandCursorSymbol()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed, "Failed to load librairy",
              "Wayland: Failed to load libwayland-cursor entry point");
    return false;
  }
  if (!LoadWaylandEGLLib()) {
    return false;
  }

  if (!LoadWaylandEGLSymbol()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed, "Failed to load librairy",
              "Wayland: Failed to load libwayland-egl entry point");
    return false;
  }
  if (!LoadXkbCommonLib()) {
    return false;
  }
  if (!LoadXkbCommonSymbol()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed, "Failed to load library",
              "Wayland: Failed to load xkb common entry points");
    return false;
  }
  // optional librairy
  if (LoadDecorLib()) {
    if (!LoadDecorLibSymbol())
      GWS_WARNING(GWSErrorCode::InitializationFailed, "Failed to load library",
                  "LibDecor: Failed to load essential libdecor entry points");
  }

  return true;
}
bool GloryWindowSystem::WaylandAPI::IsWaylandClientLoaded() const {
  return clientLib_ != nullptr && display->cancel_read &&
         display->PrepareRead && display->read_events && display->disconnect &&
         display->dispatch_pending && display->flush && display->get_fd &&
         display->roundtrip && proxy->AddListener && proxy->Marshal &&
         proxy->ConstructorVersioned && proxy->MarshalConstructor &&
         proxy->MarshalFlags && proxy->Destroy && proxy->GetTag &&
         proxy->SetTag && proxy->GetUserData && proxy->SetUserData &&
         proxy->GetVersion;
}

bool GloryWindowSystem::WaylandAPI::IsLibDecorAvailable() const {
  return libdecorLib_ != nullptr && libdecor->new_context && libdecor->unref &&
         libdecor->get_fd && libdecor->Dispatch && libdecor->decorate &&
         libdecor->frame_unref && libdecor->frame_set_title &&
         libdecor->frame_set_min_content_size &&
         libdecor->frame_set_max_content_size && libdecor->frame_move &&
         libdecor->frame_commit && libdecor->frame_set_minimized &&
         libdecor->frame_set_maximized && libdecor->frame_unset_maximized &&
         libdecor->frame_set_fullscreen && libdecor->frame_unset_fullscreen &&
         libdecor->frame_is_floating && libdecor->frame_map &&
         libdecor->frame_get_xdg_surface && libdecor->frame_get_xdg_toplevel;
}

bool GloryWindowSystem::WaylandAPI::IsCursorAvailable() const {
  return cursorLib_ != nullptr && cursor->image_get_buffer &&
         cursor->theme_get_cursor && cursor->theme_load &&
         cursor->theme_destroy;
}

bool GloryWindowSystem::WaylandAPI::IsEGLAvailable() const {
  return eglLib_ != nullptr && egl->Create && egl->Destroy && egl->Resize;
}

wl_display *GloryWindowSystem::WaylandAPI::ConnectToWaylandDisplay() {
  if (!clientLib_) {
    return nullptr;
  }

   display->connect =
      clientLib_->GetLibrarySymbol<wl_display_connect_t>("wl_display_connect").GetValue();
  if (!display->connect) {
    return nullptr;
  }

  wl_display *display_conn = display->connect(nullptr);
  return display_conn; // Can be nullptr if connection failed
}
bool GloryWindowSystem::WaylandAPI::LoadWaylandClientLib() {
  clientLib_ = std::make_unique<LibraryLoader>("libwayland-client.so.0");
  if (!clientLib_->IsLoaded()) {
    return false;
  }
  return true;
}

bool GloryWindowSystem::WaylandAPI::LoadWaylandClientSymbol() {
  if (!clientLib_->IsLoaded()) {
    return false;
  }
  // Load display functions
  display->disconnect =
      clientLib_
          ->GetLibrarySymbol<wl_display_disconnect_t>("wl_display_disconnect")
          .GetValue();
  display->flush =
      clientLib_->GetLibrarySymbol<wl_display_flush_t>("wl_display_flush")
          .GetValue();
  display->roundtrip =
      clientLib_
          ->GetLibrarySymbol<wl_display_roundtrip_t>("wl_display_roundtrip")
          .GetValue();
  display->dispatch_pending =
      clientLib_
          ->GetLibrarySymbol<wl_display_dispatch_pending_t>(
              "wl_display_dispatch_pending")
          .GetValue();
  display->get_fd =
      clientLib_->GetLibrarySymbol<wl_display_get_fd_t>("wl_display_get_fd")
          .GetValue();
  display->PrepareRead = clientLib_
                             ->GetLibrarySymbol<wl_display_prepare_read_t>(
                                 "wl_display_prepare_read")
                             .GetValue();
  display->read_events =
      clientLib_
          ->GetLibrarySymbol<wl_display_read_events_t>("wl_display_read_events")
          .GetValue();
  display->cancel_read =
      clientLib_
          ->GetLibrarySymbol<wl_display_cancel_read_t>("wl_display_cancel_read")
          .GetValue();

  display->dispatch =
      clientLib_->GetLibrarySymbol<wl_display_dispatch_t>("wl_display_dispatch")
          .GetValue();

  // Load proxy functions
  proxy->AddListener =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_add_listener_t>("wl_proxy_add_listener")
          .GetValue();
  proxy->Marshal =
      clientLib_->GetLibrarySymbol<wl_proxy_marshal_t>("wl_proxy_marshal")
          .GetValue();
  proxy->ConstructorVersioned =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_marshal_constructor_versioned_t>(
              "wl_proxy_marshal_constructor_versioned")
          .GetValue();
  proxy->MarshalConstructor =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_marshal_constructor_t>(
              "wl_proxy_marshal_constructor")
          .GetValue();
  proxy->MarshalFlags =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_marshal_flags_t>("wl_proxy_marshal_flags")
          .GetValue();
  proxy->Destroy =
      clientLib_->GetLibrarySymbol<wl_proxy_destroy_t>("wl_proxy_destroy")
          .GetValue();
  proxy->GetTag =
      clientLib_->GetLibrarySymbol<wl_proxy_get_tag_t>("wl_proxy_get_tag")
          .GetValue();
  proxy->SetTag =
      clientLib_->GetLibrarySymbol<wl_proxy_set_tag_t>("wl_proxy_set_tag")
          .GetValue();
  proxy->GetUserData =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_get_user_data_t>("wl_proxy_get_user_data")
          .GetValue();
  proxy->SetUserData =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_set_user_data_t>("wl_proxy_set_user_data")
          .GetValue();
  proxy->GetVersion =
      clientLib_
          ->GetLibrarySymbol<wl_proxy_get_version_t>("wl_proxy_get_version")
          .GetValue();

  // Update your validation to include the new function:
  return display->cancel_read && display->PrepareRead && display->read_events &&
         display->disconnect && display->dispatch_pending && display->flush &&
         display->get_fd && display->roundtrip &&
         display->dispatch && // <-- Add this
         proxy->AddListener && proxy->Marshal && proxy->ConstructorVersioned &&
         proxy->MarshalConstructor && proxy->MarshalFlags && proxy->Destroy &&
         proxy->GetTag && proxy->SetTag && proxy->GetUserData &&
         proxy->SetUserData && proxy->GetVersion;
}
bool GloryWindowSystem::WaylandAPI::LoadWaylandCursorLib() {
  cursorLib_ = std::make_unique<LibraryLoader>("libwayland-cursor.so.0");
  if (!cursorLib_->IsLoaded()) {
    return false;
  }
  return true;
}
bool GloryWindowSystem::WaylandAPI::LoadWaylandCursorSymbol() {
  if (!cursorLib_->IsLoaded()) {
    return false;
  }

  cursor->theme_load =
      cursorLib_
          ->GetLibrarySymbol<wl_cursor_theme_load_t>("wl_cursor_theme_load")
          .GetValue();
  cursor->theme_get_cursor =
      cursorLib_
          ->GetLibrarySymbol<wl_cursor_theme_get_cursor_t>(
              "wl_cursor_theme_get_cursor")
          .GetValue();
  cursor->theme_destroy = cursorLib_
                              ->GetLibrarySymbol<wl_cursor_theme_destroy_t>(
                                  "wl_cursor_theme_destroy")
                              .GetValue();
  cursor->image_get_buffer =
      cursorLib_
          ->GetLibrarySymbol<wl_cursor_image_get_buffer_t>(
              "wl_cursor_image_get_buffer")
          .GetValue();

  return cursor->image_get_buffer && cursor->theme_get_cursor &&
         cursor->theme_load && cursor->theme_destroy;
}

bool GloryWindowSystem::WaylandAPI::LoadWaylandEGLLib() {
  eglLib_ = std::make_unique<LibraryLoader>("libwayland-egl.so.1");
  if (!eglLib_->IsLoaded()) {
    return false;
  }
  return true;
}
bool GloryWindowSystem::WaylandAPI::LoadWaylandEGLSymbol() {
  if (!eglLib_->IsLoaded()) {
    return false;
  }

  egl->Create =
      eglLib_->GetLibrarySymbol<wl_egl_window_create_t>("wl_egl_window_create")
          .GetValue();
  egl->Destroy =
      eglLib_
          ->GetLibrarySymbol<wl_egl_window_destroy_t>("wl_egl_window_destroy")
          .GetValue();
  egl->Resize =
      eglLib_->GetLibrarySymbol<wl_egl_window_resize_t>("wl_egl_window_resize")
          .GetValue();

  return egl->Create && egl->Destroy && egl->Resize;
}
bool GloryWindowSystem::WaylandAPI::LoadXkbCommonLib() {
  xkbLib_ = std::make_unique<LibraryLoader>("libxkbcommon.so.0");
  if (!xkbLib_->IsLoaded()) {
    return false;
  }

  return true;
}
bool GloryWindowSystem::WaylandAPI::LoadXkbCommonSymbol() {
  if (!xkbLib_->IsLoaded()) {
    return false;
  }

  xkb->context_new =
      xkbLib_->GetLibrarySymbol<xkb_context_new_t>("xkb_context_new")
          .GetValue();
  xkb->context_unref =
      xkbLib_->GetLibrarySymbol<xkb_context_unref_t>("xkb_context_unref")
          .GetValue();
  xkb->keymap_new_from_string =
      xkbLib_
          ->GetLibrarySymbol<xkb_keymap_new_from_string_t>(
              "xkb_keymap_new_from_string")
          .GetValue();
  xkb->keymap_unref =
      xkbLib_->GetLibrarySymbol<xkb_keymap_unref_t>("xkb_keymap_unref")
          .GetValue();
  xkb->keymap_mod_get_index =
      xkbLib_
          ->GetLibrarySymbol<xkb_keymap_mod_get_index_t>(
              "xkb_keymap_mod_get_index")
          .GetValue();
  xkb->keymap_key_repeats =
      xkbLib_
          ->GetLibrarySymbol<xkb_keymap_key_repeats_t>("xkb_keymap_key_repeats")
          .GetValue();
  xkb->keymap_key_get_syms_by_level =
      xkbLib_
          ->GetLibrarySymbol<xkb_keymap_key_get_syms_by_level_t>(
              "xkb_keymap_key_get_syms_by_level")
          .GetValue();
  xkb->state_new =
      xkbLib_->GetLibrarySymbol<xkb_state_new_t>("xkb_state_new").GetValue();
  xkb->state_unref =
      xkbLib_->GetLibrarySymbol<xkb_state_unref_t>("xkb_state_unref")
          .GetValue();
  xkb->state_key_get_syms =
      xkbLib_
          ->GetLibrarySymbol<xkb_state_key_get_syms_t>("xkb_state_key_get_syms")
          .GetValue();
  xkb->state_update_mask =
      xkbLib_
          ->GetLibrarySymbol<xkb_state_update_mask_t>("xkb_state_update_mask")
          .GetValue();
  xkb->state_key_get_layout =
      xkbLib_
          ->GetLibrarySymbol<xkb_state_key_get_layout_t>(
              "xkb_state_key_get_layout")
          .GetValue();
  xkb->state_mod_index_is_active =
      xkbLib_
          ->GetLibrarySymbol<xkb_state_mod_index_is_active_t>(
              "xkb_state_mod_index_is_active")
          .GetValue();
  xkb->keysym_to_utf32 =
      xkbLib_->GetLibrarySymbol<xkb_keysym_to_utf32_t>("xkb_keysym_to_utf32")
          .GetValue();
  xkb->keysym_to_utf8 =
      xkbLib_->GetLibrarySymbol<xkb_keysym_to_utf8_t>("xkb_keysym_to_utf8")
          .GetValue();

  return xkb->context_new && xkb->context_unref &&
         xkb->keymap_new_from_string && xkb->keymap_unref &&
         xkb->keymap_mod_get_index && xkb->keymap_key_repeats &&
         xkb->keymap_key_get_syms_by_level && xkb->state_new &&
         xkb->state_unref && xkb->state_key_get_syms &&
         xkb->state_update_mask && xkb->state_key_get_layout &&
         xkb->state_mod_index_is_active && xkb->keysym_to_utf32 &&
         xkb->keysym_to_utf8;
}

bool GloryWindowSystem::WaylandAPI::LoadDecorLib() {
  libdecorLib_ = std::make_unique<LibraryLoader>("libdecor-0.so.0", false);
  if (!libdecorLib_->IsLoaded()) {

    return false;
  }
  return true;
}

bool GloryWindowSystem::WaylandAPI::LoadDecorLibSymbol() {

  if (!libdecorLib_->IsLoaded()) {
    return true; // Optional library
  }

  libdecor->new_context =
      libdecorLib_->GetLibrarySymbol<libdecor_new_t>("libdecor_new").GetValue();
  libdecor->unref =
      libdecorLib_->GetLibrarySymbol<libdecor_unref_t>("libdecor_unref")
          .GetValue();
  libdecor->get_fd =
      libdecorLib_->GetLibrarySymbol<libdecor_get_fd_t>("libdecor_get_fd")
          .GetValue();
  libdecor->Dispatch =
      libdecorLib_->GetLibrarySymbol<libdecor_dispatch_t>("libdecor_dispatch")
          .GetValue();
  libdecor->decorate =
      libdecorLib_->GetLibrarySymbol<libdecor_decorate_t>("libdecor_decorate")
          .GetValue();
  libdecor->frame_unref =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_unref_t>("libdecor_frame_unref")
          .GetValue();
  libdecor->frame_set_title =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_set_title_t>(
              "libdecor_frame_set_title")
          .GetValue();
  libdecor->frame_set_min_content_size =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_set_min_content_size_t>(
              "libdecor_frame_set_min_content_size")
          .GetValue();
  libdecor->frame_set_max_content_size =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_set_max_content_size_t>(
              "libdecor_frame_set_max_content_size")
          .GetValue();
  libdecor->frame_move =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_move_t>("libdecor_frame_move")
          .GetValue();
  libdecor->frame_commit =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_commit_t>("libdecor_frame_commit")
          .GetValue();
  libdecor->frame_set_minimized =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_set_minimized_t>(
              "libdecor_frame_set_minimized")
          .GetValue();
  libdecor->frame_set_maximized =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_set_maximized_t>(
              "libdecor_frame_set_maximized")
          .GetValue();
  libdecor->frame_unset_maximized =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_unset_maximized_t>(
              "libdecor_frame_unset_maximized")
          .GetValue();
  libdecor->frame_set_fullscreen =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_set_fullscreen_t>(
              "libdecor_frame_set_fullscreen")
          .GetValue();
  libdecor->frame_unset_fullscreen =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_unset_fullscreen_t>(
              "libdecor_frame_unset_fullscreen")
          .GetValue();
  libdecor->frame_is_floating =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_is_floating_t>(
              "libdecor_frame_is_floating")
          .GetValue();
  libdecor->frame_map =
      libdecorLib_->GetLibrarySymbol<libdecor_frame_map_t>("libdecor_frame_map")
          .GetValue();
  libdecor->frame_get_xdg_surface =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_get_xdg_surface_t>(
              "libdecor_frame_get_xdg_surface")
          .GetValue();
  libdecor->frame_get_xdg_toplevel =
      libdecorLib_
          ->GetLibrarySymbol<libdecor_frame_get_xdg_toplevel_t>(
              "libdecor_frame_get_xdg_toplevel")
          .GetValue();

  // Validate all libdecor functions loaded successfully
  bool allLoaded =
      libdecor->new_context && libdecor->unref && libdecor->get_fd &&
      libdecor->Dispatch && libdecor->decorate && libdecor->frame_unref &&
      libdecor->frame_set_title && libdecor->frame_set_min_content_size &&
      libdecor->frame_set_max_content_size && libdecor->frame_move &&
      libdecor->frame_commit && libdecor->frame_set_minimized &&
      libdecor->frame_set_maximized && libdecor->frame_unset_maximized &&
      libdecor->frame_set_fullscreen && libdecor->frame_unset_fullscreen &&
      libdecor->frame_is_floating && libdecor->frame_map &&
      libdecor->frame_get_xdg_surface && libdecor->frame_get_xdg_toplevel;

  if (!allLoaded) {
    // Clear all function pointers on partial failure
    libdecor.reset();
  }

  return true; // Still return true since libdecor is optional
}
