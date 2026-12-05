#ifndef ADS_DS_QUEUE_STACK_QUEUE_INL_HPP_
#error "Direct inclusion of this file is not allowed, include stack_queue.hpp"
// For the sake of sane code completion.
#include "stack_queue.hpp"
#endif

#include <stdexcept>

namespace NAds::NDs::NQueue {

////////////////////////////////////////////////////////////////////////////////////////////////////

template <typename T>
TStackQueue<T>::TStackQueue(const TSizeType& capacity)
    : Size_(0),
      PushStack_(NAds::NDs::NStack::TStack<T>(capacity)),
      PopStack_(NAds::NDs::NStack::TStack<T>(capacity)) {}

template <typename T>
TStackQueue<T>::TStackQueue(const TStackQueue<T>& other) = default;

template <typename T>
TStackQueue<T>::TStackQueue& TStackQueue<T>::operator=(const TStackQueue<T>& other) = default;

template <typename T>
TStackQueue<T>::TStackQueue(TStackQueue<T>&& other) noexcept = default;

template <typename T>
TStackQueue<T>::TStackQueue& TStackQueue<T>::operator=(TStackQueue<T>&& other) noexcept = default;

template <typename T>
TStackQueue<T>::~TStackQueue() = default;

template <typename T>
[[nodiscard]] TStackQueue<T>::TReference TStackQueue<T>::front() {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  if (PopStack_.empty()) {
    return PushStack_.bottom();
  }
  return PopStack_.top();
}

template <typename T>
[[nodiscard]] TStackQueue<T>::TConstReference TStackQueue<T>::front() const {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  if (PopStack_.empty()) {
    return PushStack_.bottom();
  }
  return PopStack_.top();
}

template <typename T>
[[nodiscard]] TStackQueue<T>::TReference TStackQueue<T>::back() {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  if (!PushStack_.empty()) {
    return PushStack_.top();
  }
  return PopStack_.bottom();
}

template <typename T>
[[nodiscard]] TStackQueue<T>::TConstReference TStackQueue<T>::back() const {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  if (!PushStack_.empty()) {
    return PushStack_.top();
  }
  return PopStack_.bottom();
}

// Capacity
template <typename T>
[[nodiscard]] bool TStackQueue<T>::empty() const noexcept {
  return Size_ == 0;
}

template <typename T>
[[nodiscard]] std::size_t TStackQueue<T>::size() const noexcept {
  return Size_;
}

// Modifiers
template <typename T>
void TStackQueue<T>::pop() {
  if (Size_ == 0) {
    throw std::length_error("Empty queue");
  }
  if (PopStack_.empty()) {
    if (std::is_move_constructible_v<T>) {
      while (!PushStack_.empty()) {
        PopStack_.push(std::move(PushStack_.top()));
        PushStack_.pop();
      }
    } else {
      while (!PushStack_.empty()) {
        PopStack_.push(PushStack_.top());
        PushStack_.pop();
      }
    }
  }
  PopStack_.pop();
  --Size_;
}

template <typename T>
void TStackQueue<T>::push(const T& value) {
  PushStack_.push(value);
  ++Size_;
}

template <typename T>
void TStackQueue<T>::push(T&& value) {
  PushStack_.push(value);
  ++Size_;
}

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NAds::NDs::NQueue
