#include<bits/stdc++.h>
using namespace std;

vector<int> dx={0, 0, 1, -1};
vector<int> dy={1, -1, 0, 0};
vector<char> dir={'R', 'L', 'D', 'U'};

bool isValid(int x, int y, int n, int m){
    if(x<0 || x==n || y<0 || y==m) return false;
    return true;
}

void bfs(int i, int j, vector<string>& map){
    int n=map.size(), m=map[0].size();

    vector<vector<int>> distance(n, vector<int>(m, INT_MAX));
    distance[i][j]=0;

    queue<pair<int, int>> q;
    q.push({i, j});

    int fx=-1, fy=-1;
    while(!q.empty()){
        auto [x, y]=q.front();
        q.pop();
        if(map[x][y]=='B'){
            fx=x, fy=y;
            break;
        }
        map[x][y]='#';
        for(int d=0;d<4;d++){
            int u=x+dx[d], v=y+dy[d];
            if(isValid(u, v, n, m)){
                if(map[u][v]!='#' && distance[u][v]>distance[x][y]+1){
                    distance[u][v]=distance[x][y]+1;
                    q.push({u, v});
                }  
            }
        }
    }
    if(fx==-1){
        cout<<"NO\n";
        return;
    }

    string ans="";
    int x=fx, y=fy;
    while(x!=i || y!=j){
        for(int d=0;d<4;d++){
            int u=x+dx[d], v=y+dy[d];
            if(isValid(u,v,n,m) &&
               distance[u][v]==distance[x][y]-1){
                ans+=dir[d];
                x=u;
                y=v;
                break;
            }
        }
    }
    reverse(ans.begin(), ans.end());
    for(int i=0;i<ans.size();i++){
        if(ans[i]=='L') ans[i]='R';
        else if(ans[i]=='R') ans[i]='L';
        else if(ans[i]=='D') ans[i]='U';
        else ans[i]='D';
    }
    cout<<"YES\n";
    cout<<distance[fx][fy]<<'\n';
    cout<<ans<<'\n';
}

int main(){
    int n, m;
    cin>>n>>m;
    vector<string> map(n);
    for(int i=0;i<n;i++) cin>>map[i];

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(map[i][j]=='A'){
                bfs(i, j, map);
                return 0;
            }
        }
    }
}