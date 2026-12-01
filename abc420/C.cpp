#include <bits/stdc++.h>
using namespace std;

int main() {
    int len, query_count;
    cin >> len >> query_count;

    vector<vector<int>> seq(2, vector<int>(len));
    for (int i = 0; i < 2; ++i) {
        long long sum = 0;
        for (int& n : seq.at(i)) {
            cin >> n;
            sum += n;
        }
    }

    auto get_min = [&](int idx) -> int {
        return min(seq.at(0).at(idx), seq.at(1).at(idx));
    };

    long long sum = 0;
    for (int i = 0; i < len; ++i) sum += get_min(i);

    for (int i = 0; i < query_count; ++i) {
        char c;
        int idx, val;
        cin >> c >> idx >> val;
        --idx;

        sum -= get_min(idx);

        seq.at(c == 'B').at(idx) = val;
        sum += get_min(idx);

        cout << sum << endl;
    }
}