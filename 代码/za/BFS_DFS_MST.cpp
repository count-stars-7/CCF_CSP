//迷宫问题

// 给定一个 n × m 的迷宫,0 表示空地可走,1 表示墙不可走。从起点 (sx, sy) 出发,每次只能上下左右移动一格,求到达终点 (ex, ey) 的最少步数。若无法到达,输出 -1。
// 5 5
// 0 1 0 0 0
// 0 1 0 1 0
// 0 0 0 1 0
// 1 1 0 1 0
// 0 0 0 0 0
// 0 0        <- 起点 (sx, sy)
// 4 4        <- 终点 (ex, ey)


#include<bits/stdc++.h>
using namespace std;

int n, m;
int sx, sy, ex, ey;
vector<vector<int>> grid;  
int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};

int bfs(){
    vector<vector<int>> dist;  // -1 表示未访问
    dist.assign(n, vector<int>(m, -1));

    queue<pair<int,int>> q;  

    dist[sx][sy] = 0;
    q.push({sx, sy});

    while(!q.empty()){
        auto [x,y]=q.front();q.pop();
        if(x==ex&&y==ey)    return dist[x][y];

        for(auto &d:dirs){
            int nx=x+d[0],ny=y+d[1];
            if(nx<0||nx>=n||ny<0||ny>=m)    continue;//边界处理
            if(dist[nx][ny]!=-1)  continue;//已访问跳过
            if(grid[nx][ny]==1)   continue;//墙不可达

            dist[nx][ny]=dist[x][y] + 1;

            q.push({nx,ny});
        }
    }
    return -1;//不可达目标点
}



vector<vector<bool>> visited;

int best=INT_MAX;
void dfs(int x,int y,int step){
    if(x==ex&&y==ey){
        best=min(best,step);
        return;
    }

    if(step>=best)  return;//剪枝

    for (auto& d : dirs) {
        int nx = x + d[0], ny = y + d[1];
        if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
        if (grid[nx][ny] == 1 || visited[nx][ny]) continue;

        visited[nx][ny]=true;
        dfs(nx,ny,step+1);
        visited[nx][ny]=false;
    }   
}


int main() {
    
    cin >> n >> m;
    grid.assign(n, vector<int>(m));
    
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> grid[i][j];

    cin >> sx >> sy >> ex >> ey;

    cout<<"bfs:"<<bfs()<<"\n";

    visited.assign(n, vector<bool>(m, false));
    visited[sx][sy] = true;
    dfs(sx, sy, 0);
    cout << "dfs:"<<(best == INT_MAX ? -1 : best) << endl;
    return 0;
}








//dfs求带权最短路径只需要将+1换成+w
//bfs不能直接求最短路径


// 如果把 BFS 的普通队列换成按当前代价排序的优先队列,每次弹出代价最小的节点,
// 并允许"松弛更新"(即发现更小代价时重新入队),BFS 就升级成了 Dijkstra






//最短带权路径问题
// 给定 n 个点、m 条带权无向边,求起点 s 到终点 t 的最小权值和路径。
// 输入:
// n m
// u v w   (重复 m 行)
// s t

// 样例:
// 5 6
// 0 1 2
// 0 2 5
// 1 2 1
// 1 3 4
// 2 3 2
// 3 4 3
// 0 4

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < m; i++) {
        int u, v, w; cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    int s, t; cin >> s >> t;

    vector<int> dist(n, INT_MAX);
    vector<int> prev(n, -1);          // 路径前驱数组,初始 -1
    vector<int> path;                   //路径
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>>pq;//小根堆，
    // greater<>比较器先比 first，first 小的优先；first 相同再比 second，second 小的优先，堆顶为最小d的pair
    dist[s]=0;
    pq.push({0,s});
    while(!pq.empty()){
        auto [d,u]=pq.top();pq.pop();
        if(u==t)    break;
        if(d>dist[u])   continue;
        for(auto [v,w]:g[u]){
            if(dist[u]+w<dist[v]){
                dist[v]=dist[u]+w;
                prev[v] = u; //只记录前驱，不直接记录路径点
                pq.push({dist[v],v});
            }   
        }
    }

    if(dist[t] == INT_MAX){
        cout << -1 << "\n";
        return 0;
    }
    cout<<"disj:"<<dist[t]<<"\n";

    // 路径还原
    for(int cur = t; cur != -1; cur = prev[cur]){
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());

    for(int i = 0; i < (int)path.size(); i++){
        cout << path[i] << (i + 1 < (int)path.size() ? " -> " : "\n");
    }
        
    return 0;
}



