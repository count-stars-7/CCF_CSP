// #include<deque>
// #include<iostream>
// #include<vector>
// #include<stack>

// #define MOD 998244353
// using namespace std;
// long long n,m;
// vector<vector<long long>>zhiling;
// deque<vector<long long>>juzhen;
// stack<bool> charu;//头插true
// vector<vector<long long>>shuchu;

// void shijian_one();
// void shijian_two();
// void caozuo_one();
// void caozuo_two();
// void caozuo_three();

// void shijian_one(){
//     long long index;cin>>index;
//     long long y;cin>>y;
//     zhiling[index-1][0]=y;
//     if(y==1){
//         for(int i=0;i<4;i++){
//             long long k;cin>>k;
//             zhiling[index-1][i+1]=k;
//         }
//     }
//     if(y==2){
//         for(int i=0;i<4;i++){
//             long long k;cin>>k;
//             zhiling[index-1][i+1]=k;
//         }
//     }
// }

// void shijian_two(){
//     long long l,r;cin>>l>>r;
//     for(int i=l-1;i<r;i++){
//         if(zhiling[i][0]==1)   caozuo_one();
//         if(zhiling[i][0]==2)   caozuo_two();
//         if(zhiling[i][0]==3)   caozuo_three();
//     }
//     vector<long long>res={1,0,0,1};
//     vector<long long>ans={1,0,0,1};
//     if(!juzhen.empty()){
//         for(long long i=0;i<juzhen.size();i++){
//             vector<long long>temp=juzhen[i];
//             ans[0]=(res[0]*temp[0]%MOD+res[1]*temp[2]%MOD)%MOD;
//             ans[1]=(res[0]*temp[1]%MOD+res[1]*temp[3]%MOD)%MOD;
//             ans[2]=(res[2]*temp[0]%MOD+res[3]*temp[2]%MOD)%MOD;
//             ans[3]=(res[2]*temp[1]%MOD+res[3]*temp[3]%MOD)%MOD;
//             res=ans;
//         }
//     }
//     shuchu.push_back(ans);
// }

// void caozuo_one(){
//     vector<long long>temp;
//     for(long long i=0;i<4;i++){
//         long long k;cin>>k;
//         temp.push_back(k);
//     }
//     juzhen.push_front(temp);
//     charu.push(true);
// }

// void caozuo_two(){
//     vector<long long>temp;
//     for(long long i=0;i<4;i++){
//         long long k;cin>>k;
//         temp.push_back(k);
//     }
//     juzhen.push_back(temp);
//     charu.push(false);
// }

// void caozuo_three(){
//     if(!juzhen.empty()){
//         if(charu.top()) juzhen.pop_front();
//         else    juzhen.pop_back();
//         charu.pop();
//     }
// }

// int main(){
//     cin>>n>>m;
//     zhiling.resize(n,vector<long long>(5));
//     for(long long i=0;i<n;i++){
//         for(long long j=0;j<5;j++){
//             cin>>zhiling[i][j];
//         }
//     }
//     for(long long i=0;i<m;i++){
//         long long x;cin>>x;
//          if(x==1)   shijian_one();
//          if(x==2)   shijian_two();
//     }
//     for(int i=0;i<shuchu.size();i++){
//         for(auto x:shuchu[i]){
//             cout<<x<<" ";
//         }
//         cout<<"\n";
//     }
//     return 0;
// }






#include<deque>
#include<iostream>
#include<vector>
#include<stack>
using namespace std;
#define MOD 998244353
using ll = long long;

vector<vector<ll>> zhiling;

vector<ll> mul(const vector<ll>&A, const vector<ll>&B)
{
    vector<ll> res(4);
    res[0] = (A[0]*B[0] % MOD + A[1]*B[2] % MOD) % MOD;
    res[1] = (A[0]*B[1] % MOD + A[1]*B[3] % MOD) % MOD;
    res[2] = (A[2]*B[0] % MOD + A[3]*B[2] % MOD) % MOD;
    res[3] = (A[2]*B[1] % MOD + A[3]*B[3] % MOD) % MOD;
    return res;
}

void shijian_one(){
    ll index;
    ll y;
    cin >> index >> y;
    index--;
    zhiling[index][0] = y;
    if(y == 1 || y == 2){
        for(int i=0;i<4;i++){
            ll k;cin>>k;
            zhiling[index][i+1] = k;
        }
    }
}

void shijian_two(){
    ll l,r;
    cin >> l >> r;
    l--;
    // 局部容器：这一次查询专属，跑完自动销毁
    deque<vector<ll>> juzhen;
    stack<bool> charu;

    for(int i=l;i<r;i++){
        ll op = zhiling[i][0];
        if(op == 1){
            vector<ll> mat = {zhiling[i][1], zhiling[i][2], zhiling[i][3], zhiling[i][4]};
            juzhen.push_front(mat);
            charu.push(true);
        }else if(op == 2){
            vector<ll> mat = {zhiling[i][1], zhiling[i][2], zhiling[i][3], zhiling[i][4]};
            juzhen.push_back(mat);
            charu.push(false);
        }else if(op == 3){
            if(!juzhen.empty()){
                bool f = charu.top();
                charu.pop();
                if(f) juzhen.pop_front();
                else juzhen.pop_back();
            }
        }
    }
    vector<ll> ans = {1,0,0,1};
    for(auto &mat : juzhen){
        ans = mul(ans, mat);
    }
    // 只有事件2才在这里输出一行
    cout << ans[0] << " " << ans[1] << " " << ans[2] << " " << ans[3] << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n,m;
    cin>>n>>m;
    zhiling.resize(n,vector<ll>(5));
    for(ll i=0;i<n;i++){
        cin>>zhiling[i][0];
        if(zhiling[i][0]==1||zhiling[i][0]==2){
            cin>>zhiling[i][1]>>zhiling[i][2]>>zhiling[i][3]>>zhiling[i][4];
        }
    }
    for(ll i=0;i<m;i++){
        ll x;cin>>x;
        if(x == 1) shijian_one(); // 修改指令，不输出
        if(x == 2) shijian_two(); // 模拟查询，输出一行
    }
    return 0;
}
