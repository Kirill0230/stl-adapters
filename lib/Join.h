#include <optional>
#include <vector>
#include <algorithm>


template <typename RightFlow, typename LeftKey, typename RightKey>
struct Join {
    RightFlow right;
    LeftKey left_key;
    RightKey right_key;
};

template <typename Base, typename Joined>
struct JoinResult {
    Base base;
    std::optional<Joined> joined;

    bool operator==(const JoinResult& other) const {
        return base == other.base && joined == other.joined;
    }
};

template <typename LeftFlow, typename RightFlow, typename LeftKey, typename RightKey>
class JoinAdapterComp {
public:
    using LValue = typename LeftFlow::value_type;
    using RValue = typename RightFlow::value_type;
    using value_type = JoinResult<LValue, RValue>;

    JoinAdapterComp(LeftFlow left, RightFlow right, LeftKey left_key, RightKey right_key)
        : left_(left), left_key_(left_key), right_key_(right_key) {

        for (const auto& el : right) {
            result_.push_back(el);
        }
    }

    class iterator {
    public:
        using Liter = typename LeftFlow::iterator;
        
        iterator(Liter it, Liter end, const std::vector<RValue>& right_vec, LeftKey left_key, RightKey right_key)
            : it_(it), end_(end), result_(right_vec), left_key_(left_key), right_key_(right_key)
        {}

        iterator& operator++() {
            ++it_;
            return *this;
        }

        value_type operator*() const {
            const auto& left = *it_;
            auto key = left_key_(left);
            auto ind = std::find_if(result_.begin(), result_.end(), 
                [this, &key](const RValue& right_val) {
                    return right_key_(right_val) == key;});

            if (ind != result_.end()) {
                return {left, *ind};
            }
            return {left, std::nullopt};
        }

        bool operator==(const iterator& other) const {
            return (it_ == other.it_);
        }

        bool operator!=(const iterator& other) const {
            return (it_ != other.it_);
        }  

    private:
        Liter it_;
        Liter end_;
        const std::vector<RValue>& result_;
        LeftKey left_key_;
        RightKey right_key_;
    };

    iterator begin() const {
        return iterator(left_.begin(), left_.end(), result_, left_key_, right_key_);
    }

    iterator end() const {
        return iterator(left_.end(), left_.end(), result_, left_key_, right_key_);
    }

private:
    LeftFlow left_;
    std::vector<RValue> result_;
    LeftKey left_key_;
    RightKey right_key_;
};



template <typename LeftFlow, typename RightFlow, typename LeftKey, typename RightKey>
auto operator|(const LeftFlow& left, const Join<RightFlow, LeftKey, RightKey>& join) {
    return JoinAdapterComp<LeftFlow, RightFlow, LeftKey, RightKey>(left, join.right, join.left_key, join.right_key);
}

template <typename Key, typename Value>
struct KV {
    Key key;
    Value value;
};

template <typename RightFlow>
struct Join<RightFlow, void, void> {
    RightFlow right;
};

template <typename LeftFlow, typename RightFlow>
class JoinAdapter {
public:
    using LValue = LeftFlow::value_type;
    using RValue = RightFlow::value_type;
    using value_type = JoinResult<decltype(LValue::value), decltype(RValue::value)>;

    JoinAdapter(LeftFlow left, RightFlow right) 
        : left_(left), right_(right) {
        for (const auto& el : right_) {
            result_.push_back(el);
        }
    }

    class iterator {
    public:
        using Liter = LeftFlow::iterator;

        iterator(Liter it, Liter end,const std::vector<RValue>& result) 
            : it_(it), end_(end), result_(result) {}

        iterator& operator++() {
            ++it_;
            return *this;
        }

        value_type operator*() const {
            const auto& left = *it_;
            auto it = std::find_if(result_.begin(), result_.end(),
                [&left](const auto& right) {return right.key == left.key;});

            if (it != result_.end()) {
                return {left.value, (*it).value};
            }
            return {left.value, std::nullopt};
        }

        bool operator==(const iterator& other) const {
            return (it_ == other.it_);
        }

        bool operator!=(const iterator& other) const {
            return (it_ != other.it_);
        }  

    private:
        Liter it_;
        Liter end_;
        const std::vector<RValue>& result_;
    };

    iterator begin() const {
        return iterator(left_.begin(), left_.end(), result_);
    }

    iterator end() const {
        return iterator(left_.end(), left_.end(), result_);
    }

private:
    LeftFlow left_;
    RightFlow right_;
    std::vector<RValue> result_;
};

template <typename LeftFlow, typename RightFlow>
auto operator|(const LeftFlow& left, const Join<RightFlow, void, void>& join) {
    return JoinAdapter<LeftFlow, RightFlow>(left, join.right);
}


template<typename RightFlow, typename LeftFunc, typename RightFunc>
Join(RightFlow, LeftFunc, RightFunc) -> Join<RightFlow, LeftFunc, RightFunc>;

template<typename RightFlow>
Join(RightFlow) -> Join<RightFlow, void, void>;