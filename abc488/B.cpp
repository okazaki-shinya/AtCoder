#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    set<char> uniques;
    for (char c : s) uniques.insert(c);

    for (char c : uniques) cout << c;
    cout << endl;
}