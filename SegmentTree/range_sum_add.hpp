// Segment Tree with Lazy Propagation (Range Add & Range Sum)

#ifndef SEGMENT_TREE_RANGE_SUM_ADD_HPP
#define SEGMENT_TREE_RANGE_SUM_ADD_HPP

#include <vector>

namespace ecangte {

template <typename T> 
class LazySegmentTree {
public:
    LazySegmentTree(int n, const std::vector<T>& v) : n(n), v(v) {
        seg.resize(4 * n + 5, 0);
        lazy.resize(4 * n + 5, 0);
        init(1, 1, n);
    }

    T query(int ql, int qr, int node = 1, int l = 1, int r = -1) {
        if (r == -1) r = n;
        if (l > qr || r < ql) return (T)0;
        if (l >= ql && r <= qr) return seg[node];
        push(node, l, r);
        int m = (l + r) / 2;
        return query(ql, qr, left(node), l, m) + query(ql, qr, right(node), m + 1, r);
    }

    void update(int ql, int qr, T plus, int node = 1, int l = 1, int r = -1) {
        if (r == -1) r = n;
        if (l > qr || r < ql) return;
        if (l >= ql && r <= qr) {
            add(node, r - l + 1, plus);
            return;
        }
        push(node, l, r);
        int m = (l + r) / 2;
        update(ql, qr, plus, left(node), l, m);
        update(ql, qr, plus, right(node), m + 1, r);
        seg[node] = seg[left(node)] + seg[right(node)];
    }

private:
    int n;
    std::vector<T> v, seg, lazy;

    inline int left(int x) {
        return 2 * x;
    }

    inline int right(int x) {
        return 2 * x + 1;
    }

    inline void add(int node, int len, T plus) {
        seg[node] += plus * len;
        lazy[node] += plus;
    }

    inline void push(int node, int l, int r) {
        if (lazy[node] == 0) return;
        int m = (l + r) / 2;
        add(left(node), m - l + 1, lazy[node]);
        add(right(node), r - m, lazy[node]);
        lazy[node] = 0;
    }

    void init(int node, int l, int r) {
        if (l == r) {
            seg[node] = v[l];
            return;
        }
        int m = (l + r) / 2;
        init(left(node), l, m);
        init(right(node), m + 1, r);
        seg[node] = seg[left(node)] + seg[right(node)];
        return;
    }   

};

} // namespace ecangte

template <typename T> 
using SegTree = ecangte::LazySegmentTree<T>;

#endif // SEGMENT_TREE_RANGE_SUM_ADD_HPP