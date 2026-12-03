// // #include<iostream>
// // #include<vector>
// // using namespace std;

// // vector<pair<int,int>>a;

// // int main(){
// //     cin.tie(nullptr);
// //     ios::sync_with_stdio(false);
// //     int n;cin>>n;
// //     a.resize(n+1,{0,0});
// //     for(int i=0;i<=n;i++){
// //         cin>>a[i].first;//消耗
// //     }
// //     for(int i=1;i<=n;i++){
// //         cin>>a[i].second;
// //     }

// //     for(int k=1;k<=n;k++){
// //         int chushi=0;
// //         while(1){
// //             int now=chushi;
// //             bool ok=true;
// //             for(int i=0;i<=n;i++){
// //                 int add=a[i].second;
// //                 if(i==k)    add=0;
// //                 now=now+add-a[i].first;
// //                 if(now<0){
// //                     chushi+=-now;
// //                     ok=false;
// //                     break;
// //                 }          
// //             }
// //             if(ok)  break;
// //         }
// //         cout<<chushi<<" ";
// //     }
// //     return 0;
// // }


#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
vector<pair<int,int>>a;
int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n;cin>>n;
    a.resize(n+1,{0,0});
    for(int i=0;i<=n;i++){
        cin>>a[i].first;//消耗 c
    }
    for(int i=1;i<=n;i++){
        cin>>a[i].second;//补给 g
    }
    for(int k=1;k<=n;k++){
        long long now = 0;
        long long minv = 0;
        for(int i=0;i<=n;i++){
            int add = a[i].second;
            if(i == k) add = 0;
            now += add - a[i].first;
            minv = min(minv, now);
        }
        long long res = max(-minv, 0LL);
        cout << res << " ";
    }
    return 0;
}








#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
vector<pair<int,int>>a;
int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n;cin>>n;
    a.resize(n+1,{0,0});
    for(int i=0;i<=n;i++){
        cin>>a[i].first;//消耗
    }
    for(int i=1;i<=n;i++){
        cin>>a[i].second;//补给
    }
    vector<long long>val(n+1,0);
    vector<long long>low(n+1,0);
    
    long long now = 0;
    for(int k=0;k<=n;k++){
        int g = a[k].second;
        int c = a[k].first;
        now += g - c;
        val[k] = now;
        if(k == 0) low[k] = val[k];
        else low[k] = min(low[k-1], val[k]);
    }

    vector<long long>rlow(n+2, 1e18);
    for(int i=n;i>=0;i--){
        rlow[i]=min(val[i], rlow[i+1]);
    }

    for(int i=1;i<=n;i++){
        long long L = low[i-1];
        long long R = rlow[i] - a[i].second;
        long long all_min = min(L, R);
        long long ans = max(-all_min, 0LL);
        cout << ans << " ";
    }
    return 0;
}

