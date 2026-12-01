#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n;
    cin >> n;
    vector<int>val(n+1,0);
    for(int i=1;i<=n;i++){
        cin >> val[i];
        if(val[i]==0) val[i]=-1;
    }
    vector<vector<int>> t(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    vector<int> down(n + 1, 0);
    function<void(int,int)> dfs = [&](int u, int p) {
        down[u] = val[u];
        for (int v : t[u]) {
            if (v == p) continue;
            dfs(v, u);
            down[u] += max(0LL, down[v]);
        }
    };
    dfs(1, 0);
    vector<int> ans(n + 1, 0);
    ans[1]=down[1];
    function<void(int,int)>dfs2=[&](int u,int v){
        for(int x:t[u]){
            if(x==v) continue;
            ans[x]=down[x]+max(0LL,ans[u]-max(0LL,down[x]));
            dfs2(x,u);
        }
    };
    dfs2(1,0);
    for(int i=1;i<=n;i++){
        cout<<ans[i]<<" ";
    }

}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
