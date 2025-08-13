#pragma once
#include "GloryWindowSystem/helper.hpp"

#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include <GloryWindowSystem/DataStrucure.hpp>
#include <GloryWindowSystem/Platform/Wayland/WaylandObjects.hpp>
#include <GloryWindowSystem/Window.hpp>
namespace GloryWindowSystem {

class WaylandMonitor {
public:
  // Monitor callback type (GLFW-style)
  using MonitorCallback = void (*)(Monitor *monitor, int action);

  // Monitor actions
  enum { CONNECTED = 0x00040001, DISCONNECTED = 0x00040002 };

  // Initialize the monitor system with window node reference
  static void
  Initialize(WindowNode<std::shared_ptr<WaylandWindow>> *windowNode);
  void Terminate();

  // Set monitor callback
  void SetMonitorCallback(MonitorCallback callback);

  // GLFW-style internal API
  static void AddOutput(uint32_t name, uint32_t version);
  static void RemoveOutput(uint32_t name);

  // Monitor management
  Monitor **GetMonitors(int *count);
  Monitor *GetPrimaryMonitor();

  // Monitor queries
  void GetMonitorPos(Monitor *monitor, int *xpos, int *ypos);
  void GetMonitorContentScale(Monitor *monitor, float *xscale, float *yscale);
  void GetMonitorWorkarea(Monitor *monitor, int *xpos, int *ypos, int *width,
                          int *height);
  VideoMode *GetVideoModes(Monitor *monitor, int *count);
  const VideoMode *GetVideoMode(Monitor *monitor);

  // Native API
  wl_output *GetWaylandMonitor(Monitor *monitor);

private:
  static MonitorNode<Monitor> monitors_;
  static MonitorCallback monitorCallback_;
  static WindowNode<std::shared_ptr<WaylandWindow>> *windowNode_;
  static bool initialized_;
  static Monitor **monitorArray_; // Cache for GetMonitors()
  static int monitorArraySize_;
  // Helper functions
  static void UpdateMonitorArray();
  static Monitor *AllocMonitor(const char *name, int widthMM, int heightMM);
  static void FreeMonitor(Monitor *monitor);
  static void InputMonitor(Monitor *monitor, int action, int placement);

  // Wayland event handlers
  static void OutputHandleGeometry(void *userData, struct wl_output *output,
                                   int32_t x, int32_t y, int32_t physicalWidth,
                                   int32_t physicalHeight, int32_t subpixel,
                                   const char *make, const char *model,
                                   int32_t transform);
  static void OutputHandleMode(void *userData, struct wl_output *output,
                               uint32_t flags, int32_t width, int32_t height,
                               int32_t refresh);
  static void OutputHandleDone(void *userData, struct wl_output *output);
  static void OutputHandleScale(void *userData, struct wl_output *output,
                                int32_t factor);
  static void OutputHandleName(void *userData, struct wl_output *output,
                               const char *name);
  static void OutputHandleDescription(void *userData, struct wl_output *output,
                                      const char *description);

  static const wl_output_listener outputListener_;
};
} // namespace GloryWindowSystem