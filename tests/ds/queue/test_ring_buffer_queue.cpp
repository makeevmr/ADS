#include <gtest/gtest.h>

#include <queue>
#include <random>

#include "ds/queue/ring_buffer_queue.hpp"

using namespace NAds::NDs::NQueue;

std::random_device random_device;
std::mt19937 number_generator(random_device());

std::uniform_int_distribution<int> uniform_distribution(1, 1000);

constexpr int QueueSize = 1000;

TEST(Map, SimpleTest) {
  std::queue<int> std_queue;
  TRingBufferQueue<int, QueueSize> ads_queue;

  for (int i = 1; i <= QueueSize; ++i) {
    int new_rand_int = uniform_distribution(number_generator);
    std_queue.push(new_rand_int);
    ads_queue.push(new_rand_int);
    EXPECT_EQ(std_queue.back(), ads_queue.back());
  }

  EXPECT_EQ(ads_queue.size(), QueueSize);

  for (int i = 1; i <= QueueSize; ++i) {
    EXPECT_EQ(std_queue.front(), ads_queue.front());
    std_queue.pop();
    ads_queue.pop();
  }

  EXPECT_TRUE(ads_queue.empty());
}

int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
