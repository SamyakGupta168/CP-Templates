#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class SegTree {
public:
    int n;
    vector<ll> tree, lazy;

    SegTree(vector<ll>& a) {
        n = a.size();
        tree.resize(4 * n);
        lazy.resize(4 * n, 0);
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

    void push(int node, int l, int r) {
        if (lazy[node] == 0) return;

        tree[node] += (r - l + 1) * lazy[node];

        if (l != r) {
            lazy[2 * node + 1] += lazy[node];
            lazy[2 * node + 2] += lazy[node];
        }

        lazy[node] = 0;
    }

    // Point Update: Set a[idx] = val
    void update(int node, int l, int r, int idx, ll val) {
        push(node, l, r);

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

    // Range Update: Add val to [ql, qr]
    void updateRange(int node, int l, int r, int ql, int qr, ll val) {
        push(node, l, r);

        if (r < ql || l > qr) return;

        if (ql <= l && r <= qr) {
            lazy[node] += val;
            push(node, l, r);
            return;
        }

        int mid = (l + r) / 2;

        updateRange(2 * node + 1, l, mid, ql, qr, val);
        updateRange(2 * node + 2, mid + 1, r, ql, qr, val);

        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    // Range Sum Query
    ll query(int node, int l, int r, int ql, int qr) {
        push(node, l, r);

        if (r < ql || l > qr) return 0;

        if (ql <= l && r <= qr)
            return tree[node];

        int mid = (l + r) / 2;

        return query(2 * node + 1, l, mid, ql, qr)
             + query(2 * node + 2, mid + 1, r, ql, qr);
    }

    // Wrapper Functions

    void update(int idx, ll val) {
        update(0, 0, n - 1, idx, val);
    }

    void updateRange(int l, int r, ll val) {
        updateRange(0, 0, n - 1, l, r, val);
    }

    ll query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }
};