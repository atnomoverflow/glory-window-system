#include "GloryWindowSystem/Platform/Wayland/WaylandMonitor.hpp"
#include "GloryWindowSystem/DataStrucure.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandContext.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandObjects.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include "GloryWindowSystem/Window.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

// Static member definitions
GloryWindowSystem::MonitorNode<GloryWindowSystem::Monitor>
    GloryWindowSystem::WaylandMonitor::monitors_;

GloryWindowSystem::WindowNode<std::shared_ptr<GloryWindowSystem::WaylandWindow>>
    *GloryWindowSystem::WaylandMonitor::windowNode_ = nullptr;
GloryWindowSystem::WaylandMonitor::MonitorCallback
    GloryWindowSystem::WaylandMonitor::monitorCallback_ = nullptr;
bool GloryWindowSystem::WaylandMonitor::initialized_ = false;
GloryWindowSystem::Monitor **GloryWindowSystem::WaylandMonitor::monitorArray_ =
    nullptr;
int GloryWindowSystem::WaylandMonitor::monitorArraySize_ = 0;

// Output listener (GLFW-style)
const wl_output_listener GloryWindowSystem::WaylandMonitor::outputListener_ = {
    OutputHandleGeometry, OutputHandleMode, OutputHandleDone,
    OutputHandleScale,    OutputHandleName, OutputHandleDescription,
};

void GloryWindowSystem::WaylandMonitor::Initialize(
    GloryWindowSystem::WindowNode<
        std::shared_ptr<GloryWindowSystem::WaylandWindow>> *windowNode) {
  if (initialized_)
    return;

  windowNode_ = windowNode;
  initialized_ = true;
}

void GloryWindowSystem::WaylandMonitor::Terminate() {
  // Free all monitors
  auto current = monitors_.GetHead();
  while (current) {
    Monitor *monitor = current->GetValue();
    auto next = current->GetNext();
    FreeMonitor(monitor);
    current = next;
  }
  monitors_.Clear();

  // Free cached array
  if (monitorArray_) {
    free(monitorArray_);
    monitorArray_ = nullptr;
    monitorArraySize_ = 0;
  }

  windowNode_ = nullptr;
  initialized_ = false;
}

void GloryWindowSystem::WaylandMonitor::SetMonitorCallback(
    MonitorCallback callback) {
  monitorCallback_ = callback;
}

// GLFW-style AddOutput function
void GloryWindowSystem::WaylandMonitor::AddOutput(uint32_t name,
                                                  uint32_t version) {
  auto context = WaylandContext::GetInstance();
  if (!context || !context->IsInitialized()) {
    // Handle error
    return;
  }

  // Get needed components
  auto globalState = context->GetGlobalState();
  if (version < 2) {
    // Log error: "Wayland: Unsupported output interface version"
    return;
  }
  // Limit version to what we support
  version =
      std::min(version, static_cast<uint32_t>(4)); // Assuming version 4 support

  wl_output *output = static_cast<wl_output *>(wl_registry_bind(
      globalState->GetRegistry(), name, &wl_output_interface, version));

  if (!output)
    return;

  // Allocate monitor (name will be set in geometry handler)
  GloryWindowSystem::Monitor *monitor = AllocMonitor("", 0, 0);
  monitor->wl->output.reset(output);
  monitor->wl->name = name;
  monitor->wl->scale = 1;

  // Set up listener
  wl_output_add_listener(output, &outputListener_, monitor);
}

void GloryWindowSystem::WaylandMonitor::RemoveOutput(uint32_t name) {
  // Find monitor with this name in linked list
  auto current = monitors_.GetHead();
  while (current) {
    if (current->GetValue() && current->GetValue()->wl &&
        current->GetValue()->wl->name == name) {
      Monitor *monitor = current->GetValue();
      InputMonitor(monitor, DISCONNECTED, 0);
      break;
    }
    current = current->GetNext();
  }
}

GloryWindowSystem::Monitor **
GloryWindowSystem::WaylandMonitor::GetMonitors(int *count) {
  UpdateMonitorArray();
  if (count)
    *count = monitorArraySize_;
  return monitorArray_;
}

GloryWindowSystem::Monitor *
GloryWindowSystem::WaylandMonitor::GetPrimaryMonitor() {
  auto head = monitors_.GetHead();
  return head ? head->GetValue() : nullptr;
}

