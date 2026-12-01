#include <bits/stdc++.h>
using namespace std;

int main() {
    string str;
    cin >> str;

    for (int i = str.length() - 1; i > 0; --i) {
        str.at(i) = str.at(i - 1);
    }
    str.front() = '0';

    cout << str << endl;
}