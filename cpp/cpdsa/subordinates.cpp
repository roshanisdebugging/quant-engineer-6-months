#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n;
    cin>>n;
    vector<vector<int>>tree(n+1);
    for(int i=2;i<=n;i++){
        int p;
        cin>>p;
        tree[p].push_back(i);
        tree[i].push_back(p);
    }
    vector<int>ans(n+1,0);
    function<int(int,int)>dfs=[&](int u,int p){
        int sub=0;
        for(int v:tree[u]){
            if(v==p)continue;
            sub+=(dfs(v,u)+1);
        }
        ans[u]=sub;
        return sub;
    };
    dfs(1,0);
    for(int i=1;i<=n;i++){
        cout<<ans[i]<<" ";
    }
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

