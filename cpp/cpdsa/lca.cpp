#include <bits/stdc++.h>
using namespace std;

#define int long long

void solve() {
    int n;
    cin>>n;
    vector<vector<int>>t(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    vector<int>depth(n+1,0);
    vector<vector<int>>up(n+1,vector<int>(log));
    function<void(int,int,int)>dfs=[&](int u,int p,int d){
        depth[u]=d;
        up[u][0]=p;
        for(int v:t[u]){
            if(v==p)continue;
            dfs(v,u,d+1);
        }
    };
    dfs(1,0,0);
    int log=22;
    vector<int>pw2(log);
    pw2[0]=1;
    for(int i=1;i<log;i++){
        pw2[i]=pw2[i-1]*2;
    }
    for(int j=1;j<log;j++){
        for(int i=1;i<=n;i++){
            up[i][j]=up[up[i][j-1]][j-1];
        }
    }
    int q;
    cin>>q;
    while(q--){
        int u,v;
        cin>>u>>v;
        if(depth[u]<depth[v])swap(u,v);
        int diff=depth[u]-depth[v];
        for(int i=log-1;i>=0;i++){
            if(diff>=pw[i]){
                u=up[u][i];
                diff-=pw[i];
            }
        }
        if(u==v){
            cout<<u<<"\n";
            continue;
        }
        for(int i=log-1;i>=0;i--){
            if(up[u][i]!=up[v][i]){
                u=up[u][i];
                v=up[v][i];
            }
        }
        cout<<up[u][0]<<"\n";
    }

}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int testCases = 1;
	// cin >> testCases;
	while (testCases--) {
		solve();
	}

	return 0;
}
