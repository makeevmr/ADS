#pragma once

#include <cstddef>

namespace NAds::NDs::NQueue {

////////////////////////////////////////////////////////////////////////////////////////////////////

// Queue implementation on heap
// TODO:
// - don't handle front on empty queue, should be UB.
// - add constructor with no arguments
template <typename T>
class TDynamicQueue {
public:
  using TReference = T&;
  using TConstReference = const T&;

  explicit TDynamicQueue<T, 0>(std::size_t capacity);

  TDynamicQueue(const TDynamicQueue<T>& other);

  TDynamicQueue& operator=(const TDynamicQueue<T>& other);

  TDynamicQueue(TDynamicQueue<T>&& other) noexcept;

  TDynamicQueue& operator=(TDynamicQueue<T>&& other) noexcept;

  ~TDynamicQueue();

  // Element access
  [[nodiscard]] TReference front();

  [[nodiscard]] TConstReference front() const;

  [[nodiscard]] TReference back();

  [[nodiscard]] TConstReference back() const;

  // Capacity
  [[nodiscard]] bool empty() const noexcept;

  [[nodiscard]] std::size_t size() const noexcept;

  // Modifiers
  void pop();

  void push(const T& value);

  void push(T&& value);

private:
  void swap(TDynamicQueue<T>& other) noexcept;

  void free(std::size_t destructor_calls) noexcept;

  void uninitializedCopy(const TDynamicQueue<T>& other);

  void resize();

  T* Data_;
  std::size_t Size_;
  std::size_t Capacity_;
  std::size_t TopPointer_;
  std::size_t BackPointer_;
};

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NAds::NDs::NQueue

#define ADS_DS_QUEUE_DYNAMIC_QUEUE_INL_HPP_
#include "dynamic_queue-inl.hpp"
#undef ADS_DS_QUEUE_DYNAMIC_QUEUE_INL_HPP_
