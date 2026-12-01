#include <bits/stdc++.h>
using namespace std;
#define int long long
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

    vector<int> subtree(n + 1, 0);
    vector<int> down(n + 1, 0);
    function<void(int, int)> dfs2 =
        [&](int u, int p) {

        subtree[u] = 1;

        for (int v : t[u]) {
            if (v == p) continue;

            dfs2(v, u);
            subtree[u] += subtree[v];
            down[u] += down[v] + subtree[v];
        }
    };

    dfs2(1, 0);
    vector<int> ans(n + 1, 0);
    ans[1] = down[1];
    function<void(int, int)> dfs3 =
        [&](int u, int p) {
        for (int v : t[u]) {
            if (v == p) continue;

            ans[v] = ans[u] - subtree[v] + (n - subtree[v]);
            dfs3(v, u);
        }
    };
    dfs3(1, 0);
    int maxi=0;
    for(int i=1;i<=n;i++){
        maxi=max(maxi,n+ans[i]);
    }
    cout<<maxi<<endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}