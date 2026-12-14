#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, t, u;
    cin >> s >> t >> u;

    for (char c1 : s) {
        if (c1 != u.at(0)) continue;
        for (char c2 : t) {
            if (c2 == u.at(1)) {
                cout << "Yes" << endl;
                return 0;
            }
        }
    }

    cout << "No" << endl;
}