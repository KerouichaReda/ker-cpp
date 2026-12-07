/// @file token.h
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
#ifndef KER_TOKENS_TOKEN_H
#define KER_TOKENS_TOKEN_H
#include <cinttypes>
#include <cstddef>

namespace ker {
namespace tokens {}
class token {
public:
    token() = default;
    token(const char* data, std::size_t size) : data_(data), size_(size) {
    }

    explicit operator std::string() const {
        if (data_ == nullptr || size_ == 0) {
            return std::string{};
        }
        return std::string(data_, size_);
    }

    explicit operator std::string_view() const {
        if (data_ == nullptr || size_ == 0) {
            return std::string_view{};
        }
        return std::string_view(data_, size_);
    }
    const char* data() const {
        return data_;
    }
    std::size_t size() const {
        return size_;
    }

private:
    const char* data_{nullptr};
    std::size_t size_{0};
};
}  // namespace ker

#endif