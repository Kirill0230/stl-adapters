
template<typename Functor>
struct Filter {
    Functor functor;
};

template <typename Range, typename Functor>
class FilterAdapter {
public:
    using value_type = Range::value_type;
    FilterAdapter(const Range& range, Functor functor) : range_(range), functor_(functor) {}

    class iterator {
    public:    
        using Riter = Range::iterator;

        iterator(Riter it, Riter end, Functor functor) : it_(it), end_(end), functor_(functor) {
            while (it_ != end_ && !functor_(*it_)) {
                ++it_;
            }
        }

        iterator& operator++() {
            ++it_;
            while (it_ != end_ && !functor_(*it_)) {
                ++it_;
            }
            return *this;
        }

        value_type operator*() const {
            return *it_;
        }

        bool operator==(const iterator& other) const {
            return (it_ == other.it_);
        }

        bool operator!=(const iterator& other) const {
            return (it_ != other.it_);
        }

    private:
        Riter it_;
        Riter end_;
        Functor functor_;
    };

    iterator begin() const {
        return iterator(range_.begin(), range_.end(), functor_);
    }

    iterator end() const  {
        return iterator(range_.end(), range_.end(), functor_);
    }

private:
    const Range& range_;
    Functor functor_;
};

template <typename Range, typename Functor>
FilterAdapter<Range, Functor> operator|(const Range& range, Filter<Functor> filter) {
    return FilterAdapter<Range, Functor>(range, filter.functor);
} 