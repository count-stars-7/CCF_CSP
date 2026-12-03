// #include <iostream>
// #include <vector>
// using namespace std;
// vector<vector<int>>g;
// vector<int>a;//节点i的权重
// vector<bool>vis;
// vector<bool>mex;

// void dfs(int x,int fa,int y){
//     vis[x]=true;
//     for(int start:g[x]){
//         if(start==fa)   continue;
//         if(start==y)    return;
//         dfs(start,x,y);
//     }
//     vis[x]=false;
// }

// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int n,m;cin>>n>>m;
//     g.resize(n,vector<int>(n));a.resize(n);path.resize(n);vis.resize(n,false);
//     for(int i=1;i<=n;i++){
//         cin>>a[i];
//     }
//     for(int i=1;i<n;i++){
//         int u,v;cin>>u>>v;
//         g[u].push_back(v);
//         g[v].push_back(u);
//     }
//     for(int i=1;i<=m;i++){
//         int x,y;cin>>x>>y;
//         dfs(x,y);vis[x]=true;
//         for(auto e:vis){
//             if(e){
//                 mex[a[e]]=true;
//             }
//         }   
//         for(int i=0;i<n;i++){
//             if(mex[i]==false)
//                 cout<<i<<"\n";
//         }     
//     }
//     return 0;
// }













#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> g;
vector<int> a;
vector<bool> vis;
bool found;

// dfs：从u出发，找终点t，把路径上点vis标记true
void dfs(int u, int fa, int t) {
    vis[u] = true;
    if (u == t) {
        found = true;
        return;
    }
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs(v, u, t);
        if (found) return;
    }
    vis[u] = false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    g.resize(n + 1);
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    while (m--) {
        int x, y;
        cin >> x >> y;
        fill(vis.begin(), vis.end(), false);
        vis.resize(n + 1, false);
        found = false;
        dfs(x, -1, y);

        vector<bool> mex(n, false);
        for (int node = 1; node <= n; ++node) {
            if (vis[node]) {
                mex[a[node]] = true;
            }
        }
        int ans = 0;
        while (ans < n && mex[ans]) ans++;
        cout << ans << '\n';
    }
    return 0;
}
