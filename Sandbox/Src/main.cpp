#include <GloryWindowSystem/WindowHints.hpp>
#include <GloryWindowSystem/WindowSystemManager.hpp>
#include <GloryWindowSystem/Internal/Image.hpp>
#include <thread>
#include <chrono>
#include <iostream>

using namespace GloryWindowSystem;

void DrawRectangleOnImage(GWSImage& image, int x, int y, int width, int height, 
                         const GWSImage::Pixel& color) {
    // Clamp rectangle bounds to image dimensions
    int x1 = std::max(0, x);
    int y1 = std::max(0, y);
    int x2 = std::min(static_cast<int>(image.width), x + width);
    int y2 = std::min(static_cast<int>(image.height), y + height);
    
    // Draw the rectangle pixel by pixel
    for (int py = y1; py < y2; py++) {
        for (int px = x1; px < x2; px++) {
            image.SetPixel(px, py, color);
        }
    }
}

void DrawBorderRectangle(GWSImage &image, int x, int y, int width, int height,
                         const GWSImage::Pixel &color, int borderWidth = 1) {
  // Method 1: Draw each border segment without overlapping corners
  // Top border (full width)
  DrawRectangleOnImage(image, x, y, width, borderWidth, color);
  
  // Bottom border (full width) 
  DrawRectangleOnImage(image, x, y + height - borderWidth, width, borderWidth, color);
  
  // Left border (excluding corners to avoid overlap)
  DrawRectangleOnImage(image, x, y + borderWidth, borderWidth, height - 2 * borderWidth, color);
  
  // Right border (excluding corners to avoid overlap)
  DrawRectangleOnImage(image, x + width - borderWidth, y + borderWidth, borderWidth, height - 2 * borderWidth, color);
}

// Alternative Method 2: More robust border drawing
void DrawBorderRectangleRobust(GWSImage &image, int x, int y, int width, int height,
                              const GWSImage::Pixel &color, int borderWidth = 1) {
  // Clamp to image bounds
  int x1 = std::max(0, x);
  int y1 = std::max(0, y);
  int x2 = std::min(static_cast<int>(image.width), x + width);
  int y2 = std::min(static_cast<int>(image.height), y + height);
  
  // Ensure we have valid dimensions
  if (x2 <= x1 || y2 <= y1 || borderWidth <= 0) {
    return;
  }
  
  // Draw border pixel by pixel for maximum control
  for (int py = y1; py < y2; py++) {
    for (int px = x1; px < x2; px++) {
      // Check if pixel is within border area
      bool isTopBorder = (py < y1 + borderWidth);
      bool isBottomBorder = (py >= y2 - borderWidth);
      bool isLeftBorder = (px < x1 + borderWidth);
      bool isRightBorder = (px >= x2 - borderWidth);
      
      // Draw pixel if it's on any border
      if (isTopBorder || isBottomBorder || isLeftBorder || isRightBorder) {
        image.SetPixel(px, py, color);
      }
    }
  }
}

// Alternative Method 3: Draw as 4 separate rectangles with proper calculations
void DrawBorderRectangleMethod3(GWSImage &image, int x, int y, int width, int height,
                               const GWSImage::Pixel &color, int borderWidth = 1) {
  // Ensure borderWidth doesn't exceed half the dimensions
  int effectiveBorderWidth = std::min(borderWidth, std::min(width/2, height/2));
  
  if (effectiveBorderWidth <= 0) return;
  
  // Top border
  DrawRectangleOnImage(image, x, y, width, effectiveBorderWidth, color);
  
  // Bottom border  
  DrawRectangleOnImage(image, x, y + height - effectiveBorderWidth, width, effectiveBorderWidth, color);
  
  // Left border (full height to ensure continuity)
  DrawRectangleOnImage(image, x, y, effectiveBorderWidth, height, color);
  
  // Right border (full height to ensure continuity)
  DrawRectangleOnImage(image, x + width - effectiveBorderWidth, y, effectiveBorderWidth, height, color);
}

