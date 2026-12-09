#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
    int n;
    cin>>n;
    vector<int> a(n+1);
    int total=0;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        total+=a[i];
    }
    vector<vector<int>> g(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int>ans(n+1,0);
    vector<int>subtree(n+1,0);
    function<void(int,int,int)>dfs=[&](int u,int p,int d){
        ans[1]+=a[u]*d;
        subtree[u]=a[u];
        for(int v:g[u]){
            if(v==p) continue;
            dfs(v,u,d+1);
            subtree[u]+=subtree[v];
        }
    };
    dfs(1,0,0);
    function<void(int,int)>dfs2=[&](int u,int p){
        for(int v:g[u]){
            if(v==p) continue;
            ans[v]=ans[u]-subtree[v]+(total-subtree[v]);
            dfs2(v,u);
        }
    };
    dfs2(1,0);
    int maxx=0;
    for(int i=1;i<=n;i++){
        maxx=max(maxx,ans[i]);
        // cout<<ans[i]<<" ";
    }
    cout<<maxx<<"\n";

}

int32_t main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int testCases = 1;
	// cin >> testCases;
	while (testCases--) {
		solve();
	}

	return 0;
}
