#include<bits/stdc++.h>
using namespace std;

vector<int> dx={0, 0, -1, 1};
vector<int> dy={-1, 1, 0, 0};

void dfs(int i, int j, vector<string>& map){
    if(i>=map.size() || i<0 || j<0 || j>=map[0].size()) 
        return;
    if(map[i][j]=='#') 
        return;

    map[i][j]='#';
    for(int d=0;d<4;d++){
        dfs(i+dx[d], j+dy[d], map);
    }
}

int main(){
    int n, m;
    cin>>n>>m;
    vector<string> map(n);
    for(int i=0;i<m;i++){
        cin>>map[i];
    } 
    // cout<<n<<' '<<m<<'\n';
    int rooms=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(map[i][j]=='.'){
                rooms++;
                dfs(i, j, map);
            }
        }
    }

    cout<<rooms<<'\n';
}