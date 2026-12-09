
#include <bits/stdc++.h>
using namespace std;

#define int long long

const int mod = 1e9 + 7;

int power(int a, int b) {
    int ans = 1;

    while (b > 0) {
        if (b % 2 == 1)
            ans = (ans * a) % mod;

        a = (a * a) % mod;
        b /= 2;
    }

    return ans;
}

const int N = 200005;

vector<int> fact(N, 1);
vector<int> invF(N, 1);

void precompute() {
    for (int i = 1; i < N; i++) {
        fact[i] = (fact[i - 1] * i) % mod;
    }

    invF[N - 1] = power(fact[N - 1], mod - 2);

    for (int i = N - 2; i >= 0; i--) {
        invF[i] = (invF[i + 1] * (i + 1)) % mod;
    }
}

void solve() {
    int n;
    cin >> n;

    vector<vector<int>> t(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        t[u].push_back(v);
        t[v].push_back(u);
    }

    vector<int> subtree(n + 1, 1);

    // DFS 1: Calculate subtree sizes
    function<void(int,int)> dfs = [&](int u, int p) {
        for (int v : t[u]) {
            if (v == p) continue;

            dfs(v, u);
            subtree[u] += subtree[v];
        }
    };

    dfs(1, 0);

    vector<int> dp(n + 1, 1);

    // DFS 2: Calculate DP for root = 1
    function<void(int,int)> dfs2 = [&](int u, int p) {

        dp[u] = fact[subtree[u] - 1];

        for (int v : t[u]) {
            if (v == p) continue;

            dfs2(v, u);

            dp[u] = dp[u] * invF[subtree[v]] % mod;
            dp[u] = dp[u] * dp[v] % mod;
        }
    };

    dfs2(1, 0);

    vector<int> ans(n + 1, 0);

    ans[1] = dp[1];

    // DFS 3: Rerooting
    function<void(int,int)> dfs3 = [&](int u, int p) {
        for (int v : t[u]) {
            if (v == p) continue;

            ans[v] = ans[u] * subtree[v] % mod;
            ans[v] = ans[v] * power(n - subtree[v], mod - 2) % mod;

            dfs3(v, u);
        }
    };

    dfs3(1, 0);

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << '\n';
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precompute();

    solve();

    return 0;
}
