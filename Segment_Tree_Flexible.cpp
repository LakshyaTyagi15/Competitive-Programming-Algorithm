#include <bits/stdc++.h>

using namespace std;

template <typename Info,
          auto Merge = [](const Info &a, const Info &b) { return a + b; },
          Info DefaultValue = 0, typename Tag = Info,
          auto Apply = [](const Info &a, const Tag &val,
                          int len) { return a + val * len; },
          auto Compose = [](const Tag &a, const Tag &b) { return a + b; }>
struct SegmentTree {
    int n;
    vector<Info> seg;
    vector<Tag> lazy;
    vector<bool> has_lazy;

    SegmentTree(int m) : n(m) {
        seg.resize(4 * n + 10, DefaultValue);
        lazy.resize(4 * n + 10);
        has_lazy.resize(4 * n + 10, false);
    }

    template <typename T>
    SegmentTree(const vector<T> &a) : SegmentTree(a.size()) {
        if (n > 0)
            build(0, 0, n - 1, a);
    }

    void pull(int i) { seg[i] = Merge(seg[2 * i + 1], seg[2 * i + 2]); }

    void apply(int i, int l, int r, const Tag &val) {
        seg[i] = Apply(seg[i], val, r - l + 1);

        if (l == r)
            return;

        if (has_lazy[i])
            lazy[i] = Compose(lazy[i], val);
        else
            lazy[i] = val;

        has_lazy[i] = true;
    }

    void push(int i, int l, int r) {
        if (!has_lazy[i] || l == r)
            return;

        int mid = l + (r - l) / 2;

        apply(2 * i + 1, l, mid, lazy[i]);
        apply(2 * i + 2, mid + 1, r, lazy[i]);

        has_lazy[i] = false;
    }

    template <typename T> void build(int i, int l, int r, const vector<T> &a) {
        if (l == r) {
            seg[i] = a[l];
            return;
        }

        int mid = l + (r - l) / 2;

        build(2 * i + 1, l, mid, a);
        build(2 * i + 2, mid + 1, r, a);

        pull(i);
    }

    void update(int i, int l, int r, int x, int y, const Tag &val) {
        if (x > r || y < l)
            return;

        if (x <= l && r <= y) {
            apply(i, l, r, val);
            return;
        }

        push(i, l, r);

        int mid = l + (r - l) / 2;

        update(2 * i + 1, l, mid, x, y, val);
        update(2 * i + 2, mid + 1, r, x, y, val);

        pull(i);
    }

    Info query(int i, int l, int r, int x, int y) {
        if (x > r || y < l)
            return DefaultValue;

        if (x <= l && r <= y)
            return seg[i];

        push(i, l, r);

        int mid = l + (r - l) / 2;

        return Merge(query(2 * i + 1, l, mid, x, y),
                     query(2 * i + 2, mid + 1, r, x, y));
    }

    void update(int i, const Tag &val) { update(i, i, val); }

    void update(int l, int r, const Tag &val) {
        if (n > 0 && l <= r)
            update(0, 0, n - 1, l, r, val);
    }

    Info query(int i) { return query(i, i); }

    Info query(int l, int r) {
        if (n == 0 || l > r)
            return DefaultValue;

        return query(0, 0, n - 1, l, r);
    }
};