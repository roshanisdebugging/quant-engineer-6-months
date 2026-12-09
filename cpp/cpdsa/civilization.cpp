
#include <bits/stdc++.h>
using namespace std;

#define sanjona ios::sync_with_stdio(false);cin.tie(nullptr);
#define int long long

class DSU{
public:
    int n;
    vector<int> par,size,diam;
    int comp;

    DSU(int n){
        this->n=n;
        comp=n;
        par.resize(n+1);
        size.resize(n+1);
        diam.assign(n+1,0);

        for(int i=1;i<=n;i++){
            par[i]=i;
            size[i]=1;
        }
    }

    int find(int x){
        if(par[x]==x)return x;
        return par[x]=find(par[x]);
    }

    bool unite(int x,int y){
        x=find(x);
        y=find(y);

        if(x==y)return false;

        if(size[x]<size[y])swap(x,y);

        par[y]=x;
        size[x]+=size[y];

        diam[x]=max({
            diam[x],
            diam[y],
            (diam[x]+1)/2+(diam[y]+1)/2+1
        });

        comp--;
        return true;
    }

    int no_of_components(){
        return comp;
    }

    int size_of_component(int x){
        return size[find(x)];
    }
};

void solve(){
    int n,m,q;
    cin>>n>>m>>q;

    vector<vector<int>>t(n+1);
    DSU dsu(n);

    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;

        t[u].push_back(v);
        t[v].push_back(u);

        dsu.unite(u,v);
    }

    vector<bool>visited(n+1,false);

    function<int(int,int,int&)>dfs=[&](int u,int p,int &diam){
        int best1=0,best2=0;

        visited[u]=true;

        for(int v:t[u]){
            if(v==p)continue;

            int g=dfs(v,u,diam)+1;

            if(g>best1){
                best2=best1;
                best1=g;
            }else if(g>best2){
                best2=g;
            }
        }

        diam=max(diam,best1+best2);

        return best1;
    };

    for(int i=1;i<=n;i++){
        if(!visited[i]){
            int d=0;

            dfs(i,0,d);

            dsu.diam[dsu.find(i)]=d;
        }
    }

    while(q--){
        int type;
        cin>>type;

        if(type==1){
            int u;
            cin>>u;

            cout<<dsu.diam[dsu.find(u)]<<"\n";
        }else{
            int u,v;
            cin>>u>>v;

            dsu.unite(u,v);
        }
    }
}

signed main(){
    sanjona;
    solve();
    return 0;
}
