#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "GloryWindowSystem/DataStrucure.hpp"
#include <GloryWindowSystem/Core.hpp>
#include <GloryWindowSystem/Types.hpp>
namespace GloryWindowSystem {

inline const std::string &GetVersionString() {
  static const std::string version = GWS_VERSION_STRING;
  return version;
}

enum class KeyAction : short int {
  GLORY_RELEASE = 0,
  GLORY_PRESS,
  GLORY_REPEAT
};

// === Supporting Types ===
enum Mods : uint32_t {
  GLORY_MOD_SHIFT = 0x0001,
  GLORY_MOD_CONTROL = 0x0002,
  GLORY_MOD_ALT = 0x0004,
  GLORY_MOD_SUPER = 0x0008,
  GLORY_MOD_CAPS_LOCK = 0x0010,
  GLORY_MOD_NUM_LOCK = 0x0020
};
constexpr Mods operator|(Mods lhs, Mods rhs) {
  return static_cast<Mods>(static_cast<int>(lhs) | static_cast<int>(rhs));
}

constexpr Mods operator&(Mods lhs, Mods rhs) {
  return static_cast<Mods>(static_cast<int>(lhs) & static_cast<int>(rhs));
}

constexpr Mods operator~(Mods rhs) {
  return static_cast<Mods>(~static_cast<int>(rhs));
}
enum class KeyCode : short int {
  GLORY_KEY_UNKNOWN = -1,
  GLORY_KEY_SPACE = 32,
  GLORY_KEY_APOSTROPHE = 39, /* ' */
  GLORY_KEY_COMMA = 44,      /* , */
  GLORY_KEY_MINUS,           /* - */
  GLORY_KEY_PERIOD,          /* . */
  GLORY_KEY_SLASH,           /* / */
  GLORY_KEY_0,
  GLORY_KEY_1,
  GLORY_KEY_2,
  GLORY_KEY_3,
  GLORY_KEY_4,
  GLORY_KEY_5,
  GLORY_KEY_6,
  GLORY_KEY_7,
  GLORY_KEY_8,
  GLORY_KEY_9,
  GLORY_KEY_SEMICOLON = 59, /* ; */
  GLORY_KEY_EQUAL = 61,     /* = */
  GLORY_KEY_A = 65,
  GLORY_KEY_B,
  GLORY_KEY_C,
  GLORY_KEY_D,
  GLORY_KEY_E,
  GLORY_KEY_F,
  GLORY_KEY_G,
  GLORY_KEY_H,
  GLORY_KEY_I,
  GLORY_KEY_J,
  GLORY_KEY_K,
  GLORY_KEY_L,
  GLORY_KEY_M,
  GLORY_KEY_N,
  GLORY_KEY_O,
  GLORY_KEY_P,
  GLORY_KEY_Q,
  GLORY_KEY_R,
  GLORY_KEY_S,
  GLORY_KEY_T,
  GLORY_KEY_U,
  GLORY_KEY_V,
  GLORY_KEY_W,
  GLORY_KEY_X,
  GLORY_KEY_Y,
  GLORY_KEY_Z,
  GLORY_KEY_LEFT_BRACKET,
  GLORY_KEY_BACKSLASH,
  GLORY_KEY_RIGHT_BRACKET,
  GLORY_KEY_GRAVE_ACCENT, /* ` */
  GLORY_KEY_WORLD_1,      /* non-US #1 */
  GLORY_KEY_WORLD_2,      /* non-US #2 */
  GLORY_KEY_ESCAPE = 256,
  GLORY_KEY_ENTER,
  GLORY_KEY_TAB,
  GLORY_KEY_BACKSPACE,
  GLORY_KEY_INSERT,
  GLORY_KEY_DELETE,
  GLORY_KEY_RIGHT,
  GLORY_KEY_LEFT,
  GLORY_KEY_DOWN,
  GLORY_KEY_UP,
  GLORY_KEY_PAGE_UP,
  GLORY_KEY_PAGE_DOWN,
  GLORY_KEY_HOME,
  GLORY_KEY_END,
  GLORY_KEY_CAPS_LOCK,
  GLORY_KEY_SCROLL_LOCK,
  GLORY_KEY_NUM_LOCK,
  GLORY_KEY_PRINT_SCREEN,
  GLORY_KEY_PAUSE,
  GLORY_KEY_F1,
  GLORY_KEY_F2,
  GLORY_KEY_F3,
  GLORY_KEY_F4,
  GLORY_KEY_F5,
  GLORY_KEY_F6,
  GLORY_KEY_F7,
  GLORY_KEY_F8,
  GLORY_KEY_F9,
  GLORY_KEY_F10,
  GLORY_KEY_F11,
  GLORY_KEY_F12,
  GLORY_KEY_F13,
  GLORY_KEY_F14,
  GLORY_KEY_F15,
  GLORY_KEY_F16,
  GLORY_KEY_F17,
  GLORY_KEY_F18,
  GLORY_KEY_F19,
  GLORY_KEY_F20,
  GLORY_KEY_F21,
  GLORY_KEY_F22,
  GLORY_KEY_F23,
  GLORY_KEY_F24,
  GLORY_KEY_F25,
  GLORY_KEY_KP_0,
  GLORY_KEY_KP_1,
  GLORY_KEY_KP_2,
  GLORY_KEY_KP_3,
  GLORY_KEY_KP_4,
  GLORY_KEY_KP_5,
  GLORY_KEY_KP_6,
  GLORY_KEY_KP_7,
  GLORY_KEY_KP_8,
  GLORY_KEY_KP_9,
  GLORY_KEY_KP_DECIMAL,
  GLORY_KEY_KP_DIVIDE,
  GLORY_KEY_KP_MULTIPLY,
  GLORY_KEY_KP_SUBTRACT,
  GLORY_KEY_KP_ADD,
  GLORY_KEY_KP_ENTER,
  GLORY_KEY_KP_EQUAL,
  GLORY_KEY_LEFT_SHIFT,
  GLORY_KEY_LEFT_CONTROL,
  GLORY_KEY_LEFT_ALT,
  GLORY_KEY_LEFT_SUPER,
  GLORY_KEY_RIGHT_SHIFT,
  GLORY_KEY_RIGHT_CONTROL,
  GLORY_KEY_RIGHT_ALT,
  GLORY_KEY_RIGHT_SUPER,
  GLORY_KEY_MENU,

};

const constexpr std::uint32_t GLORY_KEY_LAST =
    static_cast<std::uint32_t>(KeyCode::GLORY_KEY_MENU);

enum class MouseButton {
  Left = 0,
  Right,
  Middle,
  Button4,
  Button5,
  Button6,
  Button7,
  Button8,
};
const constexpr std::uint32_t GLORY_MOUSE_BUTTON_LAST =
    static_cast<std::uint32_t>(MouseButton::Button8);
enum class CursorMode { Normal, Hidden, Disabled };

enum class StandardCursor {
  Arrow,
  IBeam,
  Crosshair,
  Hand,
  ResizeEW,
  ResizeNS,
  ResizeNWSE,
  ResizeNESW,
  ResizeAll,
  NotAllowed
};

struct VideoMode {
  uint32_t width;
  uint32_t height;
  uint32_t redBits = 8;
  uint32_t greenBits = 8;
  uint32_t blueBits = 8;
  uint32_t refreshRate;
};
struct PlatformMonitor;
struct Monitor {
  std::string name; // Human-readable name (e.g., "DP-1")
  bool isPrimary;   // Whether this is the primary monitor

