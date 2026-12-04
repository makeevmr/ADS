#pragma once

#include <cstddef>

#include "ds/stack/stack.hpp"

namespace NAds::NDs::NQueue {

////////////////////////////////////////////////////////////////////////////////////////////////////

// Queue implementation using two stacks
// TODO:
// - don't handle front on empty queue as error, should be UB.
template <typename T>
class TStackQueue {
public:
  using TReference = T&;
  using TConstReference = const T&;
  using TSizeType = std::size_t;

  explicit TStackQueue(const TSizeType& capacity);

  TStackQueue(const TStackQueue<T>& other);

  TStackQueue& operator=(const TStackQueue<T>& other);

  TStackQueue(TStackQueue<T>&& other) noexcept;

  TStackQueue& operator=(TStackQueue<T>&& other) noexcept;

  ~TStackQueue();

  // Element access
  [[nodiscard]] TReference front();

  [[nodiscard]] TConstReference front() const;

  [[nodiscard]] TReference back();

  [[nodiscard]] TConstReference back() const;

  // Capacity
  [[nodiscard]] bool empty() const noexcept;

  [[nodiscard]] std::size_t getSize() const noexcept;

  // Modifiers
  void pop();

  void push(const T& value);

  void push(T&& value);

private:
  TSizeType Size_;
  NAds::NDs::NStack::TStack<T> PushStack_;
  NAds::NDs::NStack::TStack<T> PopStack_;
};

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NAds::NDs::NQueue

#define ADS_DS_QUEUE_STACK_QUEUE_INL_HPP_
#include "stack_queue-inl.hpp"
#undef ADS_DS_QUEUE_STACK_QUEUE_INL_HPP_
