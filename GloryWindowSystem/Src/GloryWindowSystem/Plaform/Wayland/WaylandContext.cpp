#include "GloryWindowSystem/Platform/Wayland/WaylandContext.hpp"
#include <algorithm>
#include <array>
#include <iostream>

// Static member definitions
std::shared_ptr<GloryWindowSystem::WaylandContext>
    GloryWindowSystem::WaylandContext::instance_ = nullptr;
std::mutex GloryWindowSystem::WaylandContext::instanceMutex_;

std::shared_ptr<GloryWindowSystem::WaylandContext>
GloryWindowSystem::WaylandContext::GetInstance() {
  std::lock_guard<std::mutex> lock(instanceMutex_);
  if (!instance_) {
    // Use shared_ptr constructor with private constructor access
    instance_ = std::shared_ptr<WaylandContext>(new WaylandContext());
  }
  return instance_;
}

GloryWindowSystem::WaylandContext::WaylandContext()
    : state_(InitializationState::Uninitialized), windowNode_(nullptr),
      eventsEnabled_(false), apiInitialized_(false),
      globalStateInitialized_(false), monitorsInitialized_(false) {

  std::cout << "GloryWindowSystem::WaylandContext::WaylandContext() - Created "
               "context instance"
            << std::endl;
}

GloryWindowSystem::WaylandContext::~WaylandContext() {
  std::cout << "GloryWindowSystem::WaylandContext::~WaylandContext() - "
               "Destroying context"
            << std::endl;
  Terminate();
}

bool GloryWindowSystem::WaylandContext::Initialize(
    WindowNode<std::shared_ptr<WaylandWindow>> &windowNode) {
  // std::lock_guard<std::mutex> lock(stateMutex_);
  if (state_ == InitializationState::Initialized) {
    std::cout << "WaylandContext already initialized" << std::endl;
    return true;
  }

  if (state_ == InitializationState::Initializing) {
    std::cout << "WaylandContext initialization already in progress"
              << std::endl;
    return false;
  }

  std::cout << "GloryWindowSystem::WaylandContext::Initialize() - Starting "
               "initialization"
            << std::endl;
  state_ = InitializationState::Initializing;
  windowNode_ = &windowNode;

  try {
    // Step 1: Initialize Wayland API
    if (!InitializeAPI()) {
      lastError_ = "Failed to initialize Wayland API";
      state_ = InitializationState::Failed;
      return false;
    }
    // Step 2: Initialize global state
    if (!InitializeGlobalState()) {
      lastError_ = "Failed to initialize Wayland global state";
      state_ = InitializationState::Failed;
      return false;
    }

    // Step 3: Initialize monitors
    if (!InitializeMonitors(windowNode)) {
      lastError_ = "Failed to initialize monitor system";
      state_ = InitializationState::Failed;
      return false;
    }

    eventsEnabled_ = true;
    state_ = InitializationState::Initialized;

    std::cout << "GloryWindowSystem::WaylandContext::Initialize() - "
                 "Successfully initialized"
              << std::endl;
    return true;

  } catch (const std::exception &e) {
    lastError_ = std::string("Exception during initialization: ") + e.what();
    state_ = InitializationState::Failed;
    CleanupResources();
    return false;
  } catch (...) {
    lastError_ = "Unknown exception during initialization";
    state_ = InitializationState::Failed;
    CleanupResources();
    return false;
  }
}

bool GloryWindowSystem::WaylandContext::InitializeAPI() {
  //  std::lock_guard<std::mutex> lock(stateMutex_);

  std::cout << "GloryWindowSystem::WaylandContext::InitializeAPI() - Loading "
               "Wayland API"
            << std::endl;

  waylandAPI_ = GloryWindowSystem::WaylandAPI::GetInstance();
  if (!waylandAPI_) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Failed to get Wayland API instance",
              "Could not create GloryWindowSystem::WaylandAPI singleton");
    return false;
  }

  if (!waylandAPI_->Init()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Failed to initialize Wayland API",
              "Dynamic loading of Wayland libraries failed");
    waylandAPI_.reset();
    return false;
  }

  apiInitialized_ = true;
  std::cout << "GloryWindowSystem::WaylandContext::InitializeAPI() - API "
               "initialized successfully"
            << std::endl;
  return true;
}

