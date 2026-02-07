template <typename Container>
class AsDataFlowAdapter {
public:
    using value_type = Container::value_type;
    using iterator = typename Container::const_iterator;
    using const_iterator = typename Container::const_iterator;

    AsDataFlowAdapter(const Container& cont) : cont_(cont) {}

    iterator begin() const {
        return iterator(cont_.cbegin());
    }

    iterator end() const {
        return iterator(cont_.cend());
    }

    iterator cbegin() const {
        return iterator(cont_.cbegin());
    }

    iterator cend() const {
        return iterator(cont_.cend());
    }

private:
    const Container& cont_;
};

template<typename Container>
AsDataFlowAdapter<Container> AsDataFlow(const Container& cont) {
    return AsDataFlowAdapter<Container>(cont);
}