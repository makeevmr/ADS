#include <gtest/gtest.h>

#include <stack>
#include <random>

#include "ds/stack/stack.hpp"

using namespace NAds::NDs::NStack;

std::random_device random_device;
std::mt19937 number_generator(random_device());

constexpr int StackSize = 1000;

std::uniform_int_distribution<int> uniform_distribution(1, StackSize);

TEST(SegmentTree, CreateTree) {
  std::stack<int> std_stack;
  TStack<int> ads_stack;

  for (int i = 0; i < StackSize; ++i) {
    int new_rand_int = uniform_distribution(number_generator);
    std_stack.push(new_rand_int);
    ads_stack.push(new_rand_int);
  }

  EXPECT_EQ(ads_stack.size(), StackSize);

  for (int i = 0; i < StackSize; ++i) {
    EXPECT_EQ(ads_stack.top(), std_stack.top());
    ads_stack.pop();
    std_stack.pop();
  }

  EXPECT_TRUE(ads_stack.empty());
}

int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