bool GloryWindowSystem::WaylandContext::InitializeGlobalState() {
  std::cout << "GloryWindowSystem::WaylandContext::InitializeGlobalState() - "
               "Connecting to Wayland display"
            << std::endl;

  globalState_ = WaylandGlobalState::GetInstance();
  if (!globalState_) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Failed to get global state instance",
              "Could not create WaylandGlobalState singleton");
    return false;
  }

  // Check if already initialized
  if (globalState_->IsInitialized()) {
    std::cout << "Global state already initialized" << std::endl;
    globalStateInitialized_ = true;
    return true;
  }

  // Initialize global state
  if (!globalState_->Initialize()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Failed to initialize Wayland global state",
              "Could not connect to Wayland display or bind globals");
    globalState_.reset();
    return false;
  }

  // Connect to Wayland API
  if (!WaylandGlobalState::ConnectToWaylandAPI()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Failed to connect to Wayland API",
              "Could not establish connection between global state and API");
    return false;
  }

  // Initialize Wayland subsystem
  if (!WaylandGlobalState::InitializeWayland()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Failed to initialize Wayland subsystem",
              "Wayland initialization sequence failed");
    return false;
  }

  globalStateInitialized_ = true;
  std::cout << "GloryWindowSystem::WaylandContext::InitializeGlobalState() - "
               "Global state initialized successfully"
            << std::endl;
  return true;
}

bool GloryWindowSystem::WaylandContext::InitializeMonitors(
    WindowNode<std::shared_ptr<WaylandWindow>> &windowNode) {
  std::cout << "GloryWindowSystem::WaylandContext::InitializeMonitors() - "
               "Setting up monitor system"
            << std::endl;

  try {
    // Initialize the monitor system
    WaylandMonitor::Initialize(&windowNode);

    // Create monitor manager instance
    monitorManager_ = std::make_unique<WaylandMonitor>();

    monitorsInitialized_ = true;
    std::cout << "GloryWindowSystem::WaylandContext::InitializeMonitors() - "
                 "Monitor system initialized successfully"
              << std::endl;
    return true;

  } catch (const std::exception &e) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Exception during monitor initialization", e.what());
    return false;
  } catch (...) {
    GWS_ERROR(GWSErrorCode::InitializationFailed,
              "Unknown exception during monitor initialization",
              "An unknown error occurred in monitor setup");
    return false;
  }
}

void GloryWindowSystem::WaylandContext::Terminate() {
  std::lock_guard<std::mutex> lock(stateMutex_);

  if (state_ == InitializationState::Terminated ||
      state_ == InitializationState::Uninitialized) {
    return;
  }

  std::cout
      << "GloryWindowSystem::WaylandContext::Terminate() - Starting cleanup"
      << std::endl;
  state_ = InitializationState::Terminated;

  CleanupResources();

  std::cout
      << "GloryWindowSystem::WaylandContext::Terminate() - Cleanup completed"
      << std::endl;
}

void GloryWindowSystem::WaylandContext::CleanupResources() {
  eventsEnabled_ = false;

  // Cleanup windows first
  {
    std::lock_guard<std::mutex> windowLock(windowsMutex_);
    activeWindows_.clear();
  }

  // Cleanup monitors
  if (monitorsInitialized_ && monitorManager_) {
    monitorManager_->Terminate();
    monitorManager_.reset();
    monitorsInitialized_ = false;
  }

  // Cleanup global state
  if (globalStateInitialized_ && globalState_) {
    globalState_->Cleanup();
    globalState_.reset();
    globalStateInitialized_ = false;
  }

  // Cleanup API
  if (apiInitialized_ && waylandAPI_) {
    waylandAPI_->Clean();
    waylandAPI_.reset();
    apiInitialized_ = false;
  }

  windowNode_ = nullptr;
}

bool GloryWindowSystem::WaylandContext::IsInitialized() const {
  std::lock_guard<std::mutex> lock(stateMutex_);
  return state_ == InitializationState::Initialized;
}

GloryWindowSystem::WaylandContext::InitializationState
GloryWindowSystem::WaylandContext::GetState() const {
  std::lock_guard<std::mutex> lock(stateMutex_);
  return state_;
}

std::shared_ptr<GloryWindowSystem::WaylandWindow>
GloryWindowSystem::WaylandContext::CreateWindow(
    const std::string &title, const WindowConfig &config,
    const FramebufferConfig &fbConfig, const ContextConfig &contextConfig) {

  if (!IsInitialized()) {
    GWS_ERROR(GWSErrorCode::InitializationFailed, "Context not initialized",
              "WaylandContext must be initialized before creating windows");
    return nullptr;
  }

  try {
    auto window =
        std::make_shared<WaylandWindow>(title, config, fbConfig, contextConfig);
    if (window) {
      RegisterWindow(window);
      std::cout << "GloryWindowSystem::WaylandContext::CreateWindow() - "
                   "Created window: "
                << title << std::endl;
    }
    return window;

  } catch (const std::exception &e) {
    GWS_ERROR(GWSErrorCode::WindowCreationFailed,
              "Exception during window creation", e.what());
    return nullptr;
  } catch (...) {
    GWS_ERROR(GWSErrorCode::WindowCreationFailed,
              "Unknown exception during window creation",
              "Failed to create Wayland window");
    return nullptr;
  }
}

