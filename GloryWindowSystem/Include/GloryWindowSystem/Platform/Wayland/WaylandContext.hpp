#pragma once
#include "GloryWindowSystem/Core.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandAPI.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandGlobaleState.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandMonitor.hpp"
#include "GloryWindowSystem/Platform/Wayland/WaylandWindow.hpp"
#include <memory>
#include <mutex>
#if defined(__linux__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||      \
    defined(__CYGWIN__)
#include <sys/poll.h> // For ppoll
#elif defined(__NetBSD__)
#include <poll.h> // For pollts
#endif

namespace GloryWindowSystem {

/**
 * @brief Context manager for Wayland platform initialization and cleanup
 *
 * This class manages the lifecycle of Wayland global objects, monitors,
 * and provides a centralized context for window creation and management.
 */
class GLORY_API WaylandContext {
public:
  enum class InitializationState {
    Uninitialized,
    Initializing,
    Initialized,
    Failed,
    Terminated
  };

  /**
   * @brief Get the singleton instance of WaylandContext
   * @return Shared pointer to the WaylandContext instance
   */
  static std::shared_ptr<WaylandContext> GetInstance();

  /**
   * @brief Initialize the Wayland context
   * @param windowNode Reference to the window node for monitor management
   * @return true if initialization succeeds, false otherwise
   */
  bool Initialize(WindowNode<std::shared_ptr<WaylandWindow>> &windowNode);

  /**
   * @brief Check if the context is initialized
   * @return true if initialized, false otherwise
   */
  bool IsInitialized() const;

  /**
   * @brief Get current initialization state
   * @return Current InitializationState
   */
  InitializationState GetState() const;

  /**
   * @brief Terminate the Wayland context and cleanup resources
   */
  void Terminate();

  /**
   * @brief Create a new Wayland window
   * @param title Window title
   * @param config Window configuration
   * @param fbConfig Framebuffer configuration
   * @param contextConfig Context configuration
   * @return Shared pointer to created window, or nullptr on failure
   */
  std::shared_ptr<WaylandWindow>
  CreateWindow(const std::string &title, const WindowConfig &config,
               const FramebufferConfig &fbConfig,
               const ContextConfig &contextConfig);

  /**
   * @brief Get the Wayland API instance
   * @return Shared pointer to WaylandAPI
   */
  std::shared_ptr<WaylandAPI> GetAPI() const;

  /**
   * @brief Get the global state instance
   * @return Shared pointer to WaylandGlobalState
   */
  std::shared_ptr<WaylandGlobalState> GetGlobalState() const;

  /**
   * @brief Get the monitor manager
   * @return Pointer to WaylandMonitor
   */
  WaylandMonitor *GetMonitorManager() const;

  // /**
  //  * @brief Get all monitors
  //  * @param count Pointer to store monitor count
  //  * @return Array of Monitor pointers
  //  */
  // Monitor** GetMonitors(int* count);

  // /**
  //  * @brief Get primary monitor
  //  * @return Pointer to primary Monitor
  //  */
  // Monitor* GetPrimaryMonitor();

  // /**
  //  * @brief Process pending Wayland events
  //  * @return true if events were processed successfully
  //  */
  // bool PollEvents();

  // /**
  //  * @brief Wait for events with timeout
  //  * @param timeout_ms Timeout in milliseconds (-1 for infinite)
  //  * @return true if events are available, false on timeout
  //  */
  // bool WaitEvents(int timeout_ms = -1);

  /**
   * @brief Get the number of active windows
   * @return Number of windows created through this context
   */
  size_t GetWindowCount() const;

  // /**
  //  * @brief Set monitor callback for connect/disconnect events
  //  * @param callback Monitor callback function
  //  */
  // void SetMonitorCallback(WaylandMonitor::MonitorCallback callback);

  /**
   * @brief Process pending Wayland events with timeout
   * @param timeout_ms Timeout in milliseconds (-1 for infinite, 0 for
   * non-blocking)
   * @return true if events were processed successfully
   */
  bool PollEvents(int timeout_ms = 0);

