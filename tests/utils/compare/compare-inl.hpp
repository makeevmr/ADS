#ifndef TESTS_UTILS_COMPARE_COMPARE_INL_HPP_
#error "Direct inclusion of this file is not allowed, include compare.hpp"
// For the sake of sane code completion.
#include "compare.hpp"
#endif

namespace NTests::NUtils::NCompare {

////////////////////////////////////////////////////////////////////////////////////////////////////

template <typename T>
bool TMoreCompare<T>::operator()(const T& left, const T& right) const {
  return left > right;
}

template <typename T>
bool TLessCompare<T>::operator()(const T& left, const T& right) const {
  return left < right;
}

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NTests::NUtils::NCompare
