#include <gtest/gtest.h>

#include <map>
#include <random>

#include "ds/map/map.hpp"

#include "utils/compare/compare.hpp"

using namespace NAds::NDs::NMap;
using namespace NTests::NUtils::NCompare;

std::random_device random_device;
std::mt19937 number_generator(random_device());

std::uniform_int_distribution<int> uniform_distribution(1, 1000);

TEST(Map, SimpleTest) {
  std::map<int, int, TLessCompare<int>> std_map;
  TMap<int, int, TLessCompare<int>> ads_map;

  for (int i = 1; i <= 1000; ++i) {
    int new_rand_int = uniform_distribution(number_generator);
    std_map[i] = new_rand_int;
    ads_map.insert({i, new_rand_int});
  }

  int prev_key = 0;
  for (const auto& [key, value] : ads_map) {
    EXPECT_EQ(value, std_map[key]);
    EXPECT_TRUE(prev_key < key);
    prev_key = key;
  }

  EXPECT_EQ(ads_map.getSize(), 1000);

  for (const auto& [key, value] : std_map) {
    auto iter = ads_map.find(key);
    EXPECT_TRUE(iter != ads_map.end());
    EXPECT_EQ(iter->second, value);
    ads_map.erase(key);
  }

  EXPECT_TRUE(ads_map.empty());
}

int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
