
#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
using namespace std;

const int MAXN = 1005;
int zone_of_node[MAXN];
int cnt_task[MAXN];
unordered_set<long long> app_on_node[MAXN];
unordered_set<long long> zone_has_app[MAXN];

int n, m;

bool check(int node, long long ai, long long nai, long long pai, long long paai, bool use_anti) {
    if (nai != 0) {
        if (zone_of_node[node] != nai) return false;
    }
    if (pai != 0) {
        int z = zone_of_node[node];
        if (!zone_has_app[z].count(pai)) return false;
    }
    if (use_anti && paai != 0) {
        if (app_on_node[node].count(paai)) return false;
    }
    return true;
}

vector<int> get_candidate(long long ai, long long nai, long long pai, long long paai, bool use_anti) {
    vector<int> res;
    for (int i = 1; i <= n; i++) {
        if (check(i, ai, nai, pai, paai, use_anti)) {
            res.push_back(i);
        }
    }
    return res;
}

bool cmp(int a, int b) {
    if (cnt_task[a] != cnt_task[b]) {
        return cnt_task[a] < cnt_task[b];
    }
    return a < b;
}

int allocate(long long ai, long long nai, long long pai, long long paai, long long paari) {
    vector<int> cand = get_candidate(ai, nai, pai, paai, true);
    if (cand.empty()) {
        if (paai != 0 && paari == 0) {
            cand = get_candidate(ai, nai, pai, paai, false);
        }
    }
    if (cand.empty()) return 0;
    sort(cand.begin(), cand.end(), cmp);
    int sel = cand[0];
    cnt_task[sel]++;
    app_on_node[sel].insert(ai); 
    zone_has_app[zone_of_node[sel]].insert(ai);
    return sel;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> zone_of_node[i];
    }
    int g;
    cin >> g;
    while (g--) {
        int fi;
        long long ai, nai, pai, paai, paari;
        cin >> fi >> ai >> nai >> pai >> paai >> paari;
        vector<int> ans;
        for (int k = 0; k < fi; k++) {
            int res = allocate(ai, nai, pai, paai, paari);
            ans.push_back(res);
        }
        for (int i = 0; i < ans.size(); i++) {
            if (i > 0) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}

