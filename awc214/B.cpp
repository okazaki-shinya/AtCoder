#include <bits/stdc++.h>
using namespace std;

int main() {
    int locker_count, target_count;
    cin >> locker_count >> target_count;

    vector<bool> need_key(locker_count);
    for (int i = 0; i < target_count; ++i) {
        int n;
        cin >> n;

        need_key.at((n - 1) / 2) = true;
    }

    int cnt = 0;
    for (bool b : need_key) cnt += b;

    cout << cnt << endl;
}