#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n, m;
    cin>>n>>m;
    int a, b, c;

    vector<vector<pair<int, int>>> adj(n);
    for(int i=0;i<m;i++){
        cin>>a>>b>>c;
        a--;b--;
        adj[a].push_back({b, c});
    }

    // sssp dijkstra

    vector<int> distance(n, LLONG_MAX);
    distance[0]=0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});

    while(!pq.empty()){
        auto [d, u]=pq.top();
        pq.pop();
        if(d>distance[u]) continue;
        for(auto [v, cost]:adj[u]){
            if(distance[v]>distance[u]+cost){
                distance[v]=distance[u]+cost;
                pq.push({distance[v], v});
            }
        }
    }
    for(int i:distance){
        cout<<i<<' ';
    }
    cout<<'\n';
}

signed main(){
    solve();
    return 0;
}