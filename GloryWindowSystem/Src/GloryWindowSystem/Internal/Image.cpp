#include "GloryWindowSystem/Internal/Image.hpp"
#include <stdexcept>

namespace GloryWindowSystem {

// Fix constructor to use consistent parameter order (width, height)
GWSImage::GWSImage(int32_t width, int32_t height)
    : width(width), height(height), owns_data_(true) {

  pixels_data_.resize(height * width * 4);
  pixels = pixels_data_.data();
}

GWSImage::GWSImage(int32_t width, int32_t height, std::vector<uint8_t> &&data)
    : width(width), height(height), owns_data_(true) {

  if (data.size() != static_cast<size_t>(width * height * 4))
    throw std::invalid_argument("Data size doesn't match dimensions");

  pixels_data_ = std::move(data);
  pixels = pixels_data_.data();
}

GWSImage::GWSImage(int32_t width, int32_t height, uint8_t *data)
    : width(width), height(height), pixels(data), owns_data_(false) {}

GWSImage::GWSImage(GWSImage &other)
    : width(other.width), height(other.height), owns_data_(true) {
  pixels_data_ = other.pixels_data_;
  pixels = pixels_data_.data();
}

GWSImage::GWSImage(GWSImage &&other)
    : width(other.width), height(other.height),
      pixels_data_(std::move(other.pixels_data_)),
      owns_data_(other.owns_data_) {
  if (other.owns_data_)
    pixels = pixels_data_.data();
  else
    pixels = other.pixels;

  other.owns_data_ = false;
}

GWSImage &GWSImage::operator=(GWSImage &other) {
  if (this != &other) {
    height = other.height;
    width = other.width;
    pixels_data_ = other.pixels_data_;
    pixels = pixels_data_.data();
    owns_data_ = true;
  }
  return *this;
}

GWSImage &GWSImage::operator=(GWSImage &&other) {
  if (this != &other) {
    height = other.height;
    width = other.width;
    pixels_data_ = std::move(other.pixels_data_);
    owns_data_ = other.owns_data_;
    pixels = other.owns_data_ ? pixels_data_.data() : other.pixels;
  }
  other.owns_data_ = false;
  return *this;
}

std::size_t GWSImage::PixelCount() const noexcept {
  return static_cast<std::size_t>(width * height);
}

std::size_t GWSImage::DataSize() const noexcept { return PixelCount() * 4; }

uint32_t GWSImage::Pixel::ToBgra() const {
  const uint8_t premul_b = (b * a * 257) >> 16;
  const uint8_t premul_g = (g * a * 257) >> 16;
  const uint8_t premul_r = (r * a * 257) >> 16;

  return (a << 24) | (premul_r << 16) | (premul_g << 8) | premul_b;
}

void GWSImage::SetPixel(uint32_t x, uint32_t y, Pixel p) {
  if (x >= width || y >= height)
    throw std::out_of_range("Pixel coordinates out of bounds");
  if (!owns_data_)
    throw std::runtime_error("Cannot modify non-owned image data");

  PixelArray()[y * width + x] = p;
}

// Fixed GetPixel to use correct data source
GWSImage::Pixel GWSImage::GetPixel(int32_t x, int32_t y) const {
  if (x >= width || y >= height)
    throw std::out_of_range("Pixel coordinates out of bounds");

  uint32_t pos = (width * y + x) * 4;
  return {pixels[pos], pixels[pos + 1], pixels[pos + 2], pixels[pos + 3]};
}

void GWSImage::Fill(Pixel p) {
  if (!owns_data_)
    throw std::runtime_error("Cannot modify non-owned image data");

  Pixel *data = PixelArray();
  for (size_t i = 0; i < PixelCount(); ++i)
    data[i] = p;
}

// Fixed CreateSolid to use consistent parameter order
GWSImage GWSImage::CreateSolid(int32_t width, int32_t height, Pixel p) {
  GWSImage img(width, height);
  img.Fill(p);
  return img;
}

void GWSImage::PremultiplyAlpha() {
  if (!owns_data_)
    throw std::runtime_error("Cannot modify non-owned image data");

  Pixel *data = PixelArray();
  for (size_t i = 0; i < PixelCount(); ++i) {
    Pixel &p = data[i];
    p.r = (p.r * p.a) / 255;
    p.g = (p.g * p.a) / 255;
    p.b = (p.b * p.a) / 255;
  }
}

void GWSImage::CopyToBgra(void *buffer) const {
  const Pixel *source = PixelArray();
  uint32_t *dest = reinterpret_cast<uint32_t *>(buffer);
  for (std::size_t i = 0; i < PixelCount(); ++i)
    dest[i] = source[i].ToBgra();
}

GWSImage::Pixel *GWSImage::PixelArray() {
  if (!owns_data_)
    throw std::runtime_error(
        "Cannot get writable pixel array for non-owned data");
  return reinterpret_cast<Pixel *>(pixels);
}

// Fixed const version to have correct error message
const GWSImage::Pixel *GWSImage::PixelArray() const {
  return reinterpret_cast<const Pixel *>(pixels);
}

} // namespace GloryWindowSystem