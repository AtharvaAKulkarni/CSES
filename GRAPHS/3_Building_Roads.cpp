#include<bits/stdc++.h>
using namespace std;

void dfs(int u, vector<vector<int>>& adj, vector<bool>& visited){
    if(visited[u]) return;
    visited[u]=true;
    for(int v:adj[u]) dfs(v, adj, visited);
}

int main(){
    int n, m;
    cin>>n>>m;
    vector<vector<int>> adj(n);
    int x, y;
    for(int i=0;i<m;i++){
        cin>>x>>y;
        x--; y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<bool> visited(n, false);
    int ans=0;
    vector<int> nodes;
    for(int i=0;i<n;i++){
        if(!visited[i]){
            dfs(i, adj, visited);
            ans++;
            nodes.push_back(i+1);
        }
    }
    cout<<ans-1<<'\n';
    for(int i=0;i<nodes.size()-1;i++){
        cout<<nodes[i]<<' '<<nodes[i+1]<<'\n';
    }
}