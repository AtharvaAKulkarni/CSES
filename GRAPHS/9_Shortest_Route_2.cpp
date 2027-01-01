#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n, m, q;
    cin>>n>>m>>q;
    int a, b, c;
    vector<vector<int>> distance(n, vector<int>(n, LLONG_MAX));
    for(int i=0;i<n;i++) distance[i][i]=0;
    for(int i=0;i<m;i++){
        cin>>a>>b>>c;
        a--;b--;
        distance[a][b]=min(distance[a][b], c);
        distance[b][a]=min(distance[b][a], c);
    }
    for(int k=0;k<n;k++){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(distance[i][k]!=LLONG_MAX && distance[k][j]!=LLONG_MAX)
                distance[i][j]=min(distance[i][j], distance[i][k]+distance[k][j]);
            }
        }
    }
    int u, v;
    for(int i=0;i<q;i++){
        cin>>u>>v;
        u--;v--;
        if(distance[u][v]==LLONG_MAX){
            cout<<-1<<'\n';
        }
        else cout<<distance[u][v]<<'\n';
    }
}

signed main(){
    solve();
    return 0;
}