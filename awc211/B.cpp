#include <bits/stdc++.h>
using namespace std;

int main() {
    int pic_count;
    cin >> pic_count;

    int prev;
    cin >> prev;

    long long sum = 0;
    for (int i = 1; i < pic_count; ++i) {
        int n;
        cin >> n;

        sum += (n > prev ? n - prev : n - prev + 86400);
        prev = n;
    }

    cout << sum << endl;
}