  // Physical properties
  uint32_t widthMM;  // Physical width in millimeters
  uint32_t heightMM; // Physical height in millimeters

  // Work area (usable space excluding taskbars/docks)
  int32_t workareaX, workareaY;           // Work area position
  uint32_t workareaWidth, workareaHeight; // Work area dimensions

  // Current video mode
  VideoMode currentMode; // Current resolution/refresh rate

  // Available video modes
  std::vector<VideoMode> videoModes; // Supported resolutions/refresh rates

  // DPI/Scaling
  float contentScaleX; // Horizontal DPI scale factor
  float contentScaleY; // Vertical DPI scale factor
#ifdef GLORY_WAYLAND
  std::unique_ptr<PlatformMonitor> wl = nullptr;
#endif
};
class GLORY_API IWindow;
class EventBus;
class Input;

// // === Callback Types ===
using WindowCloseCallback = std::function<void(IWindow)>;
using WindowSizeCallback = std::function<void(IWindow, uint32_t, uint32_t)>;
using WindowPosCallback = std::function<void(IWindow, int32_t, int32_t)>;
using WindowFocusCallback = std::function<void(IWindow, bool)>;
using WindowIconifyCallback = std::function<void(IWindow, bool)>;
using WindowMaximizeCallback = std::function<void(IWindow, bool)>;
using WindowRefreshCallback = std::function<void(IWindow *)>;

using FramebufferSizeCallback =
    std::function<void(IWindow, uint32_t, uint32_t)>;
using WindowContentScaleCallback = std::function<void(IWindow, float, float)>;
using KeyCallback = std::function<void(IWindow, KeyCode, int, int, int)>;
using CharCallback = std::function<void(IWindow, unsigned int)>;
using MouseButtonCallback = std::function<void(IWindow, MouseButton, int, int)>;
using CursorPosCallback = std::function<void(IWindow, double, double)>;
using CursorEnterCallback = std::function<void(IWindow, bool)>;
using ScrollCallback = std::function<void(IWindow, double, double)>;
using DropCallback =
    std::function<void(IWindow, const std::vector<std::string> &)>;
using JoystickCallback = std::function<void(int, int)>;
using ErrorCallback = std::function<void(GWSErrorCode, const char *)>;
using CharmodsCallback = std::function<void(IWindow *, unsigned int, int)>;

struct InputState {
  // Keyboard
  std::unordered_map<KeyCode, bool> keys; // Key pressed states

