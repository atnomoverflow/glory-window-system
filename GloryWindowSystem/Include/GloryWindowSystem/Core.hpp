#pragma once


#define GWS_VERSION_MAJOR 0
#define GWS_VERSION_MINOR 0
#define GWS_VERSION_PATCH 1

#define GWS_STRINGIFY(x) #x
#define GWS_TOSTRING(x) GWS_STRINGIFY(x)

#define GWS_VERSION_STRING \
    GWS_TOSTRING(GWS_VERSION_MAJOR) "." GWS_TOSTRING(GWS_VERSION_MINOR) "." GWS_TOSTRING(GWS_VERSION_PATCH)

#define BIT(x) (1 << x)
#ifdef GLORY_ENABLE_ASSERT
#define GLORY_ASSERT(x, ...)                                                   \
  {                                                                            \
    if (!(x)) {                                                                \
      GLORY_CLIENT_ERROR(__VA_ARGS__)                                          \
      __builtin_trap();                                                        \
    }                                                                          \
  }
#define GLORY_CORE_ASSERT(x, ...)                                              \
  {                                                                            \
    if (!(x)) {                                                                \
      GLORY_CORE_ERROR(__VA_ARGS__);                                           \
      __builtin_trap();                                                        \
    }                                                                          \
  }
#else
#define GLORY_ASSERT(x, ...)
#define GLORY_CORE_ASSERT(x, ...)
#endif

#if defined(__clang__) || defined(__gcc__)
#define STATIC_ASSERT _Static_assert
#else
#define STATIC_ASSERT static_assert
#endif

// Compiler detection on Windows
#if defined(_MSC_VER)
#define GLORY_COMPILER_MSVC
#elif defined(__MINGW32__) || defined(__MINGW64__)
#define GLORY_COMPILER_MINGW
#elif defined(__clang__)
#define GLORY_COMPILER_CLANG
#else
#error "Unknown Windows compiler!"
#endif

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#define GLORY_PLATFORM_WIN
#ifndef _WIN64
#error "64-bit is required on Windows!"
#endif

#elif defined(__linux__) && !defined(__ANDROID__)


#elif defined(__ANDROID__)
#define GLORY_PLATFORM_ANDROID

#elif defined(_POSIX_VERSION)
#define GLORY_PLATFORM_POSIX

#elif defined(__unix__)
#define GLORY_PLATFORM_UNIX

#elif defined(__APPLE__)
// TODO: More work on the IOS detection
#define GLORY_PLATFORM_APPLE
#include <TargetConditionals.h>
#if TARGET_IPHONE_SIMULATOR
#define GLORY_PLATFORM_IOS

#define GLORY_PLATFORM_IOS_SIMULATOR
#elif TARGET_OS_IPHONE
#define GLORY_PLATFORM_IOS
#elif TARGET_OS_MAC
#else
#error "Unknown Apple platform"
#endif
#endif

#if defined(GLORY_PLATFORM_LINUX)
#ifdef GLORY_BUILD_SHARED
#define GLORY_API __attribute__((visibility("default")))
#else
#define GLORY_API
#endif
#elif defined(GLORY_PLATFORM_WIN)
#ifdef GLORY_BUILD_SHARED
#if defined(GLORY_COMPILER_MSVC)
#define GLORY_API __declspec(dllexport)
#elif defined(GLORY_COMPILER_MINGW) || defined(GLORY_COMPILER_CLANG)
#define GLORY_API __attribute__((dllexport))
#else
#define GLORY_API
#endif
#else
#define GLORY_API
#endif
#endif
