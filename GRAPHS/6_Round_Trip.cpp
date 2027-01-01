#include<bits/stdc++.h>
using namespace std;

vector<int> parent;
vector<bool> visited;
vector<int> cycle;

bool dfs(int u, int par, vector<vector<int>>& adj){
    visited[u]=true;
    parent[u]=par;
    for(int v:adj[u]){
        if(!visited[v]){
            if(dfs(v, u, adj)){
                return true;
            }
        }
        else if(v!=par){
            cycle.push_back(v);
            int curr=u;
            while(curr!=v){
                cycle.push_back(curr);
                curr=parent[curr];
            }
            cycle.push_back(v);
            reverse(cycle.begin(), cycle.end());
            return true;
        }
    }
    return false;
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
    parent.resize(n, 0);
    visited.resize(n, false);
    for(int i=0;i<n;i++){
        if(!visited[i]){
            if(dfs(i, -1, adj)){
                cout<<cycle.size()<<'\n';
                for(int x:cycle){
                    cout<<x+1<<' ';
                }
                cout<<'\n';
                return 0;
            }
        }
    }
    cout<<"IMPOSSIBLE\n";
}