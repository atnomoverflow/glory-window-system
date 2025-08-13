#pragma once
#include <GloryWindowSystem/Window.hpp>

namespace GloryWindowSystem {

// Input class using event bus
// class Input {
// public:
//   Input(IWindow *window, EventBus *eventBus);
//   ~Input() = default;

//   // Main event processing methods
//   void ProcessKey(KeyCode key, int scancode, KeyAction action, uint32_t mods);
//   void ProcessMouseButton(MouseButton button, int action, int mods);
//   void ProcessCursorPos(double x, double y);
//   void ProcessCursorEnter(bool entered);
//   void ProcessScroll(double xoffset, double yoffset);
//   void ProcessChar(unsigned int codepoint);

//   // State queries
//   bool IsKeyPressed(KeyCode key) const;
//   bool IsMouseButtonPressed(MouseButton button) const;
//   void GetCursorPos(double *x, double *y) const;

//   // Configuration
//   void SetStickyKeys(bool enabled) { m_stickyKeys = enabled; }
//   void SetLockKeyMods(bool enabled) { m_lockKeyMods = enabled; }
//   void SetStickyMouseButtons(bool enabled) { m_stickyMouseButtons = enabled; }
//   void SetImmediateMode(bool enabled) { m_immediateMode = enabled; }

//   bool GetStickyKeys() const { return m_stickyKeys; }
//   bool GetLockKeyMods() const { return m_lockKeyMods; }
//   bool GetStickyMouseButtons() const { return m_stickyMouseButtons; }
//   bool IsImmediateMode() const { return m_immediateMode; }

// private:
//   IWindow *m_window;
//   EventBus *m_eventBus;

//   // Key state tracking
//   char m_keys[GLORY_KEY_LAST + 1];

//   // Mouse state tracking
//   char m_mouseButtons[GLORY_MOUSE_BUTTON_LAST + 1];
//   double m_cursorX, m_cursorY;

//   // Configuration flags
//   bool m_stickyKeys;
//   bool m_lockKeyMods;
//   bool m_stickyMouseButtons;
//   bool m_immediateMode; // true = publish immediately, false = queue events

//   // Helper methods
//   void UpdateKeyState(KeyCode key, int action);
//   void UpdateMouseButtonState(MouseButton button, int action);
//   int FilterModifiers(int mods) const;
//   double GetTime() const; // Platform-specific time function

//   template <typename T> void PublishEvent(std::unique_ptr<T> event);
// };
} // namespace GloryWindowSystem