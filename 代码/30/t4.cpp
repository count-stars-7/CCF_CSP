// #include <bits/stdc++.h>
// using namespace std;
// using LL = long long;
// const LL INF = 1e18;

// int n, m, k;
// vector<vector<int>> pcost;       // pcost[u][i]：城镇u选i号地址，变电站造价
// vector<vector<array<int,2>>> adj;// adj[u]：邻接表，存 {v, edge_id}
// vector<array<int,2>> edges;      // edges[eid]：这条边两端 u,v
// vector<vector<int>> t;           // t[eid][idx]：边eid的T矩阵，行主序

// vector<vector<LL>> dp;

// // dfs：u当前节点，fa父节点（防止回头）
// void dfs(int u, int fa) {
//     for(auto &p : adj[u]) {
//         int v = p[0];
//         int eid = p[1];
//         if(v == fa) continue;
//         dfs(v, u); // 先递归算儿子v的dp

//         // u选i，遍历所有i
//         for(int i = 0; i < k; i++) {
//             LL min_val = INF;
//             // v选j，遍历所有j，找最优搭配
//             for(int j = 0; j < k; j++) {
//                 int a = i, b = j;
//                 // 注意：输入T矩阵是【第一个端点是edges[eid][0]，第二个是edges[eid][1]】
//                 // 如果u不是这条边的第一个端点，要交换a,b
//                 if(u != edges[eid][0]) swap(a, b);
//                 int pos = a * k + b;
//                 LL cost = dp[v][j] + pcost[v][j] + t[eid][pos];
//                 min_val = min(min_val, cost);
//             }
//             dp[u][i] += min_val;
//         }
//     }
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     cin >> n >> m >> k;
//     pcost.assign(n, vector<int>(k));
//     for(int i = 0; i < n; i++) {
//         for(int j = 0; j < k; j++) {
//             cin >> pcost[i][j];
//         }
//     }
//     adj.resize(n);
//     edges.resize(m);
//     t.assign(m, vector<int>(k*k));
//     for(int eid = 0; eid < m; eid++) {
//         int u, v;
//         cin >> u >> v;
//         edges[eid] = {u, v};
//         adj[u].push_back({v, eid});
//         adj[v].push_back({u, eid});
//         for(int i = 0; i < k*k; i++) {
//             cin >> t[eid][i];
//         }
//     }
//     dp.assign(n, vector<LL>(k, 0));
//     dfs(0, -1); // 根选0号点，父节点-1
//     LL ans = INF;
//     for(int i = 0; i < k; i++) {
//         ans = min(ans, dp[0][i] + pcost[0][i]);
//     }
//     cout << ans << endl;
//     return 0;
// }






#include <bits/stdc++.h>
using namespace std;
using LL = long long;
const LL INF = 1e18;

int n, m, k;
vector<vector<int>> pcost;
vector<vector<array<int, 2>>> adj;
vector<array<int, 2>> edges;
vector<vector<int>> t;
vector<vector<LL>> dp;

void merge(int u, int v, int eid) {
    vector<LL> best(k, INF);
    for (int a = 0; a < k; a++) {
        for (int b = 0; b < k; b++) {
            int ta = a, tb = b;
            if (u != edges[eid][0]) swap(ta, tb);
            int pos = ta * k + tb;
            best[a] = min(best[a], dp[v][b] + t[eid][pos]);
        }
    }
    for (int a = 0; a < k; a++) {
        dp[u][a] += best[a];
    }
}

void dfs(int u, int fa) {
    for (auto &p : adj[u]) {
        int v = p[0];
        int eid = p[1];
        if (v == fa) continue;
        dfs(v, u);
        merge(u, v, eid);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    pcost.assign(n, vector<int>(k));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            cin >> pcost[i][j];//每个村变电站选址的代价
        }
    }
    adj.resize(n);
    edges.resize(m);
    t.assign(m, vector<int>(k * k));
    for (int eid = 0; eid < m; eid++) {
        int u, v;//线路两端的村庄编号
        cin >> u >> v;
        edges[eid] = {u, v};
        adj[u].push_back({v, eid});
        adj[v].push_back({u, eid});
        for (int i = 0; i < k * k; i++) {
            cin >> t[eid][i];
        }
    }
    dp.assign(n, vector<LL>(k));
    for (int u = 0; u < n; u++) {
        for (int a = 0; a < k; a++) {
            dp[u][a] = pcost[u][a];
        }
    }
    dfs(0, -1);
    LL ans = INF;
    for (int a = 0; a < k; a++) {
        ans = min(ans, dp[0][a]);
    }
    cout << ans << endl;
    return 0;
}
