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