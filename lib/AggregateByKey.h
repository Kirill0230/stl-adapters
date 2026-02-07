#pragma once

#include <vector>
#include <unordered_map>
#include <utility>
#include <type_traits>
#include <iterator>
#include <cstddef>

template <typename T, typename FunctorAggregate, typename FunctorKey>
struct AggregateByKey {
    T begin_state;
    FunctorAggregate func_aggregate;
    FunctorKey func_key;
};

template <typename Range, typename T, typename FunctorAggregate, typename FunctorKey>
class AggregateByKeyAdapter {
private:
    using RangeD = std::decay_t<Range>;
    using InRef  = decltype(*std::begin(std::declval<RangeD&>()));
    using KeyType = std::decay_t<decltype(std::declval<FunctorKey&>()(std::declval<InRef>()))>;

public:
    using value_type = std::pair<KeyType, T>;
    using iterator = typename std::vector<value_type>::iterator;
    using const_iterator = typename std::vector<value_type>::const_iterator;

    AggregateByKeyAdapter(Range&& range, T begin_state, FunctorAggregate func_aggregate, FunctorKey func_key) {
        std::unordered_map<KeyType, std::size_t> pos;

        for (auto&& value : range) {
            KeyType key = func_key(value);

            auto [it, inserted] = pos.emplace(key, new_range_.size());
            if (inserted) {
                new_range_.emplace_back(key, begin_state);
            }

            func_aggregate(value, new_range_[it->second].second);
        }
    }

    iterator begin() { return new_range_.begin(); }
    iterator end() { return new_range_.end(); }

private:
    std::vector<value_type> new_range_;
};

template <typename Range, typename T, typename FunctorAggregate, typename FunctorKey>
auto operator|(Range&& range, const AggregateByKey<T, FunctorAggregate, FunctorKey>& aggr) {
    return AggregateByKeyAdapter<Range, T, FunctorAggregate, FunctorKey>(
        std::forward<Range>(range),
        aggr.begin_state,
        aggr.func_aggregate,
        aggr.func_key
    );
}
