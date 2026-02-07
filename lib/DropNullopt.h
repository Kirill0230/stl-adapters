#include <optional>

struct DropNullopt {

};

template <typename Range>
class DropNulloptAdapter {
public:
    using value_type = Range::value_type;
    DropNulloptAdapter(const Range& range) : range_(range) {}

    class iterator {
    public:
        using Riter = Range::iterator;
        iterator(Riter it, Riter end) : it_(it), end_(end) {}

        iterator& operator++() {
            ++it_;
            while (it_ != end_ && *it_ == std::nullopt) {
                ++it_;
            }
            return *this;
        }

        const Range::value_type& operator*() {
            return *it_;
        }

        bool operator==(const iterator& other) {
            return it_ == other.it_;
        }

        bool operator!=(const iterator& other) {
            return it_ != other.it_;
        }

    private:
        Riter it_;
        Riter end_;
    };

    iterator begin() const {
        return iterator(range_.cbegin(), range_.cend());
    }

    iterator end() const {
        return iterator(range_.cend(), range_.cend());
    }

    iterator cbegin() const {
        return iterator(range_.cbegin(), range_.cend());
    }

    iterator cend() const {
        return iterator(range_.cend(), range_.cend());
    }

private:
    const Range& range_;
};

template <typename Range>
DropNulloptAdapter<Range> operator|(const Range& range, DropNullopt drop_opt) {
    return DropNulloptAdapter<Range>(range);
}