//当需要求所有最短路径时可以直接用DFS，也可以将BFS修改后使用

//松弛条件 < 等长时会导致其他路径丢失，如果要求所有最短路径需要修改松弛条件 <=
//同时需改记录前驱为  vector<vector<int>> prev

// while (!pq.empty()) {
//         auto [d, u] = pq.top(); pq.pop();
//         if (d > dist[u]) continue;        // 过期条目

//         for (auto [v, w] : g[u]) {
//             int nd = dist[u] + w;
//             if (nd < dist[v]) {           // 更短:清空旧前驱,只留 u
//                 dist[v] = nd;
//                 prev[v].clear();
//                 prev[v].push_back(u);
//                 pq.push({nd, v});
//             } else if (nd == dist[v]) {   // ② 等长:追加前驱 u
//                 prev[v].push_back(u);
//             }
//         }
//     }

//     if (dist[t] == INF) { cout << "无路径\n"; return 0; }

//     // ③ 从 t 沿 prev 回溯,枚举所有最短路径
//     vector<int> path;
//     function<void(int)> dfs = [&](int u) {
//         path.push_back(u);
//         if (u == s) {
//             for (int i = (int)path.size() - 1; i >= 0; i--)
//                 cout << path[i] << (i ? " -> " : "\n");
//         } else {
//             for (int p : prev[u]) dfs(p);
//         }
//         path.pop_back();
//     };
//     dfs(t);

//     cout << "最短距离: " << dist[t] << endl;
//     return 0;
// }



// 如果只要"最短路径条数"(不枚举)
// 用 DP 计数,避免指数枚举:

// vector<long long> cnt(n, 0);
// cnt[s] = 1;
// // 在 Dijkstra 弹出 u 敲定后,对每条边松弛时:
// if (nd < dist[v]) {
//     dist[v] = nd;
//     cnt[v] = cnt[u];          // 继承条数
//     pq.push({nd, v});
// } else if (nd == dist[v]) {
//     cnt[v] += cnt[u];         // 累加条数(常取模)
// }
// // 答案:cnt[t]






//当路径存在负权时

//Dijkstra不能用于带负权图（负权与负回路），因为它本身假设当一个点 u 从堆里弹出时，
// dist[u] 已经是最终最短路，以后不会再被更新。

#include<bits/stdc++.h>

using namespace std;

struct Edge { int u, v, w; };
const int INF = 1e9;

int bellmanFord(int n, vector<Edge>& edges, int s, vector<int>& dist){
    dist.assign(n, INF);
    dist[s] = 0;

    for(int i=0;i<n-1;i++){//对每个边进行n-1次松弛
        bool update=false;
        for(auto &e:edges){
            if(dist[e.u]==INF)  continue;//不可达
            if(dist[e.u]+e.w<dist[e.v]){
                dist[e.v]=dist[e.u]+e.w;
                update=true;
            }
        }
        if(!update) break;//该次不再有更新
    }

    for(auto &e:edges){
        if (dist[e.u] == INF) continue;//不可达
        if (dist[e.u] + e.w < dist[e.v]) return 1; //第n次松弛仍然可以更新认为有负环
    }
}

int main(){
    int n, m, s;
    cin >> n >> m >> s;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

}


//相比dijkstra的对点松弛，bellman-ford对边松弛可以求出初始点到任意点的距离
//而dijkstra不做处理时只能一次求一个目标点


//思考，在bellman-ford中每次对每一个边尝试进行松弛
//虽然有update标记但实际上只解决了是否继续执行完n-1次
//而对松弛边标记处理可以让每次尝试松弛的边减少
//至于如何标记松弛方法有很多，优化结果也不同

// 优化 1：SLF（Small Label First）—— 小距离优先，2：LLL（Large Label Last）—— 大距离延后
// 优化 3：DFS 版 SPFA（判负环专用）

