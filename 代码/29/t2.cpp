// // #include<iostream>
// // #include<vector>
// // #include<algorithm>

// // using namespace std;

// // int main(){
// //     long long n,m,k;
// //     cin>>n>>m>>k;
// //     vector<vector<long long>>g(n,vector<long long>(2));
// //     for(long long i=0;i<n;i++){
// //         cin>>g[i][0]>>g[i][1];
// //     }
// //     sort(g.begin(),g.end(),[](const vector<long long>& a,const vector<long long>& b){
// //         return a[0]>b[0];
// //     });
// //     long long ans=g[0][0];
// //     while(1){
// //         vector<long long> max_g=g[0];
// //         if(m<max_g[1])    break;
// //         else{
// //             g[0][0]--;m-=max_g[1];
// //         }
// //         if(ans<=k)  break;  
// //         else{
// //             ans=max(g[0][0],k);
// //         sort(g.begin(),g.end(),[](const vector<long long>& a,const vector<long long>& b){
// //             return a[0]>b[0];
// //         });            
// //         }

// //     }
// //     cout<<ans;
// //     return 0;
// // }








// #include<iostream>
// #include<vector>
// #include<algorithm>
// using namespace std;
// typedef long long ll;

// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n, k;
//     ll m;
//     cin >> n >> m >> k;
//     vector<pair<int,int>> a(n);
//     int r = 0;
//     for(int i=0;i<n;i++)
//     {
//         cin >> a[i].first >> a[i].second;
//         r = max(r, a[i].first);
//     }
//     int l = k;
//     int ans = r;
//     while(l <= r)
//     {
//         int mid = l + (r - l)/2; // 防溢出写法，代替 (l+r)/2
//         ll cost = 0;
//         bool ok = true;
//         for(auto &p : a)
//         {
//             int t = p.first, c = p.second;
//             if(t > mid)
//             {
//                 cost += 1LL * (t - mid) * c;
//                 if(cost > m) // 一旦超了直接标记退出，不要继续加
//                 {
//                     ok = false;
//                     break;
//                 }
//             }
//         }
//         if(ok)
//         {
//             ans = mid;
//             r = mid - 1;
//         }
//         else
//         {
//             l = mid + 1;
//         }
//     }
//     cout << ans << endl;
//     return 0;
// }









#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// pair: (-t, c) ，C++默认优先队列是小根堆，存负数实现大根堆
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long m, k;
    cin >> n >> m >> k;
    priority_queue<pair<long long, long long>> q;
    for(int i = 0; i < n; ++i)
    {
        long long t, c;
        cin >> t >> c;
        q.emplace(t, c);
    }
    long long ans = 0;
    while(true)
    {
        auto [t, c] = q.top();
        q.pop();
        ans = t;
        if(t <= k)
        {
            q.emplace(t, c);
            break;
        }
        if(m < c)
        {
            q.emplace(t, c);
            break;
        }
        // 降1天
        t--;
        m -= c;
        q.emplace(t, c);
    }
    cout << max(ans, k) << endl;
    return 0;
}
