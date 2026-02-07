#pragma once

#include <expected>
#include <vector>
#include <utility>
#include <iterator>
#include <type_traits>

class SplitExpected {
public:
    SplitExpected() = default;

    template <class T>
    SplitExpected(T) {}

    template <typename Range>
    auto operator()(const Range& range) const {
        using Elem  = std::remove_cvref_t<decltype(*std::begin(range))>;
        using Value = std::decay_t<decltype(std::declval<Elem>().value())>;
        using Error = std::decay_t<decltype(std::declval<Elem>().error())>;

        std::vector<Error> errors;
        std::vector<Value> values;

        for (const auto& el : range) {
            if (el.has_value()) {
                values.push_back(el.value());
            } else {
                errors.push_back(el.error());
            }
        }

        return std::make_pair(std::move(errors), std::move(values));
    }
};

template <typename Range>
auto operator|(const Range& range, const SplitExpected& split_expected) {
    return split_expected(range);
}
