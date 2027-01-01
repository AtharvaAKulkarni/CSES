// graph coloring
#include<bits/stdc++.h>
using namespace std;

bool dfs(int u, vector<int>& color, vector<vector<int>>& adj){
    for(int v:adj[u]){
        if(color[u]==color[v]) return false;
        if(color[v]==-1){
            color[v]=(color[u]==1)?2:1;
            if(!dfs(v, color, adj)){
                return false;
            }
        }
    }
    return true;
}

int main(){
    int n, m;
    cin>>n>>m;
    vector<vector<int>> adj(n);
    int u, v;
    for(int i=0;i<m;i++){
        cin>>u>>v;
        u--;v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> color(n, -1);
    for(int i=0;i<n;i++){
        if(color[i]==-1){
            color[i]=1;
            if(!dfs(i, color, adj)){
                cout<<"IMPOSSIBLE\n";
                return 0;
            };
        }
    }
    for(int x:color) cout<<x<<' ';
}