#pragma once

#include <string>
#include <utility>
#include <type_traits>
#include <iterator>
#include <sstream>
#include <fstream>

class Split {
public:
    template<typename Range>
    class iterator {
    public:
        using value_type = std::string;
        using difference_type = ptrdiff_t;
        using reference = const value_type&;
        using pointer = const value_type*;
        using iterator_category = std::input_iterator_tag;

        using Fileiterator = decltype(std::declval<const Range&>().begin());

        iterator() = default;

        iterator(Fileiterator current, Fileiterator end, const std::string& delimiters)
            : current_file_(std::move(current))
            , end_file_(std::move(end))
            , delimiters_(delimiters)
        {
            LoadCurrentBuffer();
            ToNextToken();
        }

        reference operator*() const { return current_token_; }
        pointer operator->() const { return &current_token_; }

        iterator& operator++() {
            ToNextToken();
            return *this;
        }

        iterator operator++(int) {
            iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const {
            if (current_file_ == end_file_ && other.current_file_ == other.end_file_) return true;
            return current_file_ == other.current_file_ && pos_ == other.pos_ && current_token_ == other.current_token_;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

    private:
        bool IsDelim(char c) const {
            return delimiters_.find(c) != std::string::npos;
        }

        template <class T>
        static std::string ToString(T& v) {
            using V = std::decay_t<T>;

            if constexpr (std::is_same_v<V, std::ifstream>) {
                std::ostringstream oss;
                oss << v.rdbuf();
                return oss.str();
            } else if constexpr (std::is_same_v<V, std::string>) {
                return v;
            } else {
                return v.str();
            }
        }

        void LoadCurrentBuffer() {
            buffer_.clear();
            pos_ = 0;

            while (current_file_ != end_file_) {
                auto& file = *current_file_;
                buffer_ = ToString(file);

                if (!buffer_.empty()) {
                    return;
                }
                ++current_file_;
            }
        }

        void ToNextToken() {
            current_token_.clear();

            while (true) {
                if (current_file_ == end_file_) return;

                if (pos_ >= buffer_.size()) {
                    ++current_file_;
                    LoadCurrentBuffer();
                    continue;
                }

                while (pos_ < buffer_.size() && IsDelim(buffer_[pos_])) ++pos_;
                if (pos_ >= buffer_.size()) continue;

                size_t start = pos_;
                while (pos_ < buffer_.size() && !IsDelim(buffer_[pos_])) ++pos_;

                current_token_ = buffer_.substr(start, pos_ - start);
                if (!current_token_.empty()) return;
            }
        }

    private:
        Fileiterator current_file_{};
        Fileiterator end_file_{};
        std::string delimiters_;

        std::string buffer_;
        size_t pos_ = 0;

        std::string current_token_;
    };

    Split(const std::string& delimiters) : delimiters_(delimiters) {}

    template<typename Range>
    auto operator()(Range&& range) const {
        struct Wrapper {
            using iterator = typename Split::iterator<Range>;

            Range range;
            const Split split;

            iterator begin() const { return iterator(range.begin(), range.end(), split.delimiters_); }
            iterator end() const { return iterator(range.end(), range.end(), split.delimiters_); }
        };

        return Wrapper{std::forward<Range>(range), *this};
    }

private:
    std::string delimiters_;
};

template<typename Range>
auto operator|(Range&& range, const Split& split) {
    return split(std::forward<Range>(range));
}
