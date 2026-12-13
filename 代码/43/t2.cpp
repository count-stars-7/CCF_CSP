// #include<iostream>
// #include<vector>
// #include<algorithm>
// #include<map>
// #include<cmath>

// using namespace std;

// int main(){
//     cin.tie(nullptr);
// 	ios::sync_with_stdio(false);
//     int n, m;
//     double q;
//     cin >> n >> m >> q;
//     vector<int> mu(n);
//     vector<double> sigma(n);
//     for (int i = 0; i < n; ++i) cin >> mu[i];
//     for (int i = 0; i < n; ++i) cin >> sigma[i];

//     double Wmax = (1.0 * m / q) * (1.0 * m / q);
//     map<double, int> dp;
//     dp[0.0] = 0;

//     for(int i=0;i<n;i++){
//         double w=sigma[i]*sigma[i];
//         int v=mu[i];
//         for(auto &p:dp){
//             double ns=w+p.first;
//             if(ns<=Wmax){
//                 if (dp.find(ns) == dp.end() || p.second + v > dp[ns]) {
//                     dp[ns] = p.second + v;
//                 }
//             }
//         }
//     }
//     int ans = 0;
//     for (auto &p : dp) {
//         ans = max(ans, p.second);
//     }
//     cout << ans << endl;
//     return 0;
// }












#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    double q;
    cin >> n >> m >> q;
    vector<int> mu(n);
    vector<double> sigma(n);
    for (int i = 0; i < n; ++i) cin >> mu[i];
    for (int i = 0; i < n; ++i) cin >> sigma[i];

    double Wmax = (1.0 * m / q) * (1.0 * m / q);
    int cap = (int)floor(Wmax * 100.0 + 1e-8);//floor向下取整，+ 1e-8抵消浮点误差
    vector<int> dp(cap + 1, 0);

    for (int i = 0; i < n; ++i) {
        int w = (int)round(sigma[i] * sigma[i] * 100.0);
        int v = mu[i];
        for (int j = cap; j >= w; --j) {
            dp[j] = max(dp[j], dp[j - w] + v);
        }
    }
    cout << dp[cap];
    return 0;
}
