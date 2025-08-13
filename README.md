# GloryWindowSystem

A modern C++ windowing library with native Wayland support for creating and managing application windows on Linux desktop environments.

![screenshot](assets/example.png)


## Features

- **Native Wayland Support**: Direct integration with Wayland compositor protocol
- **Window Management**: Create, resize, and manage application windows
- **Flexible Window Configuration**: Customizable window properties through hints system
- **Modern C++ API**: Clean, type-safe interface using modern C++ standards
- **Cross-Platform Ready**: Designed with extensibility for future platform support

## Quick Start

### Basic Window Creation

```cpp
#include "GloryWindowSystem.h"

int main() {
    // Initialize the window manager
    if (!WindowManager::Initialize()) {
        std::cerr << "Failed to initialize window manager" << std::endl;
        return -1;
    }

    // Create window with custom size
    GloryWindowSystem::WindowHints hints;
    hints.setWindowSize(800, 600);

    auto window = WindowManager::CreateWindow("My Application", hints);
    if (!window) {
        std::cerr << "Failed to create window!" << std::endl;
        WindowManager::Terminate();
        return -1;
    }

    // Show the window
    window->Show();

    // Main application loop
    while (!window->ShouldClose()) {
        WindowManager::PollEvents();
        
        // Your application logic here
        
        window->SwapBuffers(); // If using graphics
    }

    // Cleanup
    WindowManager::Terminate();
    return 0;
}
```

### Getting Window Properties

```cpp
// Get current window dimensions
uint32_t width, height;
window->GetSize(width, height);
std::cout << "Window size: " << width << "x" << height << std::endl;

// Check window state
if (window->IsVisible()) {
    std::cout << "Window is currently visible" << std::endl;
}
```

## Requirements

### System Requirements
- Linux with Wayland compositor support
- C++17 compatible compiler (GCC 7+ or Clang 5+)
- Premake5 (for building)

### Dependencies
- Wayland client libraries (`libwayland-client`)
- Wayland protocols (`wayland-protocols`)
- Additional dependencies may include:
  - `libxkbcommon` (keyboard handling)
  - Graphics libraries (OpenGL ES, Vulkan, etc.)

### Installation (Ubuntu/Debian)
```bash
sudo apt install libwayland-dev wayland-protocols libxkbcommon-dev
```

### Installation (Fedora)
```bash
sudo dnf install wayland-devel wayland-protocols-devel libxkbcommon-devel
```

## Building

### Using Premake5

```bash
# Clone the repository
git clone <repository-url>
cd GloryWindowSystem

# Generate build files (choose your preferred build system)
premake5 gmake2    # For GNU Make
premake5 vs2022    # For Visual Studio 2022
premake5 xcode4    # For Xcode

./genrate.sh // TODO: make it a prebuild
make config=release -j$(nproc)
```

### Integration in Your Project

#### As a Submodule
```lua
-- In your premake5.lua
include "vendor/GloryWindowSystem"

project "YourProject"
    kind "ConsoleApp"
    
    links {
        "GloryWindowSystem"
    }
    
    includedirs {
        "vendor/GloryWindowSystem/include"
    }
```

#### Manual Integration
```lua
project "YourProject"
    includedirs {
        "/path/to/glory/include"
    }
    
    libdirs {
        "/path/to/glory/lib"
    }
    
    links {
        "GloryWindowSystem",
        "wayland-client",
        "xkbcommon"
    }
```

## API Overview

### Core Classes

#### `WindowManager`
Static class managing the global window system state.
- `Initialize()` - Initialize the window system
- `Terminate()` - Clean up resources
- `CreateWindow()` - Create new windows
- `PollEvents()` - Process window system events

#### `WindowHints`
Configuration object for window creation.
```cpp
GloryWindowSystem::WindowHints hints;
hints.setWindowSize(1024, 768);
hints.setTitle("My Window");
hints.setResizable(true);
```

#### `WaylandWindow`
Main window class for Wayland-based windows.
- `Show()` / `Hide()` - Control window visibility
- `GetSize()` - Retrieve window dimensions
- `SetSize()` - Change window size
- `ShouldClose()` - Check if window should be closed

## Examples

### Full Application Template

```cpp
#include <iostream>
#include <chrono>
#include <thread>
#include "GloryWindowSystem.h"

class Application {
public:
    int Run() {
        if (!Initialize()) return -1;
        
        MainLoop();
        
        Cleanup();
        return 0;
    }

private:
    bool Initialize() {
        if (!WindowManager::Initialize()) {
            std::cerr << "Failed to initialize WindowManager" << std::endl;
            return false;
        }

        GloryWindowSystem::WindowHints hints;
        hints.setWindowSize(1200, 800);
        
        m_window = WindowManager::CreateWindow("Glory Application", hints);
        if (!m_window) {
            std::cerr << "Failed to create window" << std::endl;
            return false;
        }

        m_window->Show();
        return true;
    }

    void MainLoop() {
        while (!m_window->ShouldClose()) {
            WindowManager::PollEvents();
            
            Update();
            Render();
            
            // Prevent excessive CPU usage
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    }

    void Update() {
        // Application logic
    }

    void Render() {
        // Rendering code
        if (m_window) {
            m_window->SwapBuffers();
        }
    }

    void Cleanup() {
        m_window.reset();
        WindowManager::Terminate();
    }

    std::unique_ptr<GloryWindowSystem::WaylandWindow> m_window;
};

int main() {
    Application app;
    return app.Run();
}
```

**Note**: This library is actively developed. APIs may change between versions. Check the changelog before upgrading.