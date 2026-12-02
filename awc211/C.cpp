#include <bits/stdc++.h>
using namespace std;

int main() {
    int theme_count, voter_count, max_agree_vote;
    cin >> theme_count >> voter_count >> max_agree_vote;

    //  <weight, idx>
    vector<pair<int, int>> weights;
    weights.reserve(theme_count);
    for (int i = 0; i < theme_count; ++i) {
        int w;
        cin >> w;

        weights.emplace_back(w, i);
    }
    sort(weights.begin(), weights.end(), greater());

    vector<int> agree_count(theme_count);
    for (int i = 0; i < voter_count - 1; ++i) {
        for (int j = 0; j < theme_count; ++j) {
            int n;
            cin >> n;

            agree_count.at(j) += n;
        }
    }

    int threshold = voter_count / 2 + 1;
    long long sum = 0;
    int agree_vote_cnt = 0;
    for (int i = 0; i < theme_count; ++i) {
        auto [weight, idx] = weights.at(i);

        if (agree_count.at(idx) < threshold) {
            sum += weight;
        } else if (agree_vote_cnt++ < max_agree_vote) {
            sum += weight;
        }
    }

    cout << sum << endl;
}