#pragma once
#include <string>
#include <type_traits>
#include <unordered_map>
#include <variant>

namespace GloryWindowSystem {

enum class WindowHint {
  // Framebuffer hints
  RedBits,
  GreenBits,
  BlueBits,
  AlphaBits,
  DepthBits,
  StencilBits,
  Samples,

  // Window hints
  Width,
  Height,
  Resizable,
  Decorated,
  Focused,
  Floating,
  Maximized,
  Visible,
  AutoIconify,

  // Context hints
  ContextVersionMajor,
  ContextVersionMinor,
  OpenGLForwardCompat,
  OpenGLDebugContext,
  OpenGLProfile,

// Platform-specific hints
#ifdef GLORY_WAYLAND
  WaylandAppId,
#endif

#ifdef GLORY_X11
  X11ClassName,
#endif

#ifdef GLORY_COCOA
  CocoaFrameName,
#endif
};

using HintValue = std::variant<int, bool, std::string>;

// Type traits for compile-time hint validation
template <WindowHint hint> struct HintTraits;

// Framebuffer hints (int)
template <> struct HintTraits<WindowHint::RedBits> {
  using type = int;
};
template <> struct HintTraits<WindowHint::GreenBits> {
  using type = int;
};
template <> struct HintTraits<WindowHint::BlueBits> {
  using type = int;
};
template <> struct HintTraits<WindowHint::AlphaBits> {
  using type = int;
};
template <> struct HintTraits<WindowHint::DepthBits> {
  using type = int;
};
template <> struct HintTraits<WindowHint::StencilBits> {
  using type = int;
};
template <> struct HintTraits<WindowHint::Samples> {
  using type = int;
};

// Window hints (mixed types)
template <> struct HintTraits<WindowHint::Width> {
  using type = int;
};
template <> struct HintTraits<WindowHint::Height> {
  using type = int;
};
template <> struct HintTraits<WindowHint::Resizable> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::Decorated> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::Focused> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::Floating> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::Maximized> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::Visible> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::AutoIconify> {
  using type = bool;
};

// Context hints
template <> struct HintTraits<WindowHint::ContextVersionMajor> {
  using type = int;
};
template <> struct HintTraits<WindowHint::ContextVersionMinor> {
  using type = int;
};
template <> struct HintTraits<WindowHint::OpenGLForwardCompat> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::OpenGLDebugContext> {
  using type = bool;
};
template <> struct HintTraits<WindowHint::OpenGLProfile> {
  using type = int;
};

// Platform-specific hints (string)
#ifdef GLORY_WAYLAND
template <> struct HintTraits<WindowHint::WaylandAppId> {
  using type = std::string;
};
#endif

#ifdef GLORY_X11
template <> struct HintTraits<WindowHint::X11ClassName> {
  using type = std::string;
};
#endif

#ifdef GLORY_COCOA
template <> struct HintTraits<WindowHint::CocoaFrameName> {
  using type = std::string;
};
#endif

class WindowHints {
private:
  std::unordered_map<WindowHint, HintValue> hints_;

public:
  // Type-safe hint setting with compile-time validation
  template <WindowHint hint> void set(typename HintTraits<hint>::type value) {
    hints_[hint] = value;
  }

  // Runtime hint setting (for dynamic scenarios)
  void set(WindowHint hint, const HintValue &value) { hints_[hint] = value; }

  // Type-safe hint getting
  template <WindowHint hint>
  auto get() const -> typename HintTraits<hint>::type {
    auto it = hints_.find(hint);
    if (it != hints_.end()) {
      if (auto *val =
              std::get_if<typename HintTraits<hint>::type>(&it->second)) {
        return *val;
      }
    }
    return getDefault<hint>();
  }

  // Runtime hint getting
  template <typename T> T get(WindowHint hint, T defaultValue = T{}) const {
    auto it = hints_.find(hint);
    if (it != hints_.end()) {
      if (auto *val = std::get_if<T>(&it->second)) {
        return *val;
      }
    }
    return defaultValue;
  }

  bool has(WindowHint hint) const { return hints_.find(hint) != hints_.end(); }

  void clear() { hints_.clear(); }

  // Convenience methods for common operations
  void setWindowSize(int width, int height) {
    set<WindowHint::Width>(width);
    set<WindowHint::Height>(height);
  }

  void setFramebufferBits(int red, int green, int blue, int alpha = 8) {
    set<WindowHint::RedBits>(red);
    set<WindowHint::GreenBits>(green);
    set<WindowHint::BlueBits>(blue);
    set<WindowHint::AlphaBits>(alpha);
  }

  void setOpenGLVersion(int major, int minor) {
    set<WindowHint::ContextVersionMajor>(major);
    set<WindowHint::ContextVersionMinor>(minor);
  }

  void setDepthStencil(int depthBits, int stencilBits = 8) {
    set<WindowHint::DepthBits>(depthBits);
    set<WindowHint::StencilBits>(stencilBits);
  }

  // Get all hints as a copy (useful for debugging)
  const std::unordered_map<WindowHint, HintValue> &getAllHints() const {
    return hints_;
  }

private:
  template <WindowHint hint>
  auto getDefault() const -> typename HintTraits<hint>::type {
    // Provide sensible defaults
    if constexpr (hint == WindowHint::Width)
      return 800;
    else if constexpr (hint == WindowHint::Height)
      return 600;
    else if constexpr (hint == WindowHint::RedBits)
      return 8;
    else if constexpr (hint == WindowHint::GreenBits)
      return 8;
    else if constexpr (hint == WindowHint::BlueBits)
      return 8;
    else if constexpr (hint == WindowHint::AlphaBits)
      return 8;
    else if constexpr (hint == WindowHint::DepthBits)
      return 24;
    else if constexpr (hint == WindowHint::StencilBits)
      return 8;
    else if constexpr (hint == WindowHint::Samples)
      return 0;
    else if constexpr (hint == WindowHint::Resizable)
      return true;
    else if constexpr (hint == WindowHint::Decorated)
      return true;
    else if constexpr (hint == WindowHint::Visible)
      return true;
    else if constexpr (hint == WindowHint::Focused)
      return true;
    else if constexpr (hint == WindowHint::ContextVersionMajor)
      return 3;
    else if constexpr (hint == WindowHint::ContextVersionMinor)
      return 3;
    else if constexpr (hint == WindowHint::OpenGLProfile)
      return 0; // Core profile
    else if constexpr (std::is_same_v<typename HintTraits<hint>::type, int>)
      return 0;
    else if constexpr (std::is_same_v<typename HintTraits<hint>::type, bool>)
      return false;
    else if constexpr (std::is_same_v<typename HintTraits<hint>::type,
                                      std::string>)
      return std::string{};
  }
};

} // namespace GloryWindowSystem