void GloryWindowSystem::WaylandMonitor::GetMonitorPos(Monitor *monitor,
                                                      int *xpos, int *ypos) {
  if (!monitor || !monitor->wl)
    return;

  if (xpos)
    *xpos = monitor->wl->x;
  if (ypos)
    *ypos = monitor->wl->y;
}

void GloryWindowSystem::WaylandMonitor::GetMonitorContentScale(Monitor *monitor,
                                                               float *xscale,
                                                               float *yscale) {
  if (!monitor || !monitor->wl)
    return;

  if (xscale)
    *xscale = static_cast<float>(monitor->wl->scale);
  if (yscale)
    *yscale = static_cast<float>(monitor->wl->scale);
}

void GloryWindowSystem::WaylandMonitor::GetMonitorWorkarea(Monitor *monitor,
                                                           int *xpos, int *ypos,
                                                           int *width,
                                                           int *height) {
  if (!monitor || !monitor->wl)
    return;

  if (xpos)
    *xpos = monitor->wl->x;
  if (ypos)
    *ypos = monitor->wl->y;

  if (!monitor->videoModes.empty()) {
    const auto &mode = monitor->videoModes[monitor->wl->currentMode];
    if (width)
      *width = mode.width;
    if (height)
      *height = mode.height;
  }
}

GloryWindowSystem::VideoMode *
GloryWindowSystem::WaylandMonitor::GetVideoModes(Monitor *monitor, int *count) {
  if (!monitor) {
    if (count)
      *count = 0;
    return nullptr;
  }

  if (count)
    *count = static_cast<int>(monitor->videoModes.size());
  return monitor->videoModes.empty() ? nullptr : monitor->videoModes.data();
}

const GloryWindowSystem::VideoMode *
GloryWindowSystem::WaylandMonitor::GetVideoMode(Monitor *monitor) {
  if (!monitor || monitor->videoModes.empty())
    return nullptr;

  return &monitor->videoModes[monitor->wl->currentMode];
}

wl_output *
GloryWindowSystem::WaylandMonitor::GetWaylandMonitor(Monitor *monitor) {
  if (!monitor || !monitor->wl)
    return nullptr;
  return monitor->wl->output.get();
}

// Helper functions
GloryWindowSystem::Monitor *
GloryWindowSystem::WaylandMonitor::AllocMonitor(const char *name, int widthMM,
                                                int heightMM) {
  Monitor *monitor = new Monitor();
  monitor->name = name ? std::string(name) : "";
  monitor->widthMM = widthMM;
  monitor->heightMM = heightMM;
  monitor->wl = std::make_unique<PlatformMonitor>();
  monitor->wl->output.reset();
  monitor->wl->name = 0;
  monitor->wl->x = 0;
  monitor->wl->y = 0;
  monitor->wl->scale = 1;
  monitor->wl->currentMode = 0;

  return monitor;
}

void GloryWindowSystem::WaylandMonitor::FreeMonitor(Monitor *monitor) {
  if (!monitor)
    return;

  if (monitor->wl && monitor->wl->output.get()) {
    monitor->wl->output.reset();
  }

  delete monitor;
}

void GloryWindowSystem::WaylandMonitor::UpdateMonitorArray() {
  // Count monitors in linked list
  size_t count = monitors_.Size();

  // Reallocate array if size changed
  if (static_cast<int>(count) != monitorArraySize_) {
    if (monitorArray_) {
      free(monitorArray_);
    }

    monitorArraySize_ = static_cast<int>(count);
    if (count > 0) {
      monitorArray_ =
          static_cast<Monitor **>(malloc(count * sizeof(Monitor *)));
    } else {
      monitorArray_ = nullptr;
    }
  }

  // Fill array from linked list
  if (monitorArray_ && count > 0) {
    int index = 0;
    auto current = monitors_.GetHead();
    while (current && index < monitorArraySize_) {
      monitorArray_[index++] = current->GetValue();
      current = current->GetNext();
    }
  }
}

