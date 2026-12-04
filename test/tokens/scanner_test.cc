#include <gtest/gtest.h>
#include <ker/tokens/scanner.h>
#include <string>
#include <vector>

namespace ker {
namespace tokens {
TEST(scanner_test, single_token_string) {
    std::string src = "token";
    char delimiter = ',';
    ker::tokens::tokenizer scanner_(src, delimiter);
    ker::tokens::tokenizer::iterator begin = scanner_.begin();
    ker::tokens::tokenizer::iterator end = scanner_.end();
    EXPECT_EQ(static_cast<std::string>(*begin), "token") << "Expected an empty token";
    ++begin;
    ASSERT_EQ(begin, end) << "Begin iterator should equal to end for a delimiter string only";
}

TEST(scanner_test, vector_initialization) {
    std::string src = "they,are,tokens";
    char delimiter = ',';
    ker::tokens::tokenizer scanner(src, delimiter);
    std::vector<std::string> tokens(scanner.begin(), scanner.end());
    EXPECT_EQ(tokens.size(), 3) << "Should be 3 tokens";
    EXPECT_EQ(tokens.at(0), "they") << "they";
    EXPECT_EQ(tokens.at(1), "are") << "are";
    EXPECT_EQ(tokens.at(2), "tokens") << "tokens";
}

}  // namespace tokens
}  // namespace ker