#include <iostream>
#include <vector>
using namespace std;

// Approach: For a threshold, encode each pair as (#values >= threshold) - 1.
// Keeping the middle two maps adjacent signs to sign(left + right).
// Ignore zeros (identity). Count positives minus runs of negatives.
// This score cannot increase: merging equal signs never helps, and
// cancelling opposite signs costs a positive and removes at most one run.
// Conversely, collapse each negative run first, then cancel opposite
// neighbors until one sign remains. A positive score guarantees a plus.
// Binary search the highest threshold for which both survivors qualify.
// Time O(n log(n + 1)), space O(n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    while (tests--) {
        int n;
        cin >> n;
        vector<int> a(n), b(n);
        for (int &v : a) cin >> v;
        for (int &v : b) cin >> v;

        auto possible = [&](int threshold) {
            int score = 0;
            bool negative = false;
            for (int i = 0; i < n; ++i) {
                int sign = (a[i] >= threshold) + (b[i] >= threshold) - 1;
                if (sign == 0) continue;
                if (sign > 0) ++score;
                else if (!negative) --score;
                negative = sign < 0;
            }
            return score > 0;
        };

        int low = 1, high = 2 * n + 1;
        while (high - low > 1) {
            int mid = (low + high) / 2;
            if (possible(mid)) low = mid;
            else high = mid;
        }
        cout << low << '\n';
    }
}
