#include <bits/stdc++.h>
using namespace std;

int main() {
    int town_count;
    cin >> town_count;

    if (town_count <= 2) {
        cout << 0 << endl;
        return 0;
    }

    constexpr long long kMod = 998'244'353LL;

    struct UnionFind {
        vector<int> siz;
        vector<int> par;

        UnionFind(int n) : siz(n, 1), par(n) {
            iota(par.begin(), par.end(), 0);
        }

        int root(int x) {
            if (par.at(x) == x) return x;
            return par.at(x) = root(par.at(x));
        }

        bool unite(int x, int y) {
            x = root(x);
            y = root(y);

            if (x == y) return false;

            if (siz.at(x) < siz.at(y)) swap(x, y);

            par.at(y) = x;
            siz.at(x) += siz.at(y);

            return true;
        }

        int size(int x) { return siz.at(root(x)); }
    };

    struct edge {
        int u;
        int v;
        int weight;

        edge(int u_, int v_, int weight_) : u(u_), v(v_), weight(weight_) {}

        bool operator<(const edge& other) { return weight < other.weight; }
    };

    UnionFind uf(town_count);
    vector<edge> edges;
    edges.reserve(town_count - 1);
    for (int i = 0; i < town_count - 1; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        --u;
        --v;

        edges.emplace_back(u, v, w);
    }

    auto calc = [&]() -> long long {
        long long ret = 0;
        for (const auto& e : edges) {
            long long t = e.weight;
            t = t * uf.size(e.u) % kMod;
            t = t * uf.size(e.v) % kMod;
            ret = (ret + t) % kMod;

            uf.unite(e.u, e.v);
        }

        return ret;
    };

    sort(edges.begin(), edges.end());
    long long sum_max = calc();

    reverse(edges.begin(), edges.end());
    uf = UnionFind(town_count);
    long long sum_min = calc();

    cout << (sum_max - sum_min + kMod) % kMod << endl;
}