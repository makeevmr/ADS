#pragma once

#include <cstddef>

namespace NAds::NDs::NQueue {

////////////////////////////////////////////////////////////////////////////////////////////////////

// Queue implementation on a ring buffer using stack.
// TODO:
// - don't handle front on empty queue as error, should be UB.
template <typename T, std::size_t N>
requires(N > 0)
class TRingBufferQueue {
public:
  using TReference = T&;
  using TConstReference = const T&;

  TRingBufferQueue() noexcept;

  TRingBufferQueue(const TRingBufferQueue<T, N>& other);

  TRingBufferQueue& operator=(const TRingBufferQueue<T, N>& other);

  TRingBufferQueue(TRingBufferQueue<T, N>&& other) noexcept;

  TRingBufferQueue& operator=(TRingBufferQueue<T, N>&& other) noexcept;

  ~TRingBufferQueue();

  // Element access
  [[nodiscard]] TReference front();

  [[nodiscard]] TConstReference front() const;

  [[nodiscard]] TReference back();

  [[nodiscard]] TConstReference back() const;

  // Capacity
  [[nodiscard]] bool empty() const noexcept;

  [[nodiscard]] std::size_t getSize() const noexcept;

  void pop();

  void push(const T& value);

  void push(T&& value);

private:
  T Data_[N];
  std::size_t Size_;
  std::size_t TopPointer_;
  std::size_t BackPointer_;
};

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NAds::NDs::NQueue

#define ADS_DS_QUEUE_RING_BUFFER_QUEUE_INL_HPP_
#include "ring_buffer_queue-inl.hpp"
#undef ADS_DS_QUEUE_RING_BUFFER_QUEUE_INL_HPP_
