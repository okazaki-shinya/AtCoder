#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    string s1, s2, tg;
    cin >> s1 >> s2 >> tg;

    constexpr long long kMod = 998244353;

    //  i 文字 と　j 文字使用して、i + j 文字分を作れる組み合わせの数
    vector<vector<long long>> dp(m + 1, vector<long long>(n + 1));
    dp.at(0).at(0) = 1;
    for (int i = 0; i < n; ++i) {
        dp.at(0).at(i + 1) = dp.at(0).at(i) && tg.at(i) == s1.at(i);
    }
    for (int i = 0; i < m; ++i) {
        dp.at(i + 1).at(0) = dp.at(i).at(0) && tg.at(i) == s2.at(i);
    }

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            long long& t = dp.at(i).at(j);
            int idx = i + j - 1;
            if (s1.at(j - 1) == tg.at(idx)) t += dp.at(i).at(j - 1);
            if (s2.at(i - 1) == tg.at(idx)) t += dp.at(i - 1).at(j);
            t %= kMod;
        }
    }

    cout << dp.at(m).at(n) << endl;
}