// GLFW-style InputMonitor function
void GloryWindowSystem::WaylandMonitor::InputMonitor(Monitor *monitor,
                                                     int action,
                                                     int placement) {
  if (!monitor)
    return;

  if (action == CONNECTED) {
    if (placement == 0) { // INSERT_FIRST
      monitors_.PushFront(monitor);
    } else { // INSERT_LAST
      monitors_.PushBack(monitor);
    }
  } else if (action == DISCONNECTED) {
    // Handle windows on this monitor
    if (windowNode_) {
      for (auto window : *windowNode_) {
        if (!window)
          continue;

        if (window->GetMonitor() == monitor) {
          uint32_t width, height;
          int32_t xoff, yoff;
          window->GetSize(&width, &height);
          window->SetMonitor(nullptr, 0, 0, width, height, 0);
          window->GetFrameSize(&xoff, &yoff, nullptr, nullptr);
          window->SetPosition(xoff, yoff);
        }
      }
    }

    monitors_.Delete(monitor);
  }

  // TODO: fire event for monitor

  if (action == DISCONNECTED && monitor) {
    FreeMonitor(monitor);
  }
}

// Wayland event handlers (GLFW-style)
void GloryWindowSystem::WaylandMonitor::OutputHandleGeometry(
    void *userData, struct wl_output *output, int32_t x, int32_t y,
    int32_t physicalWidth, int32_t physicalHeight, int32_t subpixel,
    const char *make, const char *model, int32_t transform) {
  Monitor *monitor = static_cast<Monitor *>(userData);
  if (!monitor || !monitor->wl)
    return;

  monitor->wl->x = x;
  monitor->wl->y = y;
  monitor->widthMM = physicalWidth;
  monitor->heightMM = physicalHeight;

  if (monitor->name.empty()) {
    char name[256];
    snprintf(name, sizeof(name), "%s %s", make, model);
    monitor->name = name;
  }
}

void GloryWindowSystem::WaylandMonitor::OutputHandleMode(
    void *userData, struct wl_output *output, uint32_t flags, int32_t width,
    int32_t height, int32_t refresh) {
  Monitor *monitor = static_cast<Monitor *>(userData);
  if (!monitor || !monitor->wl)
    return;

  VideoMode mode;
  mode.width = width;
  mode.height = height;
  mode.redBits = 8;
  mode.greenBits = 8;
  mode.blueBits = 8;
  mode.refreshRate = static_cast<int>(std::round(refresh / 1000.0));

  monitor->videoModes.push_back(mode);

  if (flags & WL_OUTPUT_MODE_CURRENT) {
    monitor->wl->currentMode = monitor->videoModes.size() - 1;
  }
}

void GloryWindowSystem::WaylandMonitor::OutputHandleDone(
    void *userData, struct wl_output *output) {
  Monitor *monitor = static_cast<Monitor *>(userData);
  if (!monitor || !monitor->wl)
    return;

  // Calculate DPI if not provided
  if (monitor->widthMM <= 0 || monitor->heightMM <= 0) {
    if (!monitor->videoModes.empty()) {
      const auto &mode = monitor->videoModes[monitor->wl->currentMode];
      monitor->widthMM = static_cast<int>(mode.width * 25.4f / 96.0f);
      monitor->heightMM = static_cast<int>(mode.height * 25.4f / 96.0f);
    }
  }

  // Check if this monitor is already in our list
  for (auto current : monitors_) {
    if (current == monitor) {
      return; // Already added
    }
  }

  // This is a new monitor - add it
  InputMonitor(monitor, CONNECTED, 1); // 1 = INSERT_LAST
}

void GloryWindowSystem::WaylandMonitor::OutputHandleScale(
    void *userData, struct wl_output *output, int32_t factor) {
  Monitor *monitor = static_cast<Monitor *>(userData);
  if (!monitor || !monitor->wl)
    return;

  monitor->wl->scale = factor;

  // Update buffer scale for windows on this monitor
  if (windowNode_)
    return;

  // Update scale for all windows based on their outputs
  for (auto window : *windowNode_) {
    if (window) {
      auto it =
          std::find_if(window->m_windowState->monitorsScale.begin(),
                       window->m_windowState->monitorsScale.end(),
                       [monitor](const WaylandMonitorScale *m) {
                         return m->output.get() == monitor->wl->output.get();
                       });
      if (it != window->m_windowState->monitorsScale.end()) {
        (*it)->scale = factor;
        window->UpdateBufferScaleFromMonitors();
        break;
      }
    }
  }
}

void GloryWindowSystem::WaylandMonitor::OutputHandleName(
    void *userData, struct wl_output *output, const char *name) {
  Monitor *monitor = static_cast<Monitor *>(userData);
  if (!monitor || !name)
    return;

  monitor->name = name;
}

void GloryWindowSystem::WaylandMonitor::OutputHandleDescription(
    void *userData, struct wl_output *output, const char *description) {
  // Currently unused, but could store description if needed
}
