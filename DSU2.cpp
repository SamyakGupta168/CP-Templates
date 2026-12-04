#include<bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> par, size;
    public:
    DSU(int n) {
        par.resize(n+1);
        size.resize(n+1);
        for(int i=0;i<=n;i++) {
            par[i] = i;
            size[i] = 1;
        }
    }

    int parent(int node) {
        if(node == par[node]) return node;
        return par[node] = parent(par[node]);
    }

    void unite(int u, int v) {
        int ulp_u = parent(u);
        int ulp_v = parent(v);
        if(ulp_u == ulp_v) return;
        if(size[ulp_u] < size[ulp_v]) {
            par[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        } else {
            par[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
