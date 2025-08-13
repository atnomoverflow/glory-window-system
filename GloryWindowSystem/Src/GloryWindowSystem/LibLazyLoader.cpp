#include "GloryWindowSystem/LibLazyLoader.hpp"
#include <dlfcn.h>
#include <utility>


GloryWindowSystem::LibraryLoader::LibraryLoader(const std::string &libPath, bool isRequired)
    : m_isLoaded(false), m_lib(nullptr), m_libPath(libPath) {
  m_lib = dlopen(libPath.c_str(), RTLD_LAZY | RTLD_LOCAL);
  m_isLoaded = true;
  if (!m_lib) {
    const char *error = dlerror();
    m_isLoaded = false;
    if (isRequired)
      GWS_ERROR(GWSErrorCode::LibraryLoadFailed,
                "Failed to load library: " + libPath,
                error ? error : "Unknown dlopen error");
    else
      GWS_WARNING(GWSErrorCode::LibraryLoadFailed,
                  "Failed to load library: " + libPath,
                  error ? error : "Unknown dlopen error");
  }
}

bool GloryWindowSystem::LibraryLoader::IsLoaded() const {
  return m_isLoaded;
}

GloryWindowSystem::LibraryLoader::LibraryLoader(LibraryLoader &&other) noexcept
    : m_isLoaded(std::exchange(other.m_isLoaded, false)),
      m_lib(std::exchange(other.m_lib, nullptr)),
      m_libPath(std::move(other.m_libPath)) {}

GloryWindowSystem::LibraryLoader &GloryWindowSystem::LibraryLoader::operator=(LibraryLoader &&other) noexcept {
  if (this != &other) {
    if (m_lib)
      dlclose(m_lib);
    m_lib = std::exchange(other.m_lib, nullptr);
    m_isLoaded = std::exchange(other.m_isLoaded, false);
    m_libPath = std::move(other.m_libPath);
  }
  return *this;
}

GloryWindowSystem::LibraryLoader::~LibraryLoader() {
  if (m_lib) {
    if (dlclose(m_lib)) {
      const char *error = dlerror();
      GWS_ERROR(GWSErrorCode::LibraryLoadFailed,
                "Failed to unload library: " + m_libPath,
                error ? error : "Unknown dlclose error");
    }
    m_lib = nullptr;
  }
}

