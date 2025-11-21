#pragma once

#include <memory_resource>
#include <cstddef>
#include <iterator>

namespace lab {

template <typename T>
class Stack {
 public:
  typedef T ValueType;

 private:
  struct Node;
  typedef std::pmr::polymorphic_allocator<Node> NodeAlloc;

  NodeAlloc alloc_;
  Node* head_ = nullptr;
  std::size_t size_ = 0;

  template <typename... Args>
  Node* AllocateNode(Args&&... args);

  void DestroyNode(Node* node);

 public:
  explicit Stack(std::pmr::memory_resource* memoryResource = std::pmr::get_default_resource());
  ~Stack() noexcept;

  Stack(const Stack&) = delete;
  Stack& operator=(const Stack&) = delete;

  Stack(Stack&& other) noexcept;
  Stack& operator=(Stack&& other) = delete;

  void Push(const T& value);
  void Push(T&& value);

  template <typename... Args>
  void Emplace(Args&&... args);

  void Pop();
  void Clear() noexcept;

  T& Top();
  const T& Top() const;

  bool Empty() const noexcept;
  std::size_t Size() const noexcept;

  class Iterator;
  Iterator begin() noexcept;
  Iterator end() noexcept;

  Iterator begin() const noexcept;
  Iterator end() const noexcept;
};

}  // namespace lab

#include "Stack.ipp"
