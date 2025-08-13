#pragma once
#include <GloryWindowSystem/Types.hpp>
#include <string>
namespace GloryWindowSystem {

// Error manager class
class GWSErrorManager {
public:
  // Set custom error callback
  static void SetErrorCallback(GWSErrorCallback callback);

  // Report an error
  static void ReportError(GWSErrorCode code, GWSErrorSeverity severity,
                          const std::string &message,
                          const std::string &details,
                          const std::string &function, int line);

  // Get last error
  static const GWSError &GetLastError();

  // Clear last error
  static void ClearError();

  // Convert error code to string
  static std::string ErrorCodeToString(GWSErrorCode code);

private:
  static thread_local GWSErrorCallback s_errorCallback;
  static thread_local GWSError s_lastError;

  static void DefaultErrorHandler(const GWSError &error);
};

// Macros for easy error reporting
#define GWS_ERROR(code, message, details)                                      \
  GWSErrorManager::ReportError(code, GWSErrorSeverity::Error, message,         \
                               details, __FUNCTION__, __LINE__)

#define GWS_WARNING(code, message, details)                                    \
  GWSErrorManager::ReportError(code, GWSErrorSeverity::Warning, message,       \
                               details, __FUNCTION__, __LINE__)

#define GWS_FATAL(code, message, details)                                      \
  GWSErrorManager::ReportError(code, GWSErrorSeverity::Fatal, message,         \
                               details, __FUNCTION__, __LINE__)

} // namespace GloryWindowSystem
