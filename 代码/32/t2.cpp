// #include<vector>
// #include<iostream>
// #include<cmath>
// #include<unordered_map>
// #include<algorithm>
// using namespace std;

// long long n;int k;

// bool isprime(long long x){
//     if(x==1)    return false;
//     if(x==2)    return true;
//     for(long long i=2;i<=sqrt(x);i++){
//         if(x%i==0){
//             return false;
//         }
//     }
//     return true;
// }


// long long chuli(){
//     vector<long long>yinzi;
//     unordered_map<long long,int>su_yin(0,0);
//     for(long long i=1;i<sqrt(n);i++){
//         if(n%i==0){
//             yinzi.push_back(i);
//             if(isprime(i))  su_yin[i]++;
//             yinzi.push_back(n/i);
//             if(isprime(n/i))  su_yin[n/i]++;
//         }
//     }
//     vector<pair<long long, int>>su_yin_vc(su_yin.begin(),su_yin.end());
//     sort(su_yin.begin(),su_yin.end(),[](const pair<long long,int>&a,const pair<long long,int>&b){
//         return a.second<b.second;
//     });
//     long long res=1;
//     for(int i=0;i<su_yin_vc.size();i++){
//         if(su_yin_vc[i].second>=k)  res*=pow(su_yin_vc[i].first,su_yin_vc[i].second);
//     }
//     return res;
// }

// int main(){
//     int q;cin>>q;
//     while(q--){
//         cin>>n>>k;
//         cout<<chuli()<<"\n";
//     }
//     return 0;
// }








#include<vector>
#include<iostream>
#include<cmath>
#include<unordered_map>
#include<algorithm>
using namespace std;
typedef long long ll;

ll solve(ll n, int k){
    ll ans = 1;
    for(ll i=2;i*i<=n;i++){
        if(n%i==0){
            int cnt=0;
            while(n%i==0){
                cnt++;
                n /= i;
            }
            if(cnt >= k){
                ll tmp = 1;
                for(int j=0;j<cnt;j++) tmp *= i;
                ans *= tmp;
            }
        }
    }
    if(n>1){
        if(1 >= k){
            ans *= n;
        }
    }
    return ans;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin>>q;
    while(q--){
        ll n; int k;
        cin>>n>>k;
        cout<<solve(n,k)<<"\n";
    }
    return 0;
}
