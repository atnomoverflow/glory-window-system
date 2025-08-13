#pragma once
#include <functional>
#include <stdint.h>
#include <string>

namespace GloryWindowSystem {

enum class Platform { Wayland, X11, Windows, COCOA };

// Error codes for your library
enum class GWSErrorCode {
  Success = 0,
  LibraryNotFound,
  LibraryLoadFailed,
  SymbolNotFound,
  InvalidParameter,
  InitializationFailed,
  X11NotAvailable,
  WaylandNotAvailable,
  WaylandConnectionFailed,
  WaylandProtocolError,
  NoSupportedBackend,
  NoSupportedFeature,
  WindowCreationFailed,
  OutOfMemory,
  UnknownError,
  PlatformError
};

// Error severity levels
enum class GWSErrorSeverity { Info, Warning, Error, Fatal };

// Error information structure
struct GWSError {
  GWSErrorCode code;
  GWSErrorSeverity severity;
  std::string message;
  std::string details;
  std::string function;
  int line;

  GWSError(GWSErrorCode c, GWSErrorSeverity s, const std::string &msg,
           const std::string &det = "", const std::string &func = "",
           int ln = 0)
      : code(c), severity(s), message(msg), details(det), function(func),
        line(ln) {}
};

// Error callback type
using GWSErrorCallback = std::function<void(const GWSError &)>;
using GWSproc = void *;
template <typename size> class BaseID {
private:
  size m_Id;

public:
  BaseID(size id) : m_Id(id) {};
  bool operator==(const BaseID<size> &other) const {
    return m_Id == other.m_Id;
  }

  bool operator!=(const BaseID<size> &other) const {
    return m_Id != other.m_Id;
  }

  size GetID() const { return m_Id; }
};
template <typename T> class GWSResult {
private:
  bool m_success;
  T m_value;
  GWSErrorCode m_errorCode;

public:
  GWSResult(const T &value)
      : m_success(true), m_value(value), m_errorCode(GWSErrorCode::Success) {}
  GWSResult(GWSErrorCode errorCode)
      : m_success(false), m_value{}, m_errorCode(errorCode) {}

  bool IsSuccess() const { return m_success; }
  bool IsError() const { return !m_success; }

  const T &GetValue() const { return m_value; }
  T &GetValue() { return m_value; }

  GWSErrorCode GetErrorCode() const { return m_errorCode; }

  // Implicit conversion to bool for easy checking
  operator bool() const { return m_success; }
};
} // namespace GloryWindowSystem
