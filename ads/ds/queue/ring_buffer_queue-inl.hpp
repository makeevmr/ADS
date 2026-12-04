#ifndef ADS_DS_QUEUE_RING_BUFFER_QUEUE_INL_HPP_
#error "Direct inclusion of this file is not allowed, include ring_buffer_queue.hpp"
// For the sake of sane code completion.
#include "ring_buffer_queue.hpp"
#endif

#include <stdexcept>

namespace NAds::NDs::NQueue {

////////////////////////////////////////////////////////////////////////////////////////////////////

template <typename T, std::size_t N>
requires(N > 0)
TRingBufferQueue<T, N>::TRingBufferQueue() noexcept
    : Size_(0),
      TopPointer_(0),
      BackPointer_(0) {}

template <typename T, std::size_t N>
requires(N > 0)
TRingBufferQueue<T, N>::TRingBufferQueue(const TRingBufferQueue<T, N>& other) = default;

template <typename T, std::size_t N>
requires(N > 0)
TRingBufferQueue<T, N>::TRingBufferQueue& TRingBufferQueue<T, N>::operator=(
    const TRingBufferQueue<T, N>& other) = default;

template <typename T, std::size_t N>
requires(N > 0)
TRingBufferQueue<T, N>::TRingBufferQueue(TRingBufferQueue<T, N>&& other) noexcept = default;

template <typename T, std::size_t N>
requires(N > 0)
TRingBufferQueue<T, N>::TRingBufferQueue& TRingBufferQueue<T, N>::operator=(
    TRingBufferQueue<T, N>&& other) noexcept = default;

template <typename T, std::size_t N>
requires(N > 0)
TRingBufferQueue<T, N>::~TRingBufferQueue() = default;

template <typename T, std::size_t N>
requires(N > 0)
[[nodiscard]] TRingBufferQueue<T, N>::TReference TRingBufferQueue<T, N>::front() {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  return Data_[TopPointer_];
}

template <typename T, std::size_t N>
requires(N > 0)
[[nodiscard]] TRingBufferQueue<T, N>::TConstReference TRingBufferQueue<T, N>::front() const {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  return Data_[TopPointer_];
}

template <typename T, std::size_t N>
requires(N > 0)
[[nodiscard]] TRingBufferQueue<T, N>::TReference TRingBufferQueue<T, N>::back() {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  std::size_t index = BackPointer_ == 0 ? N - 1 : BackPointer_ - 1;
  return Data_[index];
}

template <typename T, std::size_t N>
requires(N > 0)
[[nodiscard]] TRingBufferQueue<T, N>::TConstReference TRingBufferQueue<T, N>::back() const {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  std::size_t index = BackPointer_ == 0 ? N - 1 : BackPointer_ - 1;
  return Data_[index];
}

template <typename T, std::size_t N>
requires(N > 0)
[[nodiscard]] bool TRingBufferQueue<T, N>::empty() const noexcept {
  return Size_ == 0;
}

template <typename T, std::size_t N>
requires(N > 0)
[[nodiscard]] std::size_t TRingBufferQueue<T, N>::getSize() const noexcept {
  return Size_;
}

template <typename T, std::size_t N>
requires(N > 0)
void TRingBufferQueue<T, N>::pop() {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  ++TopPointer_ %= N;
  --Size_;
}

template <typename T, std::size_t N>
requires(N > 0)
void TRingBufferQueue<T, N>::push(const T& value) {
  Data_[BackPointer_] = value;
  if (Size_ == N) {
    ++TopPointer_ %= N;
    ++BackPointer_ %= N;
  } else {
    ++BackPointer_ %= N;
    ++Size_;
  }
}

template <typename T, std::size_t N>
requires(N > 0)
void TRingBufferQueue<T, N>::push(T&& value) {
  Data_[BackPointer_] = std::move(value);
  if (Size_ == N) {
    ++TopPointer_ %= N;
    ++BackPointer_ %= N;
  } else {
    ++BackPointer_ %= N;
    ++Size_;
  }
}

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NAds::NDs::NQueue
