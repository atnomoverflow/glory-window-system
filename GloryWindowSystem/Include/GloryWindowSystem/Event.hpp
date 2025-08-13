#pragma once
#include <cassert>
#include <functional>
#include <memory>
#include <mutex>
#include <typeindex>
#include <unordered_map>
#include <vector>
#include <queue>    // For std::queue
#include <GloryWindowSystem/Window.hpp>

namespace GloryWindowSystem {

struct IEvent {
  IWindow *wind;
  double timestamp;
  virtual ~IEvent() = default;
};

struct KeyEvent : public IEvent {
  KeyCode key;
  int scancode;
  KeyAction action;
  int mods;
};

struct CharEvent : public IEvent {
  unsigned int codepoint;
};

struct MouseButtonEvent : public IEvent {
  MouseButton button;
  int action;
  int mods;
};

struct CursorPosEvent : public IEvent {
  double x, y;
};

struct CursorEnterEvent : public IEvent {
  bool entered;
};

struct ScrollEvent : public IEvent {
  double xoffset, yoffset;
};

// Window Events
struct WindowCloseEvent : public IEvent {
  bool shouldClose;
};

struct WindowResizeEvent : public IEvent {
  uint32_t width, height;
};

struct WindowMoveEvent : public IEvent {
  int32_t x, y;
};

struct WindowFocusEvent : public IEvent {
  bool focused;
};

struct WindowIconifyEvent : public IEvent {
  bool minimized;
};

struct WindowMaximizeEvent : public IEvent {
  bool maximized;
};

struct DropEvent : public IEvent {
  std::vector<std::string> paths;
};

class EventListener {
public:
  virtual ~EventListener() = default;
  virtual void OnEvent(const IEvent &event) = 0;
};

template <typename T> class TypedEventListener {
public:
  virtual ~TypedEventListener() = default;
  virtual void OnEvent(const T &event) = 0;
};

using EventHandler = std::function<void(const IEvent &)>;

template <typename T> using TypedEventHandler = std::function<void(const T &)>;

class EventBus {
public:
  EventBus() = default;
  ~EventBus() = default;

  // delete copy
  EventBus(const EventBus &) = delete;
  EventBus &operator=(const EventBus &) = delete;

  // subscribe

  template <typename T> void Subscribe(TypedEventHandler<T> handler) {
    std::lock_guard<std::mutex> lock(m_mutex);
    auto index = std::type_index(typeid(T));
    m_typedHandler[index].emplace_back(
        [handler](const IEvent &event) { handler(static_cast<T>(event)); });
  }

  template <typename T> void Subscribe(TypedEventListener<T> *listener) {
    Subscribe<T>([listener](const IEvent &event) { listener->OnEvent(event); });
  }

  void Subscribe(EventHandler handler) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_globalHandler.push_back(handler);
  }

  void Subscribe(EventListener *listener) {
    Subscribe([listener](const IEvent &event) { listener->OnEvent(event); });
  }

  template <typename T> void Publish(const T &event) {
    std::lock_guard<std::mutex> lock(m_mutex);

    for (const auto &handler : m_globalHandler) {
      handler(event);
    }

    auto index = std::type_index(typeid(T));
    auto it = m_typedHandler.find(index);
    if (it != m_typedHandler.end()) {
      for (auto typedHandler : it->second) {
        typedHandler(event);
      }
    }
  }
  template <typename T> void QueueEvent(std::unique_ptr<T> event) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_event_queue.emplace(std::move(event));
  }
  void ProcessQueuedEvents() {
    std::lock_guard<std::mutex> lock(m_mutex);

    while (!m_event_queue.empty()) {
      auto &event = m_event_queue.front();

      for (const auto &handler : m_globalHandler) {
        handler(*event);
      }

      if (event.get()) {
        const auto &event_ptr = *event.get();
        std::type_index index = std::type_index(typeid(event_ptr));
        const auto &it = m_typedHandler.find(index);
        if (it != m_typedHandler.end()) {
          for (const auto &handler : it->second) {
            handler(*event);
          }
        }
      }
      m_event_queue.pop();
    }
  }

private:
  mutable std::mutex m_mutex;
  std::vector<EventHandler> m_globalHandler;
  std::unordered_map<std::type_index, std::vector<EventHandler>> m_typedHandler;
  std::queue<std::unique_ptr<IEvent>> m_event_queue;
};

} // namespace GloryWindowSystem