#include <bits/stdc++.h>
using namespace std;
#define int long long 

void solve(){
    int n;
    cin>>n;
    vector<vector<int>>tree(n+1);
    for(int i=0;i<n-1;i++)
    {
        int u,v;
        cin>>u>>v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    int maxD=-1e9;
    int node=0;
    function<void(int,int,int)>dfs=[&](int u,int p,int d){
        if(maxD<d){
            maxD=d;
            node=u;
        }
        for(int v:tree[u]){
            if(v==p)continue;
            dfs(v,u,d+1);
        }
    };
    dfs(1,0,0);
    maxD=-1e9;
    vector<int>distA(n+1,0);
    int snode=0;
    function<void(int,int,int)>dfs2=[&](int u,int p,int d){
        distA[u]=d;
        if(maxD<d){
            maxD=d;
            snode=u;
        }
        for(int v:tree[u]){
            if(v==p)continue;
            dfs2(v,u,d+1);
        }
    };
    dfs2(node,0,0);
    vector<int>distB(n+1,0);
    function<void(int,int,int)>dfs3=[&](int u,int p,int d){
        distB[u]=d;
        for(int v:tree[u]){
            if(v==p)continue;
            dfs3(v,u,d+1);
        }
    };
    dfs3(snode,0,0);
    for(int i=1;i<=n;i++){
        cout<<max(distA[i],distB[i])<<" ";
    }
}
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}