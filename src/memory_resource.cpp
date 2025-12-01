#include <cstdlib>
#include <iostream>

#include "memory_resource.hpp"


namespace lab {

void* MyMemoryResource::do_allocate(std::size_t bytes, std::size_t /*alignment*/) {
  auto it = free_blocks_.lower_bound(bytes);
  if (it != free_blocks_.end()) {
    void* ptr = it->second;
    free_blocks_.erase(it);
    allocations_[ptr] = bytes;
    return ptr;
  }

  void* ptr = std::malloc(bytes);
  if (!ptr) throw std::bad_alloc();
  allocations_[ptr] = bytes;
  return ptr;
}

void MyMemoryResource::do_deallocate(void* ptr, std::size_t bytes, std::size_t /*alignment*/) {
  auto it = allocations_.find(ptr);
  if (it != allocations_.end()) {
    allocations_.erase(it);
    free_blocks_.insert({bytes, ptr});
  }
}

bool MyMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
  return this == &other;
}

MyMemoryResource::~MyMemoryResource() noexcept {
  // Освобождение всех оставшихся блоков
  for (auto& [ptr, size] : allocations_) {
    std::free(ptr);
  }
  for (auto& [size, ptr] : free_blocks_) {
    std::free(ptr);
  }
  allocations_.clear();
  free_blocks_.clear();
}

}  // namespace lab
