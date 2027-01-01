#include<bits/stdc++.h>
using namespace std;

int main(){
    int n, m;
    cin>>n>>m;
    vector<string> a(n);
    for(int i=0;i<n;i++) cin>>a[i];

    //step 1: multi source bfs of monsters

    queue<pair<int, int>> q;
    vector<vector<int>> distance(n, vector<int>(m, INT_MAX));

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(a[i][j]=='M'){
                distance[i][j]=0;
                q.push({i, j});
            }
        }
    }

    vector<int> dx={-1, 1, 0, 0};
    vector<int> dy={0, 0, -1, 1};
    vector<char> dir={'U', 'D', 'L', 'R'};
    while(!q.empty()){
        auto [x, y]=q.front();
        q.pop();
        for(int d=0;d<4;d++){
            int u=x+dx[d], v=y+dy[d];
            if(u<0 || u==n || v<0 || v==m || distance[u][v]!=INT_MAX || a[u][v]=='#') continue;
            distance[u][v]=distance[x][y]+1;
            q.push({u, v});
        }    
    }

    vector<vector<char>> parent(n, vector<char>(m));
    int startX=-1, startY=-1;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(a[i][j]=='A'){
                startX=i;startY=j;
                break;
            }
        }
    }
    q.push({startX, startY});
    vector<vector<int>> distanceA(n, vector<int>(m, INT_MAX));
    distanceA[startX][startY]=0;
    while(!q.empty()){
        auto [x, y]=q.front();
        q.pop();
        if(x==n-1 || x==0 || y==m-1 || y==0){
            cout<<"YES\n";
            string path="";
            while(x!=startX || y!=startY){
                char c=parent[x][y];
                path+=c;
                if(c=='U') x++;
                else if(c=='D') x--;
                else if(c=='L') y++;
                else y--;

            }
            reverse(path.begin(), path.end());
            cout<<path.size()<<'\n';
            cout<<path<<'\n';
            return 0;
        }
        for(int d=0;d<4;d++){
            int u=x+dx[d], v=y+dy[d];
            if(u<0 || u==n || 
                v<0 || v==m || 
                distanceA[u][v]!=INT_MAX || a[u][v]=='#'
            ) continue;
            if(distanceA[x][y]+1<distance[u][v]){
                distanceA[u][v]=distanceA[x][y]+1;
                parent[u][v]=dir[d];
                q.push({u, v});
            }
        }
    }
    cout<<"NO\n";
}