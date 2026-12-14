#include <bits/stdc++.h>
using namespace std;

int main() {
    int len;
    string str;
    cin >> len >> str;

    vector<int> pos;
    vector<int> ps(len + 1);
    for (int i = 0; i < len; ++i) {
        ps.at(i + 1) = ps.at(i);
        if (str.at(i) == '1') {
            pos.push_back(i);
            ++ps.at(i + 1);
        }
    }

    int one_cnt = ps.back();
    int max_cnt = 0;
    for (int i = 0; i < len - one_cnt + 1; ++i) {
        int cnt = ps.at(i + one_cnt) - ps.at(i);
        max_cnt = max(max_cnt, cnt);
    }

    cout << one_cnt - max_cnt << endl;
}