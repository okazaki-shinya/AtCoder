#include <bits/stdc++.h>
using namespace std;

int main() {
    string num_str;
    cin >> num_str;

    while (num_str.back() == '0') num_str.pop_back();
    if (num_str.back() == '.') num_str.pop_back();

    cout << num_str << endl;
}