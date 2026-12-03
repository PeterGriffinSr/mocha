#pragma once

#include <cstddef>
#include <memory>
#include <memory_resource>
#include <utility>

class Arena {
public:
  static constexpr std::size_t kInitialSize = std::size_t{1} << 20;

  Arena() = default;
  Arena(const Arena &) = delete;
  Arena &operator=(const Arena &) = delete;

  [[nodiscard]] std::pmr::memory_resource *resource() { return &resource_; }

  template <typename T, typename... Args>
  [[nodiscard]] T *make(Args &&...args) {
    return std::pmr::polymorphic_allocator<>{&resource_}.new_object<T>(
        std::forward<Args>(args)...);
  }

private:
  std::unique_ptr<std::byte[]> buffer_ =
      std::make_unique_for_overwrite<std::byte[]>(kInitialSize);
  std::pmr::monotonic_buffer_resource resource_{buffer_.get(), kInitialSize};
};