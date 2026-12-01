

#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    long long a, b, r;
    cin >> a >> b >> r;
    
    long long x = 0;

    for (int i = 60; i >= 0; i--) {

        long long bit = 1LL << i;

        if ((a & bit) == (b & bit)) continue;
        if (bit > r - x) continue;

        long long curr = abs((a ^ x) - (b ^ x));
        long long nxt = abs((a ^ (x | bit)) - (b ^ (x | bit)));

        if (nxt < curr) {
            x |= bit;
        }
    }

    cout << abs((a ^ x) - (b ^ x)) << '\n';
}


int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
