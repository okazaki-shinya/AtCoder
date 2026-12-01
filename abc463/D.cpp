#include <bits/stdc++.h>
using namespace std;

int main() {
    int cloth_count, need_count;
    cin >> cloth_count >> need_count;

    vector<pair<int, int>> cloths;
    vector<pair<int, int>> rights;  //  <r, idx>
    cloths.reserve(cloth_count);
    rights.reserve(cloth_count);
    for (int i = 0; i < cloth_count; ++i) {
        int l, r;
        cin >> l >> r;
        cloths.emplace_back(l, r);
        rights.emplace_back(r, i);
    }

    sort(rights.begin(), rights.end());

    auto bi_search = [](int ok, int ng, int need, auto isOk) -> int {
        while (abs(ok - ng) > 1) {
            int mid = (ok + ng) / 2;

            if (isOk(mid, need))
                ok = mid;
            else
                ng = mid;
        };

        return ok;
    };

    auto isOk = [&](int dist, int need) -> bool {
        int prev = rights.front().first;
        int cnt = 1;
        for (int i = 1; i < cloth_count; ++i) {
            while (i < cloth_count &&
                   cloths.at(rights.at(i).second).first - prev < dist)
                ++i;
            if (i == cloth_count) break;

            ++cnt;
            prev = rights.at(i).first;
        }

        return cnt >= need;
    };

    int ans = bi_search(0, 1e9, need_count, isOk);
    cout << (ans == 0 ? -1 : ans) << endl;
}