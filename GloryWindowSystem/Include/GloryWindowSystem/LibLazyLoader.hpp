#pragma once
#include <dlfcn.h>
#include <string>
#include <GloryWindowSystem/Logger.hpp>
#include <GloryWindowSystem/Types.hpp>

namespace GloryWindowSystem {

class LibraryLoader {
public:
  explicit LibraryLoader(const std::string &libPath, bool isRequired = true);

  // Move support
  bool IsLoaded() const;
  LibraryLoader(LibraryLoader &&other) noexcept;
  LibraryLoader &operator=(LibraryLoader &&other) noexcept;

  // No copying
  LibraryLoader(const LibraryLoader &) = delete;
  LibraryLoader &operator=(const LibraryLoader &) = delete;

  // Get a symbol (type-safe)
  template <typename Func>
  GWSResult<Func> GetLibrarySymbol(const std::string &name) const;

  ~LibraryLoader();

private:
  bool m_isLoaded;
  void *m_lib;
  std::string m_libPath;
};

// Template method definition remains here
template <typename Func>
GWSResult<Func> LibraryLoader::GetLibrarySymbol(const std::string &name) const {
  if (!m_lib) {
    GWS_ERROR(GWSErrorCode::LibraryNotFound,
              "Cannot get symbol from unloaded library",
              "Library: " + m_libPath + ", Symbol: " + name);
    return GWSResult<Func>(GWSErrorCode::LibraryNotFound);
  }

  void *symbol = dlsym(m_lib, name.c_str());
  if (const char *error = dlerror()) {
    GWS_ERROR(GWSErrorCode::SymbolNotFound, "Symbol not found: " + name,
              "Library: " + m_libPath + ", Error: " + error);
    return GWSResult<Func>(GWSErrorCode::SymbolNotFound);
  }

  return GWSResult<Func>(reinterpret_cast<Func>(symbol));
}

} // namespace GloryWindowSystem
