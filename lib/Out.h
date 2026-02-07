template <typename Flow>
class Out {
public:
    Out(Flow& flow) : flow_(flow) {} 

    template <typename Range>
    const Out& operator()(Range& range) const {
        for (auto value : range) {
            flow_ << value;
        }
        return *this;
    }

private:
    Flow& flow_;
};

template <typename Range, typename Flow>
Out<Flow> operator|(Range range,const Out<Flow>& out) {
    return out(range);
}