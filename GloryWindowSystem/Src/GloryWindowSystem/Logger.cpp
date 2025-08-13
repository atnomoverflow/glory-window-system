#include <GloryWindowSystem/Logger.hpp>

#include <iostream>



thread_local GloryWindowSystem::GWSErrorCallback GloryWindowSystem::GWSErrorManager::s_errorCallback = nullptr;
thread_local GloryWindowSystem::GWSError GloryWindowSystem::GWSErrorManager::s_lastError =
    GWSError(GWSErrorCode::Success, GWSErrorSeverity::Info, "");

std::string GloryWindowSystem::GWSErrorManager::ErrorCodeToString(GWSErrorCode code) {
  switch (code) {
  case GWSErrorCode::Success:
    return "Success";
  case GWSErrorCode::LibraryNotFound:
    return "Library not found";
  case GWSErrorCode::LibraryLoadFailed:
    return "Library load failed";
  case GWSErrorCode::SymbolNotFound:
    return "Symbol not found";
  case GWSErrorCode::InvalidParameter:
    return "Invalid parameter";
  case GWSErrorCode::InitializationFailed:
    return "Initialization failed";
  case GWSErrorCode::X11NotAvailable:
    return "X11 not available";
  case GWSErrorCode::WaylandNotAvailable:
    return "Wayland not available";
  case GWSErrorCode::WaylandConnectionFailed:
    return "Could not connect to wayland server";
  case GWSErrorCode::WaylandProtocolError:
    return "Wayland protocole error";
  case GWSErrorCode::WindowCreationFailed:
    return "Failed to create window";
  case GWSErrorCode::NoSupportedBackend:
    return "No supported backend";
  case GWSErrorCode::OutOfMemory:
    return "Out of memory";
  case GWSErrorCode::UnknownError:
    return "Unknown error";
  default:
    return "Undefined error";
  }
}

void GloryWindowSystem::GWSErrorManager::ClearError() {
  s_lastError = GWSError(GWSErrorCode::Success, GWSErrorSeverity::Info, "");
}

const GloryWindowSystem::GWSError &GloryWindowSystem::GWSErrorManager::GetLastError() { return s_lastError; }

// Report an error
void GloryWindowSystem::GWSErrorManager::ReportError(GWSErrorCode code, GWSErrorSeverity severity,
                                  const std::string &message,
                                  const std::string &details = "",
                                  const std::string &function = "",
                                  int line = 0) {
  s_lastError = GWSError(code, severity, message, details, function, line);

  if (s_errorCallback) {
    s_errorCallback(s_lastError);
  } else {
    // Default error handling - print to stderr
    DefaultErrorHandler(s_lastError);
  }
}

void GloryWindowSystem::GWSErrorManager::DefaultErrorHandler(const GWSError &error) {
  const char *severityStr = "";
  switch (error.severity) {
  case GWSErrorSeverity::Info:
    severityStr = "INFO";
    break;
  case GWSErrorSeverity::Warning:
    severityStr = "WARNING";
    break;
  case GWSErrorSeverity::Error:
    severityStr = "ERROR";
    break;
  case GWSErrorSeverity::Fatal:
    severityStr = "FATAL";
    break;
  }

  std::cerr << "[GWS " << severityStr << "] " << error.message;
  if (!error.details.empty()) {
    std::cerr << " - " << error.details;
  }
  if (!error.function.empty()) {
    std::cerr << " (in " << error.function;
    if (error.line > 0) {
      std::cerr << ":" << error.line;
    }
    std::cerr << ")";
  }
  std::cerr << std::endl;
}

void GloryWindowSystem::GWSErrorManager::SetErrorCallback(GWSErrorCallback callback) {
  s_errorCallback = callback;
}