  /**
   * @brief Wait for events with timeout
   * @param timeout_ms Timeout in milliseconds (-1 for infinite)
   * @return true if events are available, false on timeout
   */
  bool WaitEvents(int timeout_ms = -1);

  // Delete copy constructor and assignment operator
  WaylandContext(const WaylandContext &) = delete;
  WaylandContext &operator=(const WaylandContext &) = delete;

  // Allow move operations
  WaylandContext(WaylandContext &&) = delete;
  WaylandContext &operator=(WaylandContext &&) = delete;

  /**
   * @brief Destructor - ensures proper cleanup
   */
  ~WaylandContext();

private:
  /**
   * @brief Private constructor for singleton pattern
   */
  WaylandContext();

  /**
   * @brief Initialize Wayland API
   * @return true on success, false on failure
   */
  bool InitializeAPI();

  /**
   * @brief Initialize global state
   * @return true on success, false on failure
   */
  bool InitializeGlobalState();

  /**
   * @brief Initialize monitor system
   * @param windowNode Reference to window node
   * @return true on success, false on failure
   */
  bool
  InitializeMonitors(WindowNode<std::shared_ptr<WaylandWindow>> &windowNode);

  /**
   * @brief Cleanup all resources
   */
  void CleanupResources();

  /**
   * @brief Register a window with the context
   * @param window Shared pointer to the window
   */
  void RegisterWindow(std::shared_ptr<WaylandWindow> window);

  /**
   * @brief Unregister a window from the context
   * @param window Shared pointer to the window
   */
  void UnregisterWindow(std::shared_ptr<WaylandWindow> window);

  /**
   * @brief Core event handling implementation
   * @param timeout Pointer to timeout value (can be modified)
   */
  void HandleEvents(double *timeout);

  /**
   * @brief Check if display connection is still valid
   * @return true if connection is valid
   */
  bool FlushDisplay();

  /**
   * @brief POSIX poll wrapper for cross-platform compatibility
   * @param fds Array of file descriptors to poll
   * @param timeout Pointer to timeout value
   * @return true if events are ready
   */
  bool PollPOSIX(std::array<pollfd, 4> &fds, double *timeout);

private:
  // Singleton instance
  static std::shared_ptr<WaylandContext> instance_;
  static std::mutex instanceMutex_;

  // State management
  mutable std::mutex stateMutex_;
  InitializationState state_;
  std::string lastError_;

  // Core components
  std::shared_ptr<WaylandAPI> waylandAPI_;
  std::shared_ptr<WaylandGlobalState> globalState_;
  std::unique_ptr<WaylandMonitor> monitorManager_;

  // Window management
  WindowNode<std::shared_ptr<WaylandWindow>> *windowNode_;
  std::vector<std::weak_ptr<WaylandWindow>> activeWindows_;
  mutable std::mutex windowsMutex_;

  // Event handling
  mutable std::mutex eventMutex_;
  bool eventsEnabled_;

  // Initialization tracking
  bool apiInitialized_;
  bool globalStateInitialized_;
  bool monitorsInitialized_;

  friend class WaylandWindow; // Allow windows to register/unregister themselves
};

/**
 * @brief RAII wrapper for WaylandContext initialization
 *
 * Ensures proper cleanup even if exceptions occur during initialization
 */
class GLORY_API WaylandContextGuard {
public:
  explicit WaylandContextGuard(
      WindowNode<std::shared_ptr<WaylandWindow>> &windowNode);
  ~WaylandContextGuard();

  /**
   * @brief Check if initialization was successful
   * @return true if context is ready for use
   */
  bool IsValid() const;

  /**
   * @brief Get the context instance
   * @return Shared pointer to WaylandContext
   */
  std::shared_ptr<WaylandContext> GetContext() const;

  // Delete copy operations
  WaylandContextGuard(const WaylandContextGuard &) = delete;
  WaylandContextGuard &operator=(const WaylandContextGuard &) = delete;

private:
  std::shared_ptr<WaylandContext> context_;
  bool initialized_;
};

} // namespace GloryWindowSystem