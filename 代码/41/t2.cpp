#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int main(){
    double n,m;
    cin>>n>>m;
    double jia_ans=0;
    vector<vector<double>>num(n,vector<double>(5));
    for(int i=0;i<n;i++){
        for(int j=0;j<4;j++){
            cin>>num[i][j];
        }
        num[i][4]=num[i][3]/num[i][2];
        jia_ans+=num[i][1];
    }

    sort(num.begin(),num.end(),[](const vector<double>&a,const vector<double>&b){
        return a[4]>b[4];
    });

    vector<double>dp(m);
    for(int i=0;i<m;i++){

    }

    double jian_ans=0;
    for(int i=0;i<n;i++){
        if(m >= num[i][2]){
            m -= num[i][2];
            jian_ans += num[i][3];
        }
        else{
            double ratio =m*num[i][4];
            jian_ans+=ratio;
            break;
        }
    }
    printf("%.6lf",jia_ans-jian_ans);
    return 0;
}





// #include <bits/stdc++.h>
// #include <iomanip>
// using namespace std;
// const int M = 1010;
// struct Flex{
//     double rate;
//     double b;
//     int a;
//     bool operator<(const Flex& other)const{
//         return rate > other.rate;
//     }
// };
// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n, m;
//     cin >> n >> m;
//     double sum_time = 0;
//     vector<pair<int,double>> task_fixed;
//     vector<Flex> flex_list;
//     for(int i=1;i<=n;i++){
//         int o, a;
//         double t, b;
//         cin >> o >> t >> a >> b;
//         sum_time += t;
//         if(o == 1){
//             task_fixed.emplace_back(a, b);
//         }else{
//             double r = b / a;
//             flex_list.push_back({r, b, a});
//         }
//     }
//     vector<double> dp(M, -1e18);
//     dp[0] = 0;
//     for(auto &p : task_fixed){
//         int w = p.first;         
//         double v = p.second;
//         for(int j = m; j >= w; j--){
//             dp[j] = max(dp[j], dp[j - w] + v);
//         }
//     }
//     sort(flex_list.begin(), flex_list.end());
//     auto calc_flex = [&](double s)->double{
//         double res = 0;
//         double rest = s;
//         for(auto &f : flex_list){
//             if(rest <= 1e-8) break;
//             double take = min(rest, (double)f.a);
//             res += take * f.rate;
//             rest -= take;
//         }
//         return res;
//     };
//     double best_save = 0;
//     for(int j = 0; j <= m; j++){
//         if(dp[j] < -1e17) continue;
//         double save_fixed = dp[j];
//         double save_flx = calc_flex(m - j);
//         best_save = max(best_save, save_fixed + save_flx);
//     }
//     double ans = sum_time - best_save;
//     cout << std::fixed << std::setprecision(6) << ans << '\n';
//     return 0;
// }
