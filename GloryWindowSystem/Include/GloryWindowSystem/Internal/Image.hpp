#pragma once
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace GloryWindowSystem {
class GWSImage {
public:
  struct Pixel {
    uint8_t r, g, b, a;
    uint32_t ToBgra() const;
  };

  int32_t width;
  int32_t height;
  uint8_t *pixels;

  GWSImage(int32_t height, int32_t width);
  GWSImage(int32_t height, int32_t width, std::vector<uint8_t> &&data);
  GWSImage(int32_t width, int32_t height, uint8_t *data);
  GWSImage(GWSImage &other);             // copy constructor
  GWSImage(GWSImage &&other);            // move constructor
  GWSImage &operator=(GWSImage &other);  // copy assignment
  GWSImage &operator=(GWSImage &&other); // move assignment

  std::size_t PixelCount() const noexcept;
  std::size_t DataSize() const noexcept;

  void SetPixel(uint32_t x, uint32_t y, Pixel p);
  Pixel GetPixel(int32_t x, int32_t y) const;
  void Fill(Pixel p);
  static GWSImage CreateSolid(int32_t height, int32_t width, Pixel p);
  void PremultiplyAlpha();
  void CopyToBgra(void *buffer) const;

private:
  std::vector<uint8_t> pixels_data_;
  bool owns_data_;

  Pixel *PixelArray();
  const Pixel *PixelArray() const;
};

} // namespace GloryWindowSystem