#include <bits/stdc++.h>
using namespace std;

int main() {
    int student_count, query_count;
    cin >> student_count >> query_count;

    vector<long long> values(student_count);
    for (long long& n : values) cin >> n;

    unordered_set<long long> ng;

    auto is_safe = [&](int s1, int s2) -> bool {
        return !ng.contains(values.at(s1) + values.at(s2));
    };

    for (int i = 0; i < query_count; ++i) {
        int type;
        cin >> type;

        if (type == 1) {
            long long n;
            cin >> n;

            ng.insert(n);
        } else if (type == 2) {
            int a, b;
            cin >> a >> b;
            --a;
            --b;

            cout << (is_safe(a, b) ? "YES" : "NO") << endl;
        } else {
            int l, r;
            cin >> l >> r;
            --l;
            --r;

            int cnt = 0;
            for (int i = 0; i < (r - l + 1) / 3; ++i) {
                int s = l + 3 * i;
                if (is_safe(s, s + 1) && is_safe(s + 1, s + 2) &&
                    is_safe(s + 2, s))
                    ++cnt;
            }

            cout << cnt << endl;
        }
    }
}