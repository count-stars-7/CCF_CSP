#include<iostream>
#include<queue>
#include<vector>

using namespace  std;

int main(){
    int n,k,x,y;
    cin>>n>>k;
    cin>>x>>y;

    vector<vector<bool>>vis(n+1,vector<bool>(n+1,false));
    queue<pair<pair<int,int>,int>>q;//x,y,step

    q.push({{x,y},0});vis[x][y]=true;
    int count=1;
    int dx[]={-1,1,-2,2,-2,2,-1,1};
    int dy[]={2,2,1,1,-1,-1,-2,-2};
    while(!q.empty()){
        auto current =q.front();
        q.pop();
        int cx=current.first.first;
        int cy=current.first.second;
        int steps=current.second;

        if(steps>=k)    continue;
        for(int i=0;i<8;i++){
            int nx=cx+dx[i];
            int ny=cy+dy[i];

            if(nx>=1&&nx<=n&&ny>=1&&ny<=n&&!vis[nx][ny]){
                vis[nx][ny]=true;
                q.push({{nx,ny},steps+1});
                count++;
            }
        }
    }
    cout<<count<<"\n";
    return 0;
}
