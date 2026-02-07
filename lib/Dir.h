#pragma once
#include <filesystem>
#include <variant>
#include <iterator>
#include <cstddef>

namespace fs = std::filesystem;

class Dir {
public:
    using value_type = fs::path;

    Dir() = default;
    Dir(const fs::path& dir, bool recursive = false) : dir_(dir), recursive_(recursive) {}

    class iterator {
    public:
        using dir_iter = std::variant<fs::directory_iterator, fs::recursive_directory_iterator>;
        using iterator_category = std::input_iterator_tag;
        using value_type = fs::path;
        using difference_type = std::ptrdiff_t;
        using reference = const value_type&;
        using pointer = const value_type*;

        iterator() = default;
        iterator(dir_iter iter) : iter_(std::move(iter)) { refresh(); }

        reference operator*() const { return current_; }
        pointer operator->() const { return &current_; }

        iterator& operator++() {
            std::visit([](auto& it){ ++it; }, iter_);
            refresh();
            return *this;
        }

        iterator operator++(int) {
            iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        bool operator==(const iterator& other) const { return iter_ == other.iter_; }
        bool operator!=(const iterator& other) const { return !(*this == other); }

    private:
        void refresh() {
            std::visit([this](auto& it) {
                using It = std::decay_t<decltype(it)>;
                if (it != It{}) current_ = it->path();
                else current_.clear();
            }, iter_);
        }

        dir_iter iter_{fs::directory_iterator{}};
        value_type current_{};
    };

    iterator begin() const {
        return recursive_ ? iterator(fs::recursive_directory_iterator(dir_))
                          : iterator(fs::directory_iterator(dir_));
    }

    iterator end() const {
        return recursive_ ? iterator(fs::recursive_directory_iterator())
                          : iterator(fs::directory_iterator());
    }

private:
    fs::path dir_{};
    bool recursive_{false};
};