void GloryWindowSystem::WaylandContext::RegisterWindow(
    std::shared_ptr<WaylandWindow> window) {
  std::lock_guard<std::mutex> lock(windowsMutex_);
  activeWindows_.push_back(window);

  // Clean up expired weak_ptrs
  activeWindows_.erase(
      std::remove_if(
          activeWindows_.begin(), activeWindows_.end(),
          [](const std::weak_ptr<WaylandWindow> &wp) { return wp.expired(); }),
      activeWindows_.end());

  if (windowNode_) {
    windowNode_->PushFront(window);
  }
}

void GloryWindowSystem::WaylandContext::UnregisterWindow(
    std::shared_ptr<WaylandWindow> window) {
  std::lock_guard<std::mutex> lock(windowsMutex_);

  activeWindows_.erase(
      std::remove_if(activeWindows_.begin(), activeWindows_.end(),
                     [&window](const std::weak_ptr<WaylandWindow> &wp) {
                       auto sp = wp.lock();
                       return !sp || sp == window;
                     }),
      activeWindows_.end());

  if (windowNode_) {
    windowNode_->Delete(window);
  }
}

std::shared_ptr<GloryWindowSystem::WaylandAPI>
GloryWindowSystem::WaylandContext::GetAPI() const {
  return waylandAPI_;
}

std::shared_ptr<GloryWindowSystem::WaylandGlobalState>
GloryWindowSystem::WaylandContext::GetGlobalState() const {
  return globalState_;
}

GloryWindowSystem::WaylandMonitor *
GloryWindowSystem::WaylandContext::GetMonitorManager() const {
  return monitorManager_.get();
}

// Monitor** GloryWindowSystem::WaylandContext::GetMonitors(int* count) {
//     if (!monitorManager_) {
//         if (count) *count = 0;
//         return nullptr;
//     }
//     return monitorManager_->GetMonitors(count);
// }

// Monitor* GloryWindowSystem::WaylandContext::GetPrimaryMonitor() {
//     if (!monitorManager_) {
//         return nullptr;
//     }
//     return monitorManager_->GetPrimaryMonitor();
// }

// bool GloryWindowSystem::WaylandContext::PollEvents() {
//     if (!IsInitialized() || !eventsEnabled_) {
//         return false;
//     }

//     std::lock_guard<std::mutex> lock(eventMutex_);

//     try {
//         if (globalState_ && globalState_->GetDisplay()) {
//             auto* display = globalState_->GetDisplay();
//             auto api = GetAPI();

//             if (api && api->display) {
//                 // Dispatch pending events
//                 api->display->dispatch_pending(display);

//                 // Flush outgoing requests
//                 api->display->flush(display);

//                 return true;
//             }
//         }
//         return false;

//     } catch (...) {
//         return false;
//     }
// }

// bool GloryWindowSystem::WaylandContext::WaitEvents(int timeout_ms) {
//     if (!IsInitialized() || !eventsEnabled_) {
//         return false;
//     }

//     std::lock_guard<std::mutex> lock(eventMutex_);

//     try {
//         if (globalState_ && globalState_->GetDisplay()) {
//             auto* display = globalState_->GetDisplay();
//             auto api = GetAPI();

//             if (api && api->display) {
//                 // Prepare to read events
//                 if (api->display->PrepareRead(display) != 0) {
//                     // Events are available, dispatch them
//                     api->display->dispatch_pending(display);
//                     return true;
//                 }

//                 // Wait for events with timeout
//                 int fd = api->display->get_fd(display);
//                 struct pollfd pfd = { fd, POLLIN, 0 };

//                 int result = poll(&pfd, 1, timeout_ms);

//                 if (result > 0) {
//                     // Read events and dispatch
//                     api->display->read_events(display);
//                     api->display->dispatch_pending(display);
//                     return true;
//                 } else {
//                     // Timeout or error, cancel read
//                     api->display->cancel_read(display);
//                     return false;
//                 }
//             }
//         }
//         return false;

