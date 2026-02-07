#pragma once

#include <filesystem>
#include <fstream>
#include <memory>
#include <type_traits>
#include <utility>
#include <iterator>

namespace fs = std::filesystem;

template <typename Range>
class OpenFilesClass {
public:
    using value_type = std::ifstream;

    class const_iterator {
    public:
        using base_iter = decltype(std::begin(std::declval<const std::decay_t<Range>&>()));

        using value_type = std::ifstream;
        using pointer = value_type*;
        using reference = value_type&;
        using difference_type = std::ptrdiff_t;

        const_iterator(base_iter cur, base_iter end) : cur_(cur), end_(end) {
            open_current();
        }

        reference operator*() { return *is_; }
        pointer operator->() { return is_.get(); }

        const_iterator& operator++() {
            ++cur_;
            open_current();
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const const_iterator& other) const { return cur_ == other.cur_; }
        bool operator!=(const const_iterator& other) const { return !(*this == other); }

    private:
        template <class T>
        static fs::path to_path(const T& v) {
            if constexpr (std::is_same_v<std::decay_t<T>, fs::path>) {
                return v;
            } else {
                return v.path();
            }
        }

        void open_current() {
            if (cur_ == end_) {
                is_.reset();
                return;
            }
            fs::path p = to_path(*cur_);
            is_ = std::make_shared<std::ifstream>(p);
        }

        base_iter cur_;
        base_iter end_;
        std::shared_ptr<std::ifstream> is_;
    };

    using iterator = const_iterator;

    OpenFilesClass(Range&& range) : range_(std::forward<Range>(range)) {}

    auto begin() const { return const_iterator(std::begin(range_), std::end(range_)); }
    auto end() const { return const_iterator(std::end(range_), std::end(range_)); }

private:
    std::decay_t<Range> range_;
};

struct OpenFiles { };

template <typename Range>
auto operator|(Range&& range, const OpenFiles&) {
    return OpenFilesClass<Range>(std::forward<Range>(range));
}
