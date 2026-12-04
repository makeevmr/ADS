#include <gtest/gtest.h>

#include <unordered_map>
#include <unordered_set>

#include "algo/aho_corasick/aho_corasick.hpp"

using namespace NAds::NAlgo::NAhoCorasick;

using TLetterAhoCorasick = TAhoCorasick<'a', 'z'>;

void expectSetEquality(
    const TLetterAhoCorasick::TOccurrences& occurrences,
    const std::unordered_map<std::size_t, std::unordered_set<std::size_t>>& expected_occurrences) {
  std::size_t expected_occurrences_total_size = 0;
  for (const auto& [_, set] : expected_occurrences) {
    expected_occurrences_total_size += set.size();
  }
  EXPECT_EQ(occurrences.size(), expected_occurrences_total_size);
  for (const auto& occurrence : occurrences) {
    auto f_iter = expected_occurrences.find(occurrence.StrStartPos);
    EXPECT_TRUE(f_iter != expected_occurrences.end());
    EXPECT_TRUE(f_iter->second.contains(occurrence.StrNum));
  }
}

TEST(AhoCorasickAutomata, SimpleTest) {
  TLetterAhoCorasick automata;
  automata.addString("he");
  automata.addString("she");
  automata.addString("hers");
  const std::string text = "ahishers";
  std::unordered_map<std::size_t, std::unordered_set<std::size_t>> expected_occurrences;
  expected_occurrences[4].insert(0);
  expected_occurrences[3].insert(1);
  expected_occurrences[4].insert(2);
  expectSetEquality(automata.findAllOccurrences(text), expected_occurrences);
  automata.addString("his");
  expected_occurrences[1].insert(3);
  expectSetEquality(automata.findAllOccurrences(text), expected_occurrences);
}

TEST(AhoCorasickAutomata, MultipleOccurrences) {
  TLetterAhoCorasick automata;
  automata.addString("aba");
  automata.addString("hers");
  automata.addString("she");
  const std::string text = "ababababasheshe";
  std::unordered_map<std::size_t, std::unordered_set<std::size_t>> expected_occurrences;
  expected_occurrences[0].insert(0);
  expected_occurrences[2].insert(0);
  expected_occurrences[4].insert(0);
  expected_occurrences[6].insert(0);
  expected_occurrences[9].insert(2);
  expected_occurrences[12].insert(2);
  expectSetEquality(automata.findAllOccurrences(text), expected_occurrences);
}

int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
