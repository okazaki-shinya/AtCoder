#include <bits/stdc++.h>
using namespace std;

int main() {
    int member_count, duration;
    cin >> member_count >> duration;

    vector<string> state(member_count);
    for (string& s : state) cin >> s;

    //  会員の停止
    vector<bool> mem(member_count);
    int cnt_mem = 0;
    for (int i = 0; i < member_count; ++i) {
        const auto& s = state.at(i);
        bool b = true;
        for (char c : s) {
            if (c == '0') {
                b = false;
                break;
            }
        }
        mem.at(i) = b;
        cnt_mem += b;
    }

    //  全部 1 の場合 -> 全停止 : 少ない方
    if (cnt_mem == member_count) {
        cout << min(member_count, duration) << endl;
        return 0;
    }

    //  日の停止
    vector<bool> day(duration);
    int cnt_day = 0;
    for (int i = 0; i < duration; ++i) {
        bool b = true;
        for (int j = 0; j < member_count; ++j) {
            if (state.at(j).at(i) == '0') {
                b = false;
                break;
            }
        }
        day.at(i) = b;
        cnt_day += b;
    }

    //  網羅チェック
    for (int m = 0; m < member_count; ++m) {
        for (int d = 0; d < duration; ++d) {
            if (state.at(m).at(d) == '1' && mem.at(m) == false &&
                day.at(d) == false) {
                cout << -1 << endl;
                return 0;
            }
        }
    }

    cout << cnt_mem + cnt_day << endl;
}