  // Mouse
  std::unordered_map<MouseButton, bool> buttons; // Mouse button states
  double cursorX;                                // Cursor X position
  double cursorY;                                // Cursor Y position
  double scrollX;                                // Horizontal scroll
  double scrollY;                                // Vertical scroll
  bool cursorInsideWindow;                       // Is cursor in window?
};

struct GamepadState {
  std::string name;             // Controller name
  std::vector<float> axes;      // Axis values (-1.0 to 1.0)
  std::vector<uint8_t> buttons; // Button states (0 or 1)
  int jid;                      // Joystick ID
  bool connected;               // Is currently connected?
};

// Manager-compatible configuration structures
struct WindowConfig {
  int width = 800;
  int height = 600;
  bool resizable = true;
  bool decorated = true;
  bool focused = true;
  bool floating = false;
  bool maximized = false;
  bool visible = true;
  bool autoIconify = true;

#ifdef GLORY_WAYLAND
    std::string tag;
    std::string waylandAppId;
#endif
#ifdef GLORY_X11
    std::string x11ClassName;
#endif
#ifdef GLORY_COCOA
    std::string cocoaFrameName
#endif
};

struct FramebufferConfig {
  int redBits = 8;
  int greenBits = 8;
  int blueBits = 8;
  int alphaBits = 8;
  int depthBits = 24;
  int stencilBits = 8;
  int samples = 0;
};

struct ContextConfig {
  int majorVersion = 3;
  int minorVersion = 3;
  bool forwardCompat = false;
  bool debugContext = false;
  int profile = 0;
};
class IWindow {
public:
  Platform m_platformId;
  // Factory method to enforce constructor signature
  IWindow(Platform platform) : m_platformId(platform) {};
  virtual ~IWindow() = default;

  // === Window Properties ===
  virtual void SetTitle(const std::string &title) = 0;
  virtual const std::string &GetTitle() = 0;
  virtual void SetSize(const uint32_t width, const uint32_t height) = 0;
  virtual void GetSize(uint32_t *width, uint32_t *height) = 0;
  virtual void SetPosition(const int32_t x, const int32_t y) = 0;
  virtual void GetPosition(int32_t &x, int32_t &y) = 0;
  virtual void GetFrameSize(int32_t *left, int32_t *top, int32_t *right,
                            int32_t *bottom) = 0;
  // === Window State ===
  virtual void Show() = 0;
  virtual void Hide() = 0;
  virtual void Iconify() = 0;
  virtual void Maximize() = 0;
  virtual void Restore() = 0;
  virtual bool IsVisible() = 0;
  virtual bool IsIconified() = 0;
  virtual bool IsMaximized() = 0;
  virtual bool ShouldClose() = 0;
  virtual void SetShouldClose(const bool shouldClose) = 0;
  // === Window Focus ===
  virtual void Focus() = 0;
  virtual bool IsFocused() = 0;
  virtual std::shared_ptr<EventBus> GetEventBuss() = 0;
  // === Graphics Context (if supporting OpenGL/Vulkan) ===
  // virtual void MakeContextCurrent();
  // virtual void *GetCurrentContext();
  virtual void SwapBuffers() = 0;
  // virtual void SetSwapInterval(int interval); // VSync
  // virtual bool IsExtensionSupported(const char *extension);
  // virtual void *GetProcAddress(const char *procname);

