#pragma once

#include <cstddef>

namespace NAds::NDs::NStack {

////////////////////////////////////////////////////////////////////////////////////////////////////

// Stack implementation with T* dynamic array
// TODO:
// - don't handle top on empty stack as error, should be UB.
template <typename T>
class TStack {
public:
  using TReference = T&;
  using TConstReference = const T&;
  using TSizeType = std::size_t;

  explicit TStack(const TSizeType& capacity = 100);

  TStack(const TStack<T>& other);

  TStack& operator=(const TStack<T>& other);

  TStack(TStack<T>&& other) noexcept;

  TStack& operator=(TStack<T>&& other) noexcept;

  ~TStack();

  // Element access
  [[nodiscard]] TReference top();

  [[nodiscard]] TConstReference top() const;

  // Necessary for efficient implementation of a queue on 2 stacks
  // TODO: consider refactor this method (maybe make it private)
  [[nodiscard]] TReference bottom();

  [[nodiscard]] TConstReference bottom() const;

  // Capacity
  [[nodiscard]] bool empty() const noexcept;

  [[nodiscard]] TSizeType getSize() const noexcept;

  // Modifiers
  void resize(TSizeType new_capacity);

  void pop();

  void push(const T& value);

  void push(const T&& value);

  // Move content of one push_stack to pop_stack
  template <typename TType>
  class TMoveStackContent {
  public:
    static void get(TStack<TType>& move_to, TStack<TType>& move_from);
  };

private:
  void swap(TStack<T>& other) noexcept;

  static void free(T* data_to_free, TSizeType destructor_calls) noexcept;

  static void uninitializedCopy(T* copy_to, const TStack<T>& copy_from);

  T* Data_;
  TSizeType Size_;
  TSizeType Capacity_;
};

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NAds::NDs::NStack

#define ADS_DS_STACK_STACK_INL_HPP_
#include "stack-inl.hpp"
#undef ADS_DS_STACK_STACK_INL_HPP_