//     } catch (...) {
//         return false;
//     }
// }

size_t GloryWindowSystem::WaylandContext::GetWindowCount() const {
  std::lock_guard<std::mutex> lock(windowsMutex_);

  // Count non-expired windows
  size_t count = 0;
  for (const auto &wp : activeWindows_) {
    if (!wp.expired()) {
      ++count;
    }
  }
  return count;
}

// void
// GloryWindowSystem::WaylandContext::SetMonitorCallback(WaylandMonitor::MonitorCallback
// callback) {
//     if (monitorManager_) {
//         monitorManager_->SetMonitorCallback(callback);
//     }
// }

// WaylandContextGuard implementation
GloryWindowSystem::WaylandContextGuard::WaylandContextGuard(
    WindowNode<std::shared_ptr<WaylandWindow>> &windowNode)
    : initialized_(false) {

  context_ = GloryWindowSystem::WaylandContext::GetInstance();
  if (context_) {
    initialized_ = context_->Initialize(windowNode);
    if (!initialized_) {
      std::cerr << "WaylandContextGuard: Failed to initialize context"
                << std::endl;
    }
  } else {
    std::cerr << "WaylandContextGuard: Failed to get context instance"
              << std::endl;
  }
}

GloryWindowSystem::WaylandContextGuard::~WaylandContextGuard() {
  // Context cleanup is handled by the singleton's destructor
  // or explicit Terminate() calls
}

bool GloryWindowSystem::WaylandContextGuard::IsValid() const {
  return initialized_ && context_ && context_->IsInitialized();
}

std::shared_ptr<GloryWindowSystem::WaylandContext>
GloryWindowSystem::WaylandContextGuard::GetContext() const {
  return context_;
}

bool GloryWindowSystem::WaylandContext::PollEvents(int timeout_ms) {
  std::lock_guard<std::mutex> lock(eventMutex_);

  if (!IsInitialized() || !eventsEnabled_) {
    return false;
  }

  double timeout = timeout_ms < 0 ? -1.0 : timeout_ms / 1000.0;
  HandleEvents(&timeout);
  return true;
}

bool GloryWindowSystem::WaylandContext::WaitEvents(int timeout_ms) {
  std::lock_guard<std::mutex> lock(eventMutex_);

  if (!IsInitialized() || !eventsEnabled_) {
    return false;
  }

  double timeout = timeout_ms < 0 ? -1.0 : timeout_ms / 1000.0;
  HandleEvents(&timeout);
  return true;
}

void GloryWindowSystem::WaylandContext::HandleEvents(double *timeout) {
  auto api = waylandAPI_;
  auto globalState = globalState_;

  if (!api || !globalState || !globalState->GetDisplay()) {
    return;
  }

#if defined(GLFW_BUILD_LINUX_JOYSTICK)
  // Note: You'll need to adapt this for your joystick system
  // if (_glfw.joysticksInitialized)
  //     _glfwDetectJoystickConnectionLinux();
#endif

  bool event = false;
  enum { DISPLAY_FD, KEYREPEAT_FD, CURSOR_FD, LIBDECOR_FD };

  std::array<pollfd, 4> fds = {
      {{api->display->get_fd(globalState->GetDisplay()), POLLIN, 0},
       {globalState->GetKeyRepeatTimerFd(), POLLIN, 0},
       {globalState->GetCursorTimerFd(), POLLIN, 0},
       {-1, POLLIN, 0}}};
  // Set libdecor fd if available
  if (api->libdecor && globalState->GetLibDecorContext()) {
    fds[LIBDECOR_FD].fd =
        api->libdecor->get_fd(globalState->GetLibDecorContext());
  }

  while (!event) {
    while (api->display->PrepareRead(globalState->GetDisplay()) != 0) {
      if (api->display->dispatch_pending(globalState->GetDisplay()) > 0) {
        return;
      }
    }

    // Check if display connection is still valid
    if (!FlushDisplay()) {
      api->display->cancel_read(globalState->GetDisplay());

      // Close all windows on connection loss
      std::lock_guard<std::mutex> windowLock(windowsMutex_);
      for (auto &weakWindow : activeWindows_) {
        if (auto window = weakWindow.lock()) {
          // Trigger window close request
          window->SetShouldClose(true);
          // You might want to emit a window close event here
        }
      }
      return;
    }

    if (!PollPOSIX(fds, timeout)) {
      api->display->cancel_read(globalState->GetDisplay());
      return;
    }

    if (fds[DISPLAY_FD].revents & POLLIN) {
      api->display->read_events(globalState->GetDisplay());
      if (api->display->dispatch_pending(globalState->GetDisplay()) > 0) {
        event = true;
      }
    } else {
      api->display->cancel_read(globalState->GetDisplay());
    }

    // Handle key repeat timer
    if (fds[KEYREPEAT_FD].revents & POLLIN) {
      uint64_t repeats;
      if (read(globalState->GetKeyRepeatTimerFd(), &repeats, sizeof(repeats)) ==
          8) {
        // Get the key repeat state from global state
        auto keyRepeatState = globalState->GetKeyRepeatState();
        if (keyRepeatState.focusedWindow) {
          for (uint64_t i = 0; i < repeats; i++) {
            // Generate key press events - you'll need to implement these
            // keyRepeatState.focusedWindow->HandleKeyEvent(keyRepeatState.key,
            // keyRepeatState.scancode, GLFW_PRESS, keyRepeatState.mods);
            // keyRepeatState.focusedWindow->HandleTextInput(keyRepeatState.scancode);
          }
          event = true;
        }
      }
    }

    // Handle cursor animation timer
    if (fds[CURSOR_FD].revents & POLLIN) {
      uint64_t repeats;
      if (read(globalState->GetCursorTimerFd(), &repeats, sizeof(repeats)) ==
          8) {
        // Update cursor animation frame - you'll need to implement this
        // globalState->IncrementCursorImage(pointerFocus);
      }
    }

    // Handle libdecor events
    if (fds[LIBDECOR_FD].revents & POLLIN) {
      if (api->libdecor && globalState->GetLibDecorContext()) {
        if (api->libdecor->Dispatch(globalState->GetLibDecorContext(), 0) > 0) {
          event = true;
        }
      }
    }
  }
}

