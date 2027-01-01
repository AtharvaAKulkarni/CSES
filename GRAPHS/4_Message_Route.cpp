#include<bits/stdc++.h>
using namespace std;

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

    queue<int> q;
    q.push(0);
    vector<int> parent(n, -1);
    parent[0]=0;
    while(!q.empty()){
        int node=q.front();
        q.pop();
        // cout<<node<<'\n';
        if(node==n-1){
            // cout<<"YES\n";
            break;
        }
        for(int v:adj[node]){
            // cout<<v<<'\n';
            if(parent[v]==-1){
                q.push(v);
                parent[v]=node;
                // cout<<node<<"->"<<v<<'\n';
            }
        }
    }
    if(parent[n-1]==-1){
        cout<<"IMPOSSIBLE\n";
        return 0;
    }
    int node=n-1;
    vector<int> ans;
    while(node!=parent[node]){
        ans.push_back(node+1);
        node=parent[node];
    }
    ans.push_back(1);
    reverse(ans.begin(), ans.end());
    cout<<ans.size()<<'\n';
    for(int x:ans) cout<<x<<' ';
}