
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int INF=1e9;

void solve(){
    int n,m,d;
    cin>>n>>m>>d;

    vector<int>arr(m);
    vector<bool>affected(n+1,false);

    for(int i=0;i<m;i++){
        cin>>arr[i];
        affected[arr[i]]=true;
    }

    vector<vector<int>>t(n+1);

    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        t[u].push_back(v);
        t[v].push_back(u);
    }

    vector<int>down(n+1,-INF);

    for(auto x:arr){
        down[x]=0;
    }

    function<void(int,int)>dfs1=[&](int u,int p){
        for(int v:t[u]){
            if(v==p)continue;

            dfs1(v,u);

            if(down[v]!=-INF){
                down[u]=max(down[u],down[v]+1);
            }
        }
    };

    dfs1(1,0);

    vector<int>up(n+1,-INF);

    function<void(int,int)>dfs2=[&](int u,int p){

        int best1=-INF,best2=-INF;
        int bestnode=-1;

        for(int v:t[u]){
            if(v==p)continue;

            if(down[v]>best1){
                best2=best1;
                best1=down[v];
                bestnode=v;
            }else if(down[v]>best2){
                best2=down[v];
            }
        }

        for(int v:t[u]){
            if(v==p)continue;

            int sibling=(v==bestnode ? best2 : best1);

            // Sibling contribution
            if(sibling!=-INF){
                up[v]=max(up[v],2+sibling);
            }

            // Parent's outside-subtree contribution
            if(up[u]!=-INF){
                up[v]=max(up[v],1+up[u]);
            }

            // Parent itself is affected
            if(affected[u]){
                up[v]=max(up[v],1LL);
            }

            dfs2(v,u);
        }
    };

    dfs2(1,0);

    int ans=0;

    for(int i=1;i<=n;i++){
        if(max(down[i],up[i])<=d){
            ans++;
        }
    }

    cout<<ans<<"\n";
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
