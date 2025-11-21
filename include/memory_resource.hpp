#pragma once

#include <memory_resource>
#include <map>
#include <cstddef>

namespace lab {

class MyMemoryResource : public std::pmr::memory_resource {
 public:
  MyMemoryResource() = default;
  ~MyMemoryResource() noexcept override;

 protected:
  void* do_allocate(std::size_t bytes, std::size_t alignment) override;
  void do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) override;
  bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

 private:
  std::map<void*, std::size_t> allocations_;

  std::multimap<std::size_t, void*> free_blocks_;
};

}  // namespace lab