bool GloryWindowSystem::WaylandContext::FlushDisplay() {
  auto api = waylandAPI_;
  auto globalState = globalState_;

  if (!api || !globalState || !globalState->GetDisplay()) {
    return false;
  }

  while (api->display->flush(globalState->GetDisplay()) == -1) {
    if (errno != EAGAIN) {
      return false;
    }

    struct pollfd fd = {api->display->get_fd(globalState->GetDisplay()),
                        POLLOUT, 0};

    while (poll(&fd, 1, -1) == -1) {
      if (errno != EINTR && errno != EAGAIN) {
        return false;
      }
    }
  }

  return true;
}

bool GloryWindowSystem::WaylandContext::PollPOSIX(std::array<pollfd, 4> &fds,
                                                  double *timeout) {
  for (;;) {
    if (timeout) {
      // Get high-resolution timer base for accurate timeout tracking
      const auto base = std::chrono::steady_clock::now();

#if defined(__linux__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||      \
    defined(__CYGWIN__)
      // Use ppoll for better precision on supported platforms
      const time_t seconds = static_cast<time_t>(*timeout);
      const long nanoseconds = static_cast<long>((*timeout - seconds) * 1e9);
      const struct timespec ts = {seconds, nanoseconds};
      const int result = ppoll(fds.data(), fds.size(), &ts, NULL);
#elif defined(__NetBSD__)
      // NetBSD uses pollts instead of ppoll
      const time_t seconds = static_cast<time_t>(*timeout);
      const long nanoseconds = static_cast<long>((*timeout - seconds) * 1e9);
      const struct timespec ts = {seconds, nanoseconds};
      const int result = pollts(fds, nfds, &ts, NULL);
#else
      // Fallback to millisecond precision poll
      const int milliseconds = static_cast<int>(*timeout * 1e3);
      const int result = poll(fds, nfds, milliseconds);
#endif

      const int error = errno; // Save errno before it might be overwritten

      // Update timeout based on elapsed time
      const auto elapsed = std::chrono::steady_clock::now() - base;
      const double elapsed_seconds =
          std::chrono::duration<double>(elapsed).count();
      *timeout -= elapsed_seconds;

      if (result > 0) {
        return true; // Events are ready
      } else if (result == -1 && error != EINTR && error != EAGAIN) {
        return false; // Real error occurred
      } else if (*timeout <= 0.0) {
        return false; // Timeout expired
      }
      // Continue loop for EINTR/EAGAIN or remaining timeout

    } else {
      // No timeout - wait indefinitely
      const int result = poll(fds.data(), fds.size(), -1);
      if (result > 0) {
        return true;
      } else if (result == -1 && errno != EINTR && errno != EAGAIN) {
        return false;
      }
      // Continue loop for EINTR/EAGAIN
    }
  }
}