 #include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;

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
    vector<int> down(n + 1, 0), subtree(n + 1, 0);

    function<int(int,int)> dfs = [&](int u, int p) {
        subtree[u] = 1;

        for (int v : t[u]) {
            if (v == p) continue;

            dfs(v, u);

            subtree[u] += subtree[v];
            down[u] += down[v] + subtree[v];
        }

        return subtree[u];
    };

    dfs(1, 0);
    vector<int> up(n + 1, 0);
    function<void(int,int)>dfs2=[&](int u,int p){
        vector<int>child;
        for(int v:t[u]){
            if(v==p)continue;
            child.push_back(v);
        }
        int k=child.size();
    }

}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int testCases = 1;
	// cin >> testCases;
	while (testCases--) solve();

	return 0;
}
