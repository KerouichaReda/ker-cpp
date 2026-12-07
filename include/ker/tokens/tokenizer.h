/// @file tokenizer.h
/// @author Reda KEROUCIHA <kerouicha_reda@outlook.com>
/// @section LICENSE
/// MIT License
///
/// Copyright (c) 2026 Reda Kerouicha <kerouicha_reda@outlook.com>
///
/// Permission is hereby granted, free of charge, to any person obtaining a copy
/// of this software and associated documentation files (the "Software"), to
/// deal
/// in the Software without restriction, including without limitation the rights
/// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
/// copies of the Software, and to permit persons to whom the Software is
/// furnished to do so, subject to the following conditions:
///
/// The above copyright notice and this permission notice shall be included in
/// all copies or substantial portions of the Software.
///
/// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
/// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
/// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
/// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
/// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
/// FROM,
/// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
/// THE
/// SOFTWARE.
///
#ifndef KER_TOKENS_TOKENIZER_H
#define KER_TOKENS_TOKENIZER_H
#include <algorithm>
#include <cinttypes>
#include <cstddef>
#include <string>

#include "token.h"
namespace ker {
namespace tokens {

class tokenizer {
private:
    enum class state { more, last, done };

public:
    class iterator {
    public:
        using iterator_category = std::input_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = token;
        using pointer = const token*;
        using reference = const token&;

        value_type operator*() const {
            return token_;
        }

        pointer operator->() const {
            return &token_;
        }

        iterator& operator++() {
            next();
            return *this;
        }
        iterator operator++(int) {
            iterator temp = *this;
            next();
            return temp;
        }

        friend bool operator==(const iterator& a, const iterator& b) {
            return (a.curr_ == b.curr_) && (a.progress_ == b.progress_);
        }

        friend bool operator!=(const iterator& a, const iterator& b) {
            return !(a == b);
        }

    private:
        explicit iterator() = default;
        explicit iterator(const char* begin, const char* end, state progress, char delimiter)
            : curr_(begin), end_(end), progress_(progress), delimiter_(delimiter) {
            next();
        }
        void next() {
            if (progress_ == state::done) return;
            if (progress_ == state::last) {
                progress_ = state::done;
                return;
            }
            const char* itr = std::find(curr_, end_, delimiter_);
            token_ = token(curr_, std::distance(curr_, itr));
            if (itr == end_) {
                curr_ = end_;
                progress_ = state::last;
            } else {
                curr_ = itr + 1;
            }
        }
        friend class tokenizer;
        const char* curr_;
        const char* end_;
        state progress_{state::more};
        char delimiter_;
        token token_;
    };

public:
    tokenizer(const char* src, std::size_t size, const char delitmiter);
    tokenizer(const char* src, const char delitmiter);
    tokenizer(const std::string& src, const char delitmiter);

    tokenizer(const std::string&&, char) = delete;
    iterator begin() const;
    iterator end() const;

private:
    const char* src_;
    std::size_t size_;
    const char delimiter_;
};

inline tokenizer::tokenizer(const char* src, std::size_t size, const char delitmiter)
    : src_(src), size_(size), delimiter_(delitmiter) {
}

inline tokenizer::tokenizer(const char* src, const char delitmiter)
    : src_(src), size_(std::strlen(src)), delimiter_(delitmiter) {
}

inline tokenizer::tokenizer(const std::string& src, const char delitmiter)
    : src_(src.c_str()), size_(src.size()), delimiter_(delitmiter) {
}

inline tokenizer::iterator tokenizer::begin() const {
    return iterator(src_, src_ + size_, state::more, delimiter_);
}
inline tokenizer::iterator tokenizer::end() const {
    return iterator(src_ + size_, src_ + size_, state::done, delimiter_);
}
}  // namespace tokens
}  // namespace ker
#endif