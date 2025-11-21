#pragma once

#include <memory>
#include <utility>

namespace lab {

template <typename T>
struct Stack<T>::Node {
  T value;
  Node* next = nullptr;

  template <typename... Args>
  explicit Node(Args&&... args) : value(std::forward<Args>(args)...) {}
};

template <typename T>
Stack<T>::Stack(std::pmr::memory_resource* memoryResource)
    : alloc_(memoryResource), head_(nullptr), size_(0) {}

template <typename T>
Stack<T>::~Stack() noexcept {
  Clear();
}

template <typename T>
Stack<T>::Stack(Stack&& other) noexcept
    : alloc_(other.alloc_.resource()), head_(other.head_), size_(other.size_) {
  other.head_ = nullptr;
  other.size_ = 0;
}

template <typename T>
template <typename... Args>
typename Stack<T>::Node* Stack<T>::AllocateNode(Args&&... args) {
  Node* node = std::allocator_traits<NodeAlloc>::allocate(alloc_, 1);
  std::allocator_traits<NodeAlloc>::construct(alloc_, node, std::forward<Args>(args)...);
  return node;
}

template <typename T>
void Stack<T>::DestroyNode(Node* node) {
  std::allocator_traits<NodeAlloc>::destroy(alloc_, node);
  std::allocator_traits<NodeAlloc>::deallocate(alloc_, node, 1);
}

template <typename T>
void Stack<T>::Push(const T& value) {
  Node* node = AllocateNode(value);
  node->next = head_;
  head_ = node;
  ++size_;
}

template <typename T>
void Stack<T>::Push(T&& value) {
  Node* node = AllocateNode(std::move(value));
  node->next = head_;
  head_ = node;
  ++size_;
}

template <typename T>
template <typename... Args>
void Stack<T>::Emplace(Args&&... args) {
  Node* node = AllocateNode(std::forward<Args>(args)...);
  node->next = head_;
  head_ = node;
  ++size_;
}

template <typename T>
void Stack<T>::Pop() {
  if (!head_) return;
  Node* tmp = head_;
  head_ = head_->next;
  DestroyNode(tmp);
  --size_;
}

template <typename T>
void Stack<T>::Clear() noexcept {
  while (head_) Pop();
}

template <typename T>
T& Stack<T>::Top() {
  return head_->value;
}

template <typename T>
const T& Stack<T>::Top() const {
  return head_->value;
}

template <typename T>
bool Stack<T>::Empty() const noexcept {
  return size_ == 0;
}

template <typename T>
std::size_t Stack<T>::Size() const noexcept {
  return size_;
}


template <typename T>
class Stack<T>::Iterator {
  Node* current = nullptr;

 public:
  typedef std::forward_iterator_tag iterator_category;
  typedef T value_type;
  typedef std::ptrdiff_t difference_type;
  typedef T* pointer;
  typedef T& reference;

  Iterator() noexcept = default;
  explicit Iterator(Node* node) noexcept : current(node) {}

  reference operator*() const { return current->value; }
  pointer operator->() const { return &current->value; }

  Iterator& operator++() {
    current = current->next;
    return *this;
  }

  Iterator operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
  }

  bool operator==(const Iterator& other) const { return current == other.current; }
  bool operator!=(const Iterator& other) const { return current != other.current; }
};

template <typename T>
typename Stack<T>::Iterator Stack<T>::begin() noexcept {
  return Iterator(head_);
}

template <typename T>
typename Stack<T>::Iterator Stack<T>::end() noexcept {
  return Iterator(nullptr);
}

}  // namespace lab
