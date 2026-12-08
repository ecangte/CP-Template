#ifndef FENWICK_TREE_RANGE_SUM_HPP
#define FENWICK_TREE_RANGE_SUM_HPP

#include <vector>

namespace ecangte {

template <typename T>
class FenwickTreeRangeSum {
public:
    FenwickTreeRangeSum(int size, const std::vector<T>& vec) : size(size), vec(vec) {
        bit.resize(this->size, 0);
        init();
    }

    inline void update(int pos, T val) {
        T dis = val - vec[pos];
        vec[pos] = val;
        add(pos, dis);
    }

    inline T query(int left, int right) {
        return sum(right) - sum(left - 1);
    }

private:
    int size;
    std::vector<T> bit, vec;

    inline int lowbit(int x) {
        return x & -x;
    }

    inline void add(int pos, T val) {
        for (; pos <= size; pos += lowbit(pos)) {
            bit[pos] += val;
        }
    }

    inline T sum(int pos) {
        T result = (T)0; 
        for (; pos > 0; pos -= lowbit(pos)) {
            result += bit[pos];
        }
        return result;
    }

    inline void init() {
        for (int i = 1; i <= size; i++) {
            add(i, vec[i]);
        }
    }
};

} // ecangte

template <typename T>
using Bit = ecangte::FenwickTreeRangeSum<T>;

#endif // FENWICK_TREE_RANGE_SUM_HPP
