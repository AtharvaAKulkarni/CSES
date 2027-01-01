// TRY BELLMAN FORD ON NEGATED WEIGHTS
// ALSO CHECK IF THE CYCLE REACHES THE END - bfs from 

#include<bits/stdc++.h>
using namespace std;
#define int long long

void dfs(int node, vector<bool>& canReach, vector<vector<int>>& adj){
    canReach[node]=true;
    for(int v:adj[node]){
        if(!canReach[v]){
            dfs(v, canReach, adj);
        }
    }
}

void solve(){
    int n, m;
    cin>>n>>m;
    vector<vector<int>> edges;
    vector<vector<int>> rev(n);
    int a, b, c;
    for(int i=0;i<m;i++){
        cin>>a>>b>>c;
        a--;b--;
        edges.push_back({a, b, -c});
        rev[b].push_back(a);
    }
    vector<bool> canReach(n, false);
    dfs(n-1, canReach, rev);

    vector<int> distance(n, LLONG_MAX);
    distance[0]=0;

    for(int i=0;i<n-1;i++){
        for(auto e:edges){
            int u=e[0], v=e[1], d=e[2];
            if(distance[u]!=LLONG_MAX && distance[u]+d<distance[v]){
                distance[v]=distance[u]+d;
            }
        }
    }

    for(auto e:edges){
        int u=e[0], v=e[1], d=e[2];
        if(distance[u]!=LLONG_MAX && distance[u]+d<distance[v] && canReach[v]){
            cout<<-1<<'\n';
            return;
        }
    }
    
    cout<<-distance[n-1]<<'\n';
}

signed main(){
    solve();
    return 0;
}