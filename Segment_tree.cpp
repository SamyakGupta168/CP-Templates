#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class SegTree {
public:
    int n;
    vector<ll> tree;

    SegTree(vector<ll>& a) {
        n = a.size();
        tree.resize(4 * n);
        build(0, 0, n - 1, a);
    }

    void build(int node, int l, int r, vector<ll>& a) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }

        int mid = (l + r) / 2;
        build(2 * node + 1, l, mid, a);
        build(2 * node + 2, mid + 1, r, a);

        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    void update(int node, int l, int r, int idx, ll val) {
        if (l == r) {
            tree[node] = val;
            return;
        }

        int mid = (l + r) / 2;

        if (idx <= mid)
            update(2 * node + 1, l, mid, idx, val);
        else
            update(2 * node + 2, mid + 1, r, idx, val);

        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    ll query(int node, int l, int r, int ql, int qr) {
        if (r < ql || l > qr) return 0;
        if (ql <= l && r <= qr) return tree[node];

        int mid = (l + r) / 2;

        return query(2 * node + 1, l, mid, ql, qr)
             + query(2 * node + 2, mid + 1, r, ql, qr);
    }

    void update(int idx, ll val) {
        update(0, 0, n - 1, idx, val);
    }

    ll query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }
};