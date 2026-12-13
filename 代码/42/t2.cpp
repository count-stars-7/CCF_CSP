#include<bits/stdc++.h>

using namespace std;
long long n,k,m;

bool check(long long x,long long  n){
    for(int i=0;i<m;i++){
        n-=(n*k+99)/100;
        if(n<x) return false;//不够
        n-=x;
    }
    return true;
}

int main(){
    cin>>n>>k>>m;
    long long l=1;long long r=1e9;
    while(l<=r){
        long long mid=(l+r)/2;
        if(check(mid,n))    l=mid+1;//足够
        else    r=mid-1;
    }
    cout<<r;
    return 0;
}








// #include<bits/stdc++.h>
// using namespace std;
// typedef long long ll;
// ll n,k,m;

// bool check(ll x){
//     ll cur=n;
//     for(int i=0;i<m;i++){
//         ll bad=(cur*k+99)/100;
//         cur-=bad;
//         if(cur<x) return false;
//         cur-=x;
//     }
//     return true;
// }

// int main(){
//     cin>>n>>k>>m;
//     ll l=1,r=1e9,ans=0;
//     while(l<=r){
//         ll mid=l+(r-l)/2;
//         if(check(mid)){
//             ans=mid;
//             l=mid+1;
//         }else{
//             r=mid-1;
//         }
//     }
//     cout<<ans;
//     return 0;
// }
