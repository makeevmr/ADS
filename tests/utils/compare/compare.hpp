#pragma once

namespace NTests::NUtils::NCompare {

////////////////////////////////////////////////////////////////////////////////////////////////////

template <typename T>
class TMoreCompare {
public:
  bool operator()(const T& left, const T& right) const;
};

template <typename T>
class TLessCompare {
public:
  bool operator()(const T& left, const T& right) const;
};

////////////////////////////////////////////////////////////////////////////////////////////////////

}  // namespace NTests::NUtils::NCompare

#define TESTS_UTILS_COMPARE_COMPARE_INL_HPP_
#include "compare-inl.hpp"
#undef TESTS_UTILS_COMPARE_COMPARE_INL_HPP_
