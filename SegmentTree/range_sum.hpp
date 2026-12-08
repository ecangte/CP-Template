#ifndef SEGMENT_TREE_QUERY_SUM_HPP
#define SEGMENT_TREE_QUERY_SUM_HPP

#include <vector>

namespace ecangte {

template <typename T> 
class SegmentTree {
public:
    SegmentTree(int n, const std::vector<T>& v) : n(n), v(v) {
        seg.resize(4 * n + 5);
        init();
    }

    void init(int node = 1, int lf = 1, int rt = -1) {
        if (rt == -1) rt = n;
        if (lf == rt) return seg[node] = v[lf], void();
        int m = (lf + rt) / 2;
        init(left(node), lf, m);
        init(right(node), m + 1, rt);
        seg[node] = seg[left(node)] + seg[right(node)];
    }

    T query(int ql, int qr, int node = 1, int lf = 1, int rt = -1) {
        if (rt == -1) rt = n;
        if (lf > qr || rt < ql) return (T)0;
        if (lf >= ql && rt <= qr) return seg[node];
        int m = (lf + rt) / 2;
        return query(ql, qr, left(node), lf, m) + query(ql, qr, right(node), m + 1, rt);
    }

    void update(int pos, T val, int node = 1, int lf = 1, int rt = -1) {
        if (rt == -1) rt = n;
        if (lf == rt) return v[pos] = val, seg[node] = val, void();
        int m = (lf + rt) / 2;
        if (pos <= m)
            update(pos, val, left(node), lf, m);
        else
            update(pos, val, right(node), m + 1, rt);
        seg[node] = seg[left(node)] + seg[right(node)];
    }

private:
    int n;
    std::vector<T> v, seg;

    inline int left(int node) {
        return 2 * node;
    }
    inline int right(int node) {
        return 2 * node + 1;
    }
};

} // namespace ecangte

template <typename T> 
using SegTree = ecangte::SegmentTree<T>;

#endif // SEGMENT_TREE_QUERY_SUM_HPP