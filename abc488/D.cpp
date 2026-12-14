#include <bits/stdc++.h>
using namespace std;

int main() {
    int vertex_count;
    cin >> vertex_count;

    bool debug = false;

    vector<int> next(vertex_count);
    vector<vector<int>> prev(vertex_count);
    for (int i = 0; i < vertex_count; ++i) {
        int u;
        cin >> u;
        --u;

        next.at(i) = u;
        prev.at(u).push_back(i);
    }

    long long sum = 0;
    vector<int> dist(vertex_count, -1);  //  閉路長計算/処理済チェック用
    for (int i = 0; i < vertex_count; ++i) {
        if (dist.at(i) != -1) continue;

        //  閉路中の任意の 1 頂点を探す (基準点)
        int start = i;
        int d = 0;
        while (dist.at(start) == -1) {
            dist.at(start) = d++;
            start = next.at(start);
        }
        int cycle_len = d - dist.at(start);

        if (debug)
            cout << "start : " << start + 1 << ", cycle : " << cycle_len
                 << endl;

        //  基準点到達までの連結成分の各頂点の操作回数を求める (mod cycle_len)
        vector<int> cnts(cycle_len);
        cnts.at(0) = 1;
        int op = 0;
        vector<int> vec = {start};
        while (!vec.empty()) {
            vector<int> new_vec;
            for (int u : vec) {
                for (int v : prev.at(u)) {
                    if (v == start) continue;
                    dist.at(v) = 0;
                    new_vec.push_back(v);
                }
            }

            if (debug) {
                cout << '\t' << op + 1 << " :";
                for (int u : new_vec) cout << ' ' << u + 1;
                cout << endl;
            }

            cnts.at(++op % cycle_len) += new_vec.size();
            vec = move(new_vec);
        }

        for (int n : cnts) sum += 1LL * n * (n - 1) / 2;
    }

    cout << sum << endl;
}