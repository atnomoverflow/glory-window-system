#include <GloryWindowSystem/Platform/Wayland/WaylandObjects.hpp>

GloryWindowSystem::ShmBuffer::ShmBuffer() : data_(nullptr), size_(0), fd_(-1) {}
GloryWindowSystem::ShmBuffer::~ShmBuffer() { Clean(); }
GloryWindowSystem::ShmBuffer::ShmBuffer(ShmBuffer &&other) noexcept
    : data_(other.data_), size_(other.size_), fd_(other.fd_),
      buffer_(std::move(other.buffer_)) {
  other.data_ = nullptr;
  other.size_ = 0;
  other.fd_ = -1;
}

GloryWindowSystem::ShmBuffer &
GloryWindowSystem::ShmBuffer::operator=(ShmBuffer &&other) noexcept {
  if (this != &other) {
    Clean();
    data_ = other.data_;
    size_ = other.size_;
    fd_ = other.fd_;
    buffer_ = std::move(other.buffer_);
    other.data_ = nullptr;
    other.size_ = 0;
    other.fd_ = -1;
  }
  return *this;
}
bool GloryWindowSystem::ShmBuffer::Create(int width, int height, wl_shm *shm) {
  Clean();

  const int stride = width * 4;
  size_ = stride * height;

  fd_ = CreateShmFile();
  if (fd_ < 0) {
    return false;
  }

  if (ftruncate(fd_, size_) < 0) {
    Clean();
    return false;
  }

  data_ = mmap(nullptr, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
  if (data_ == MAP_FAILED) {
    Clean();
    return false;
  }

  wl_shm_pool *pool = wl_shm_create_pool(shm, fd_, size_);
  if (!pool) {
    Clean();
    return false;
  }

  wl_buffer *buf = wl_shm_pool_create_buffer(pool, 0, width, height, stride,
                                             WL_SHM_FORMAT_ARGB8888);
  wl_shm_pool_destroy(pool);

  if (!buf) {
    Clean();
    return false;
  }

  buffer_.reset(buf);
  return true;
}

void *GloryWindowSystem::ShmBuffer::Data() const { return data_; }
size_t GloryWindowSystem::ShmBuffer::Size() const { return size_; }
wl_buffer *GloryWindowSystem::ShmBuffer::Buffer() const {
  return buffer_.get();
}
