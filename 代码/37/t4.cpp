

// // // #include<bits/stdc++.h>

// // // using namespace std;

// // // const long long MOD=998244353;
// // // long long  n;

// // // long long gcd(long long x,long long y){
// // //     while(y!=0){
// // //         long long temp=x%y;
// // //         x=y;
// // //         y=temp;
// // //     }
// // //     return x%MOD;
// // // }

// // // long long gcd_fun(long long i,long long j,vector<long long>&num){
// // //     long long pre=num[i];
// // //     for(int k=i;k<=j;k++){
// // //         pre=gcd(num[k],pre);
// // //     }
// // //     return pre%MOD;
// // // }

// // // int main(){
// // //     cin>>n;
// // //     vector<long long>num(n+1);
// // //     for(long long i=1;i<=n;i++){
// // //         cin>>num[i];
// // //     }

// // //     long long ans=0;
// // //     for(int i=1;i<=n;i++){
// // //         for(int j=i;j<=n;j++){
// // //             ans+=i*j*gcd_fun(i,j,num)%MOD;
// // //         }
// // //     }
// // //     cout<<ans;
// // //     return 0;
// // // }









// // #include<vector>
// // #include<iostream>
// // #include<algorithm>

// // using namespace std;

// // const long long MOD=998244353;
// // long long  n;

// // long long gcd(long long x,long long y){
// //     while(y!=0){
// //         long long temp=x%y;
// //         x=y;
// //         y=temp;
// //     }
// //     return x%MOD;
// // }

// // long long gcd_fun(long long i,long long j,vector<long long>&num){
// //     long long pre=num[i];
// //     for(int k=i;k<=j;k++){
// //         pre=gcd(num[k],pre);
// //     }
// //     return pre%MOD;
// // }

// // int main(){
// //     cin>>n;
// //     vector<long long>num(n+1);
// //     for(long long i=1;i<=n;i++){
// //         cin>>num[i];
// //     }

// //     long long ans=0;
// //     for(int i=1;i<=n;i++){
// //         for(int j=i;j<=n;j++){
// //             ans+=i*j*gcd(num[0],num[1])%MOD;
// //         }
// //     }
// //     cout<<ans;
// //     return 0;
// // }









// // #include<bits/stdc++.h>

// // using namespace std;

// // const long long MOD=998244353;
// // long long  n;

// // long long gcd(long long x,long long y){
// //     while(y!=0){
// //         long long temp=x%y;
// //         x=y;
// //         y=temp;
// //     }
// //     return x%MOD;
// // }

// // long long gcd_fun(long long i,long long j,vector<long long>&num){
// //     long long pre=num[i];
// //     for(int k=i;k<=j;k++){
// //         pre=gcd(num[k],pre);
// //     }
// //     return pre%MOD;
// // }

// // int main(){
// //     cin>>n;
// //     vector<long long>num(n+1);
// //     for(long long i=1;i<=n;i++){
// //         cin>>num[i];
// //     }

// //     long long ans=0;
// //     for(int i=1;i<=n;i++){
// //         for(int j=i;j<=n;j++){
// //             ans+=i*j*gcd_fun(i,j,num)%MOD;
// //         }
// //     }
// //     cout<<ans;
// //     return 0;
// // }









// #include<vector>
// #include<iostream>
// #include<algorithm>

// using namespace std;

// const long long MOD=998244353;
// long long  n;

// long long gcd(long long x,long long y){
//     while(y!=0){
//         long long temp=x%y;
//         x=y;
//         y=temp;
//     }
//     return x%MOD;
// }


// int main(){
//     cin>>n;
//     vector<long long>num(n+1);

//     struct tree{
//         long long rank=-1;
//         long long x;
//         tree*lchild=nullptr;
//         tree*rchild=nullptr;
//     };

//     for(long long i=1;i<=n;i++){
//         cin>>num[i];
        
//     }

//     long long ans=0;
//     for(int i=1;i<=n;i++){
//         for(int j=i;j<=n;j++){
//             ans+=i*j*gcd(num[0],num[1])%MOD;
//         }
//     }
//     cout<<ans;

//     return 0;
// }






#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD = 998244353;
const int MAXN = 1000005;
const ll inv2 = 499122177;
int n;
int a[MAXN];

inline int read() {
    int x = 0;
    char ch = getchar();
    while (ch < '0' || ch > '9') ch = getchar();
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch - 48);
        ch = getchar();
    }
    return x;
}

ll gcd(ll x, ll y) {
    while(y) {
        ll t = x % y;
        x = y;
        y = t;
    }
    return x;
}

inline ll sum1(ll x) {
    return x * (x + 1) % MOD * inv2 % MOD;
}

int main() {
    n = read();
    for (int i = 1; i <= n; ++i) a[i] = read();
    ll ans = 0;
    vector<pair<int, int>> segments;
    for (int r = 1; r <= n; ++r) {
        vector<pair<int, int>> new_segments;
        new_segments.emplace_back(a[r], r);
        for (auto &pr : segments) {
            int g = pr.first;
            int l = pr.second;
            int ng = gcd(g, a[r]);
            if (!new_segments.empty() && new_segments.back().first == ng) {
                new_segments.back().second = l;
            } else {
                new_segments.emplace_back(ng, l);
            }
        }
        segments.swap(new_segments);
        int last_l = r + 1;
        for (auto &pr : segments) {
            int g = pr.first;
            int l = pr.second;
            int Lmin = l;
            int Lmax = last_l - 1;
            ll s = (sum1(Lmax) - sum1(Lmin - 1) + MOD) % MOD;
            ll add = s * r % MOD * g % MOD;
            ans = (ans + add) % MOD;
            last_l = l;
        }
    }
    cout << ans << endl;
    return 0;
}

