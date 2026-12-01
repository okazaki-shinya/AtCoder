#include <bits/stdc++.h>
using namespace std;

int main() {
    int y;
    cin >> y;

    bool isLeapYear = false;
    if (y % 400 == 0)
        isLeapYear = true;
    else if (y % 4 == 0 && y % 100 != 0)
        isLeapYear = true;

    cout << (isLeapYear ? 366 : 365) << endl;
}