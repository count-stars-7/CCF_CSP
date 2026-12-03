// #include<iostream>
// #include<vector>
// #include<algorithm>
// using namespace std;
// typedef long long ll;
// int main(){
//     int n;ll x;
//     cin>>n>>x;
//     vector<ll> a(n);
//     ll ans=1e18;
//     for(int i=0;i<n;i++) cin>>a[i];
//     for(int mask=1;mask<(1<<n);mask++){
//         ll s=0;
//         for(int i=0;i<n;i++){
//             if(mask&(1<<i)) s+=a[i];
//         }
//         if(s>=x) ans=min(ans,s);
//     }
//     cout<<ans;
//     return 0;
// }



#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;

vector<ll> getsub(vector<ll> v){
    vector<ll> s;
    int sz=v.size();
    for(int mask=0;mask<(1<<sz);mask++){
        ll sum=0;
        for(int i=0;i<sz;i++){
            if(mask&(1<<i)) sum+=v[i];
        }
        s.push_back(sum);
    }
    return s;
}

int main(){
    int n;ll x;
    cin>>n>>x;
    vector<ll> a(n);
    for(int i=0;i<n;i++) cin>>a[i];
    int mid=n/2;
    auto L=getsub(vector<ll>(a.begin(),a.begin()+mid));
    auto R=getsub(vector<ll>(a.begin()+mid,a.end()));
    sort(R.begin(),R.end());
    ll ans=1e18;
    for(auto sl:L){
        ll need=x-sl;
        auto it=lower_bound(R.begin(),R.end(),need);
        if(it!=R.end()) ans=min(ans,sl+*it);
    }
    cout<<ans;
    return 0;
}
