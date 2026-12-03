// #include<iostream>
// #include<vector>
// #include<string>
// #include<algorithm>
// #include<cmath>
// typedef long long ll;

// using namespace std;

// vector<ll>a;
// vector<vector<ll>>caozuo;
// ll n,m,k;
// vector<vector<ll>>to_k(n,vector<ll>(n,0));

// void tok(ll a,ll i){ 
//         int j=0;
//         while(a){
//             int e=a%k;
//             to_k[i][j]=e;
//             a/=k;j++;
//         }
// }

// vector<int>to_v(n,0);
// void to_v_one(ll v){
//     int j=0;
//     while(v){
//         int e=v%k;
//         to_v[j]=e;
//         v/=k;j++;
//     }
// }

// vector<vector<ll>>v_and_tok(n);
// ll maxlen=0;
// void first(ll l,ll r,ll v){
//     to_v_one(v);
//     for(int i=l;i<=r;i++){
//         maxlen=max(to_v.size(),to_k[i].size());
//         to_v.resize(maxlen);to_k[i].resize(maxlen);
//         for(int j=0;j<maxlen;j++){
//             v_and_tok[i][j]=(to_v[j]+to_k[i][j])%k;
//         }
//         reverse(v_and_tok[i].begin(), v_and_tok[i].end());
//     }
// }

// int main(){
//     cin.tie(nullptr);
//     ios::sync_with_stdio(false);

//     cin>>n>>m>>k;
//     a.resize(n);
//     caozuo.resize(m,vector<ll>(5));
//     for(int i=0;i<n;i++){
//         cin>>a[i];
//         tok(a[i],i);
//     }

//     for(int i=0;i<m;i++){
//         int opreat=0;cin>>opreat;
//         if(opreat==1){
//             caozuo[i][0]=opreat;
//             for(int j=1;j<4;j++){
//                 cin>>caozuo[i][j];
//             }
//         }
//         else{
//             caozuo[i][0]=2;
//             for(int j=1;j<3;j++){
//                 cin>>caozuo[i][j];
//             }            
//         }
//     }
    
//     first(1,3,11);
    
//     for(int i=1;i<=3;i++){
//         for(int j=0;j<maxlen;j++){
//             cout<<v_and_tok[i][j];
//         }cout<<" ";
//     }
// return 0;

// }











#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include<cmath>
typedef long long ll;
using namespace std;

vector<int> tok(ll x, ll k){
    vector<int> res;
    if(x == 0){
        res.push_back(0);
        return res;
    }
    while(x > 0){
        int e = x % k;
        res.push_back(e);
        x /= k;
    }
    return res;
}

ll kto_dec(const vector<int>& bit, ll k){
    ll val = 0;
    ll base = 1;
    for(int d : bit){
        val += 1LL * d * base;
        base *= k;
    }
    return val;
}

ll xor_k(ll a, ll b, ll k){
    ll res = 0;
    ll base = 1;
    while(a > 0 || b > 0){
        int da = a % k; a /= k;
        int db = b % k; b /= k;
        res += 1LL * ((da + db) % k) * base;
        base *= k;
    }
    return res;
}

// 【暴力版本calc_f，对拍专用，不会公式出错！】
ll calc_f_brute(ll x, ll k)
{
    ll res = 0;
    for(ll i = 1; i <= x; i++)
    {
        res = xor_k(res, i, k);
    }
    return res;
}

void op1(int l, int r, ll v, ll k, vector<vector<int>>& to_k){
    auto v_bit = tok(v, k);
    for(int i = l; i <= r; i++){
        auto& num_bit = to_k[i];
        int maxlen = max(num_bit.size(), v_bit.size());
        num_bit.resize(maxlen, 0);
        v_bit.resize(maxlen, 0);
        for(int j = 0; j < maxlen; j++){
            num_bit[j] = (num_bit[j] + v_bit[j]) % k;
        }
    }
}

ll op2(int l, int r, ll k, const vector<vector<int>>& to_k){
    ll res = 0;
    for(int i = l; i <= r; i++){
        ll val = kto_dec(to_k[i], k);
        ll fv = calc_f_brute(val, k);
        res = xor_k(res, fv, k);
    }
    return res;
}

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    ll n,m,k;
    cin>>n>>m>>k;
    vector<ll> a(n);
    vector<vector<int>> to_k(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
        to_k[i] = tok(a[i],k);
    }

    for(int i=0;i<m;i++){
        int op;
        cin>>op;
        if(op == 1){
            int l,r; ll v;
            cin >> l >> r >> v;
            l--; r--;
            op1(l,r,v,k,to_k);
        }else{
            int l,r;
            cin >> l >> r;
            l--; r--;
            ll ans = op2(l,r,k,to_k);
            cout << ans << '\n';
        }
    }
    return 0;
}
