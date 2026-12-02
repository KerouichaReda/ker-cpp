#include <gtest/gtest.h>
#include <ker/tokenizer/tokenizer.h>
#include <string>
#include <vector>

namespace ker {
namespace tokenizer {
TEST(tokenizer_test, empty_string) {
    std::string src = "";
    char delimiter = ',';
    ker::tokenizer::tokenizer tokenizer(src, delimiter);
    ker::tokenizer::tokenizer::iterator begin = tokenizer.begin();
    ker::tokenizer::tokenizer::iterator end = tokenizer.end();
    ASSERT_NE(begin, end) << "Begin iterator should not equal end for an empty string";
    EXPECT_EQ(*begin, "") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}

TEST(tokenizer_test, delimiter_only_string) {
    std::string src = ",";
    char delimiter = ',';
    ker::tokenizer::tokenizer tokenizer(src, delimiter);
    ker::tokenizer::tokenizer::iterator begin = tokenizer.begin();
    ker::tokenizer::tokenizer::iterator end = tokenizer.end();
    ASSERT_NE(begin, end) << "Begin iterator should not equal end for an empty string";
    EXPECT_EQ(*begin, "") << "Expected an empty token";
    ++begin;
    ASSERT_NE(begin, end) << "Begin iterator should not equal end for an empty string";
    EXPECT_EQ(*begin, "") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}

TEST(tokenizer_test, single_token_string) {
    std::string src = "token";
    char delimiter = ',';
    ker::tokenizer::tokenizer tokenizer(src, delimiter);
    ker::tokenizer::tokenizer::iterator begin = tokenizer.begin();
    ker::tokenizer::tokenizer::iterator end = tokenizer.end();
    EXPECT_EQ(*begin, "token") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}


}  // namespace tokenizer
}  // namespace ker