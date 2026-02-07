template <typename Flow, typename Delimeter>
class Write {
public:
    Write(Flow& flow, Delimeter delimeter) : delimeter_(delimeter), flow_(flow) {} 

    template <typename Range>
    const Write& operator()(Range& range) const {
        for (auto value : range) {
            flow_ << value;
            flow_ << delimeter_;
        }
        return *this;
    }

private:
    Flow& flow_;
    Delimeter delimeter_;
};

template <typename Range, typename Flow, typename Delimeter>
Write<Flow, Delimeter> operator|(Range range,const Write<Flow, Delimeter>& write) {
    return write(range);
}