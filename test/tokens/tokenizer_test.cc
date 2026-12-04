#include <gtest/gtest.h>
#include <ker/tokens/tokenizer.h>
#include <string>
#include <vector>

namespace ker {
namespace tokens {
TEST(tokenizer_test, empty_string) {
    std::string src = "";
    char delimiter = ',';
    ker::tokens::tokenizer tokenizer(src, delimiter);
    ker::tokens::tokenizer::iterator begin = tokenizer.begin();
    ker::tokens::tokenizer::iterator end = tokenizer.end();
    ASSERT_NE(begin, end) << "Begin iterator should not equal end for an empty string";
    EXPECT_EQ(static_cast<std::string>(*begin), "") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}

TEST(tokenizer_test, delimiter_only_string) {
    std::string src = ",";
    char delimiter = ',';
    ker::tokens::tokenizer tokenizer(src, delimiter);
    ker::tokens::tokenizer::iterator begin = tokenizer.begin();
    ker::tokens::tokenizer::iterator end = tokenizer.end();
    ASSERT_NE(begin, end) << "Begin iterator should not equal end for an empty string";
    EXPECT_EQ(static_cast<std::string>(*begin), "") << "Expected an empty token";
    ++begin;
    ASSERT_NE(begin, end) << "Begin iterator should not equal end for an empty string";
    EXPECT_EQ(static_cast<std::string>(*begin), "") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}

TEST(tokenizer_test, single_token_string) {
    std::string src = "token";
    char delimiter = ',';
    ker::tokens::tokenizer tokenizer(src, delimiter);
    ker::tokens::tokenizer::iterator begin = tokenizer.begin();
    ker::tokens::tokenizer::iterator end = tokenizer.end();
    EXPECT_EQ(static_cast<std::string>(*begin), "token") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}


TEST(tokenizer_test, vector_initialization) {
    std::string src = "they,are,tokens";
    char delimiter = ',';
    ker::tokens::tokenizer tokenizer(src, delimiter);
    std::vector<std::string> tokens(tokenizer.begin(), tokenizer.end());
    EXPECT_EQ(tokens.size(), 3) << "Should be 3 tokens";
    EXPECT_EQ(tokens.at(0), "they") << "they";
    EXPECT_EQ(tokens.at(1), "are") << "are";
    EXPECT_EQ(tokens.at(2), "tokens") << "tokens";

}


}  // namespace tokens
}  // namespace ker