#include <bits/stdc++.h>
using namespace std;
bool spfa(int n, vector<vector<pair<int,int>>>& g, int s, vector<int>& dist) {
    dist.assign(n, INF);
    vector<bool> inq(n, false);//是否在队列中，用于去重
    vector<int> cnt(n, 0);//每个点入队次数，用于判负环
    queue<int> q;//存"dist 被改进、待松弛其出边"的点

    dist[s]=0;
    q.push(s);inq[s]=true;

    while(!q.empty()){//不存在还需要松弛就结束，避免bellman固定跑n-1
        int u=q.front();q.pop();
        inq[u]=false;
        for(auto [v,w]:g[u]){
            if(dist[u]+w<dist[v]){
                dist[v] = dist[u] + w;
                if(!inq[v]){
                    q.push(v);inq[v]=true;
                    if(cnt[v]++>=n-1)return false;
                }
            }
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s;
    cin >> n >> m >> s;                 // n 个点（0..n-1），m 条有向边，源点 s

    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        // 无向图再加：g[v].push_back({u, w});
    }

    vector<int> dist;
    bool ok = spfa(n, g, s, dist);

    if (!ok) {
        cout << "NEGATIVE CYCLE\n";      // 存在从 s 可达的负环
        return 0;
    }

    // 输出 s 到所有点的最短路
    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) cout << "INF";
        else                cout << dist[i];
        cout << (i + 1 < n ? " " : "\n");
    }
    return 0;
}








// 最小生成树（MST）

//首先介绍并查集
// struct DSU {
//     vector<int> fa, sz;
//     DSU(int n) : fa(n), sz(n, 1) {
//         iota(fa.begin(), fa.end(), 0);   // fa[i] = i，把 fa 填成 0, 1, 2, ..., n-1。
//     }
//     int find(int x) {
//         return fa[x] == x ? x : fa[x] = find(fa[x]);   // 路径压缩
//     }
//     bool unite(int a, int b) {
//         a = find(a); b = find(b);
//         if (a == b) return false;        // 已同集合
//         if (sz[a] < sz[b]) swap(a, b);   // 小挂大
//         fa[b] = a;
//         sz[a] += sz[b];
//         return true;
//     }
//     bool same(int a, int b) { return find(a) == find(b); }
// };








//题目：有n个农田需要灌溉，农田间需要建立水渠连通所有农田，
//农田用1 2 3 编号，1-2的水渠费用为w1，求最小费用

#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
    // 重载小于号，用于按费用从小到大排序
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

int parent_node[1005];//并查集数组
int rank_size[1005];//树的大小（节点数，也可以用树高）

void init(int n) {//初始化树大小
    for (int i = 0; i <= n; i++) {
        parent_node[i] = i;
        rank_size[i] = 1; // 初始大小为 1
    }
}

int find(int x){//查找函数，带路径压缩
    if(parent_node[x]==x)   return x;
    return parent_node[x]=find(parent_node[x]);
}

bool unite(int x, int y) {
    int rootx = find(x);
    int rooty = find(y);

    if (rootx == rooty) return false; // 已经在同一个集合

    // 小并大
    // 如果 rootx 的树比 rooty 小，就交换它们，保证 rootx 永远是大的那棵树的根
    if (rank_size[rootx] < rank_size[rooty]) {
        swap(rootx, rooty);
    }
    
    // 把小的树 (rooty) 的根，指向大的树 (rootx) 的根
    parent_node[rooty] = rootx; 
    
    // 合并后，大树的大小增加
    rank_size[rootx] += rank_size[rooty]; 

    return true;
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.w;

    sort(edges.begin(), edges.end());   // 按权升序

    for (int i = 0; i <= n; i++) {//初始化并查集，让father[i]=[i];
        parent_node[i] = i;
    }
    int total_cost = 0;
    int edges_used = 0;

    for (int i = 0; i < m; i++) {
        if(unite(edges[i].u,edges[i].v)){
            total_cost += edges[i].w;
            edges_used++;

            if(edges_used==n-1) break;
        }
    }
    cout<<total_cost;
    return 0;
}