// Modified main function with better border drawing
int main() {
  if (!WindowManager::Init()) {
    std::cerr << "Failed to initialize window system!" << std::endl;
    return -1;
  }

  std::cout << "Window system initialized successfully!" << std::endl;

  // Create a window using hints
  GloryWindowSystem::WindowHints hints;
  hints.setWindowSize(1028, 938);

  auto window = WindowManager::CreateWindow("My Wayland Window with Images", hints);
  if (!window) {
    std::cerr << "Failed to create window!" << std::endl;
    WindowManager::Terminate();
    return -1;
  }

  std::cout << "Window created successfully!" << std::endl;

  // Define some colors using the Pixel struct
  GWSImage::Pixel black = {0, 0, 0, 255};       // Black background
  GWSImage::Pixel red = {255, 0, 0, 255};       // Red rectangle
  GWSImage::Pixel green = {0, 255, 0, 255};     // Green rectangle
  GWSImage::Pixel blue = {0, 0, 255, 255};      // Blue rectangle
  GWSImage::Pixel yellow = {255, 255, 0, 255};  // Yellow border
  GWSImage::Pixel white = {255, 255, 255, 255}; // Fully opaque white for better visibility

  std::cout << "Starting event loop..." << std::endl;

  bool firstFrame = true;
  int frameCount = 0;
  while (!window->ShouldClose()) {
    frameCount++;

    // Process Wayland events first
    window->PollEvents();

    // Get window dimensions
    uint32_t windowWidth = 0, windowHeight = 0;
    window->GetSize(&windowWidth, &windowHeight);

    // Get framebuffer dimensions
    int fbWidth = 0, fbHeight = 0;
    window->GetFramebufferDimensions(&fbWidth, &fbHeight);

    if (firstFrame || frameCount % 60 == 0) {
      std::cout << "Frame " << frameCount << " - Window size: " << windowWidth
                << "x" << windowHeight << std::endl;
      std::cout << "Framebuffer size: " << fbWidth << "x" << fbHeight << std::endl;
      firstFrame = false;
    }

    // Use framebuffer dimensions if available
    uint32_t drawWidth = (fbWidth > 0) ? static_cast<uint32_t>(fbWidth) : windowWidth;
    uint32_t drawHeight = (fbHeight > 0) ? static_cast<uint32_t>(fbHeight) : windowHeight;

    // Skip drawing if dimensions are invalid
    if (drawWidth <= 0 || drawHeight <= 0) {
      std::this_thread::sleep_for(std::chrono::milliseconds(16));
      continue;
    }

    void *framebuffer = window->GetFramebuffer();
    if (framebuffer) {
      try {
        // Create an image with the drawing dimensions
        GWSImage canvas(drawWidth, drawHeight);

        // Fill with black background
        canvas.Fill(black);

        // Draw some filled rectangles
        DrawRectangleOnImage(canvas, 50, 50, 100, 100, red);    // Top-left red square
        DrawRectangleOnImage(canvas, 200, 100, 150, 80, green); // Green rectangle
        DrawRectangleOnImage(canvas, 100, 200, 200, 50, blue);  // Blue rectangle

        // Draw a large yellow border around the entire canvas (with margin)
        DrawBorderRectangleMethod3(canvas, 10, 10, drawWidth - 20, drawHeight - 20, yellow, 5);

        // Draw some white borders around the colored rectangles using different methods
        DrawBorderRectangle(canvas, 45, 45, 110, 110, white, 5);           // Around red square - fixed method
        DrawBorderRectangleRobust(canvas, 195, 95, 160, 90, white, 3);     // Around green - robust method  
        DrawBorderRectangleMethod3(canvas, 95, 195, 210, 60, white, 2);    // Around blue - method 3

        // Copy the image data to the framebuffer
        canvas.CopyToBgra(framebuffer);
        window->SwapBuffers();
        
      } catch (const std::exception &e) {
        std::cerr << "Error creating/drawing image: " << e.what() << std::endl;

        // Fallback: draw directly to framebuffer
        uint32_t *pixels = static_cast<uint32_t *>(framebuffer);
        uint32_t totalPixels = drawWidth * drawHeight;

        // Fill with red color (ARGB format: 0xFFFF0000)
        for (uint32_t i = 0; i < totalPixels; i++) {
          pixels[i] = 0xFFFF0000; // Solid red
        }
        window->SwapBuffers();
      }
    }

    // Maintain ~60 FPS
    std::this_thread::sleep_for(std::chrono::milliseconds(16)); // Changed to 16ms for proper 60fps
  }

  std::cout << "Cleaning up..." << std::endl;
  WindowManager::Terminate();
  return 0;
}