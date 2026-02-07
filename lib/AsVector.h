#include <vector>

struct AsVector {
    template<typename Range>
    auto operator()(Range&& range) const {
        using ElementType = std::decay_t<decltype(*std::begin(range))>;
        std::vector<ElementType> res;
        auto it = range.begin();
        while (it != range.end()) {
            res.push_back(*it);
            ++it;
        }
        return res;
    } 
};

template<typename Range>
auto operator|(Range&& range, const AsVector& asvector) {
    return asvector(range);
}