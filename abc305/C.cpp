#include <bits/stdc++.h>
using namespace std;

int main() {
    int height, width;
    cin >> height >> width;

    vector<string> grid(height);
    for (string& row : grid) cin >> row;

    auto get_first_pos = [&](bool isRowFocused, bool rev) -> int {
        if (isRowFocused) {
            for (int r = (rev ? height - 1 : 0); r >= 0 && r < height;
                 r += (rev ? -1 : 1)) {
                for (int c = 0; c < width; ++c) {
                    if (grid.at(r).at(c) == '#') return r;
                }
            }
        } else {
            for (int c = (rev ? width - 1 : 0); c >= 0 && c < width;
                 c += (rev ? -1 : 1)) {
                for (int r = 0; r < height; ++r) {
                    if (grid.at(r).at(c) == '#') return c;
                }
            }
        }

        return -1;
    };

    int top = get_first_pos(true, false);
    int bottom = get_first_pos(true, true);
    int left = get_first_pos(false, false);
    int right = get_first_pos(false, true);

    // cout << top << ' ' << bottom << ' ' << left << ' ' << right << endl;

    for (int r = top; r <= bottom; ++r) {
        for (int c = left; c <= right; ++c) {
            if (grid.at(r).at(c) == '.') {
                cout << r + 1 << ' ' << c + 1 << endl;
                return 0;
            }
        }
    }
}