  // === Monitor Support ===
  virtual Monitor *GetMonitor() const = 0;
  virtual void SetMonitor(Monitor *monitor, int32_t xpos, int32_t ypos,
                          uint32_t width, uint32_t height,
                          float refreshRate) = 0;
  virtual void PollEvents() = 0;
  /*

    // === Window Limits ===
    virtual void SetWindowSizeLimits(uint32_t minWidth, uint32_t minHeight,
                                     uint32_t maxWidth, uint32_t maxHeight);
    virtual void SetWindowAspectRatio(uint32_t numerator, uint32_t
    denominator);

    // === Window Decorations ===
    virtual void SetWindowDecorated(bool decorated);
    virtual void SetWindowResizable(bool resizable);
    virtual void SetWindowFloating(bool floating); // Always on top
    virtual void SetWindowOpacity(float opacity);

    // === Event Handling ===
    virtual void WaitEvents();
    virtual void WaitEventsTimeout(double timeout);
    virtual void PostEmptyEvent(); // Wake up WaitEvents

    // === Input State ===
    virtual bool IsKeyPressed(KeyCode key);
    virtual bool IsMouseButtonPressed(MouseButton button);
    virtual void GetCursorPosition(double &x, double &y);
    virtual void SetCursorPosition(double x, double y);

    // === Cursor Management ===
    virtual void SetCursorMode(CursorMode mode); // Normal, Hidden, Disabled
    virtual CursorMode GetCursorMode();
    virtual CursorID CreateCursor(const unsigned char *pixels, uint32_t width,
                                  uint32_t height, uint32_t xhot, uint32_t
    yhot); virtual CursorID CreateStandardCursor(StandardCursor cursor);
    virtual void SetCursor(CursorID cursor); virtual void
    DestroyCursor(CursorID cursor);



    // === Clipboard ===
    virtual void SetClipboardString(const char *string);
    virtual std::string GetClipboardString();

    // === Time ===
    virtual double GetTime();
    virtual void SetTime(double time);
    virtual uint64_t GetTimerValue();
    virtual uint64_t GetTimerFrequency();

    // === Callbacks Registration ===
    virtual void SetWindowCloseCallback(WindowCloseCallback callback);
    virtual void SetWindowSizeCallback(WindowSizeCallback callback);
    virtual void SetWindowPosCallback(WindowPosCallback callback);
    virtual void SetWindowFocusCallback(WindowFocusCallback callback);
    virtual void SetWindowIconifyCallback(WindowIconifyCallback callback);
    virtual void SetWindowMaximizeCallback(WindowMaximizeCallback callback);
    virtual void SetFramebufferSizeCallback(FramebufferSizeCallback callback);
    virtual void
    SetWindowContentScaleCallback(WindowContentScaleCallback callback);

    virtual void SetKeyCallback(KeyCallback callback);
    virtual void SetCharCallback(CharCallback callback);
    virtual void SetMouseButtonCallback(MouseButtonCallback callback);
    virtual void SetCursorPosCallback(CursorPosCallback callback);
    virtual void SetCursorEnterCallback(CursorEnterCallback callback);
    virtual void SetScrollCallback(ScrollCallback callback);
    virtual void SetDropCallback(DropCallback callback);

    // === Error Handling ===
    virtual void SetErrorCallback(ErrorCallback callback);
    virtual ErrorCode GetLastError();
    virtual std::string GetErrorString(ErrorCode error);

    // === Window Icon ===
    virtual void SetWindowIcon(const unsigned char *pixels, uint32_t width,
                               uint32_t height);
    virtual void SetWindowIcon(const std::vector<IconImage> &images);

    // === DPI/Scaling ===
    virtual void GetWindowContentScale(float &xscale, float &yscale);
    virtual void GetMonitorContentScale(MonitorID monitor, float &xscale,
                                        float &yscale);

    // === Framebuffer ===
    virtual void GetFramebufferSize(uint32_t &width, uint32_t &height);

    // === Joystick/Gamepad (if supporting) ===
    virtual bool IsJoystickPresent(int jid);
    virtual std::string GetJoystickName(int jid);
    virtual std::vector<float> GetJoystickAxes(int jid);
    virtual std::vector<unsigned char> GetJoystickButtons(int jid);
    virtual void SetJoystickCallback(JoystickCallback callback);
  */
protected:
  // InputState m_inputState;
};
template<typename T>
bool InitPlatform(WindowNode<T> &windows);

} // namespace GloryWindowSystem
