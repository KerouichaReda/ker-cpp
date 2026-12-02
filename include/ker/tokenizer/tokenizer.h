#ifndef KER_TOKENIZER_TOKENIZER_H
#define KER_TOKENIZER_TOKENIZER_H
#include <algorithm>
#include <iterator>
#include <string>

namespace ker {
namespace tokenizer {

class tokenizer {
public:
    enum class state { more, last, done };

    struct iterator {
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = std::string;
        using pointer = const std::string*;
        using reference = const std::string&;
        using const_pointer = const std::string*;
        using const_reference = const std::string&;
        iterator() = default;

        iterator(std::string::const_iterator curr, std::string::const_iterator end, state state,
                 char delimiter)
            : curr_(curr), end_(end), state_(state), delimiter_(delimiter) {
            next();
        }

        void next() {
            if (state_ == state::done)
                return;
            if (state_ == state::last) {
                state_ = state::done;
                return;
            }
            std::string::const_iterator itr = std::find(curr_, end_, delimiter_);
            token_.assign(curr_, itr);
            if (itr == end_) {
                curr_ = end_;
                state_ = state::last;
            } else {
                curr_ = ++itr;
            }
        }

        value_type operator*() const {
            return token_;
        }

        pointer operator->() {
            return &token_;
        }

        iterator operator++() {
            next();
            return *this;
        }

        iterator operator++(int) {
            iterator temp = *this;
            next();
            return temp;
        }

        friend bool operator==(const iterator a, const iterator b) {
            return (a.curr_ == b.curr_) && (a.state_ == b.state_);
        }

        friend bool operator!=(const iterator a, const iterator b) {
            return !(a == b);
        }

        std::string::const_iterator curr_;
        std::string::const_iterator end_;

        std::string token_{};
        char delimiter_;

        state state_{state::more};
    };

public:
    tokenizer(const std::string& src, char delimiter);
    iterator begin();
    iterator end();


private:
    const std::string& src_;
    char delimiter_{};
};

tokenizer::tokenizer(const std::string& src, char delimiter) : src_(src), delimiter_(delimiter) {
}

tokenizer::iterator tokenizer::begin() {
    return iterator{src_.cbegin(), src_.cend(), state::more, delimiter_};
}

tokenizer::iterator tokenizer::end() {
    return iterator{src_.cend(), src_.cend(), state::done, delimiter_};
}
}  // namespace tokenizer
}  // namespace ker
#endif