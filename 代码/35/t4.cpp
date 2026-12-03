#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
typedef long long ll;
const ll INF = 1e18;

int main(){
    int n,m;cin>>n>>m;
    vector<pair<ll,ll>>dot;
    int tot=n;
    while(tot--){
        ll x,y;cin>>x>>y;
        dot.push_back({x,y});
    }
    vector<vector<ll>>g(n,vector<ll>(n,INF));
    vector<vector<ll>>zhan(m,vector<ll>(4));

    for(int j=0;j<m;j++){
        vector<ll>temp;//存在这个基站范围内的点
        ll x,y,r,t;cin>>x>>y>>r>>t;
        zhan[j][0]=x;zhan[j][1]=y;zhan[j][2]=r;zhan[j][3]=t;
        for(int i=0;i<n;i++){
            if(dot[i].first>=(x-r)&&dot[i].second>=(y-r)
                &&dot[i].first<=(x+r)&&dot[i].second<=(y+r))
            {
                temp.push_back(i);
            }
        }
        int len=temp.size();
        for(int p=0;p<len;p++){
            for(int k=p+1;k<len;k++){
                g[temp[p]][temp[k]]=t;
                g[temp[k]][temp[p]]=t;
            }
        }
    }  

    vector<bool>vis(n,false);
    vector<ll>dis(n,INF);
    dis[0]=0;
    for(int i=0;i<n;i++){
        int u=-1;//标志位
        ll min_d = INF;
        for(int j=0;j<n;j++){
            if(!vis[j]&&(min_d>dis[j])){
                u=j;
                min_d=dis[j];
            }
        }
        vis[u]=true;
        for(int j=0;j<n;j++){
            if(!vis[j]){
                dis[j]=min(dis[j],dis[u]+g[u][j]);
            }
        }
    }

    if(dis[n-1]==INF) cout << "Nan";
    else    cout<<dis[n-1];

    return 0;

}