#include<iostream>
#include<vector>
typedef long long ll;
using namespace std;

vector<ll>num;

bool to_hex(ll temp){
    ll cnt0=0,cnt1=0;
    while(temp){
        if(temp%2==1)   cnt1++;
        else    cnt0++;
        temp/=2;
    }
    return cnt1==cnt0;
}

int main(){
    ll n;cin>>n;
    num.resize(n);
    ll ans=0;
    for(ll j=0;j<n;j++){
        cin>>num[j];
        if(to_hex(num[j]))  ans++;
    }
    cout<<ans;
    return 0;
}