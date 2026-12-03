// #include<iostream>
// #include<unordered_map>
// #include<vector>

// using namespace std;

// unordered_map<long long,vector<pair<long long,long long>>>rlist_ofday;//每个地区在哪个日期区间处于风险

// unordered_map<long long,vector<pair<long long,long long>>>ulist;//每个用户，在那一天去了哪里

// bool check(long long day,long long ri,long long now_day){
//     auto &rlist_day=rlist_ofday[ri];
//     for(auto &vec_pir:rlist_day){
//         if(vec_pir.first<=day){
//             if(day>=vec_pir.first&&now_day<=vec_pir.second){
//                 return true;
//             }
//             else    break;
//         }
//     }
//     return false;
// }


// int main(){
//     ios::sync_with_stdio(false); cin.tie(0);
//     long long n;cin>>n;
//     long long now_da=0;
//     while(now_da<n){
//         long long ri,mi;long long pij;
//         cin>>ri>>mi;
//         for(long long j=0;j<ri;j++){
//             cin>>pij;
//             vector<pair<long long,long long>>temp=rlist_ofday[pij];
//             temp.push_back({now_da,now_da+7-1});
//             rlist_ofday[pij].emplace_back(now_da, now_da+6);
//         }
//         for(long long i=0;i<mi;i++){
//             long long u_day;long long ui,u_ri;
//             cin>>u_day>>ui>>u_ri;
//             vector<pair<long long,long long>>temp=ulist[ui];
//             temp.push_back({u_day,u_ri});
//             ulist[ui].emplace_back(u_day, u_ri);
//         }
//         now_da++;
//     }

//     long long da=0;
//     while(da<n){
//         long long u_name;
//         cout<<da;
//         for(auto &u_info:ulist){//每天检查所有用户
//             bool flag=false;
//             u_name=u_info.first;
//             auto day_ri=u_info.second;
//             for(auto &p:day_ri){//该用户的所有记录
//                 long long in_day=p.first;
//                 long long to_ri=p.second;
//                 if(in_day<=da){
//                     flag=check(in_day,to_ri,da);
//                     break;
//                 }  
                
//             }
//             if(flag){
//                 cout<<" "<<u_name;
//             }
//         }
//         cout<<"\n";
//         da++;
//     }

//     return 0;

// }








#include<iostream>
#include<unordered_map>
#include<vector>
#include<algorithm>

using namespace std;
typedef long long ll;

unordered_map<ll,vector<pair<ll,ll>>> rlist_ofday;

struct Record{
    ll rec_day;
    ll visit_day;
    ll rid;
};
unordered_map<ll,vector<Record>> ulist;

bool check(ll day, ll ri, ll now_day){
    auto it = rlist_ofday.find(ri);
    if(it == rlist_ofday.end()) return false;
    auto &rlist_day = it->second;
    for(auto &vec_pir : rlist_day){
        ll L = vec_pir.first;
        ll R = vec_pir.second;
        if(L <= day && now_day <= R){
            return true;
        }
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false); cin.tie(0);
    ll n;
    cin >> n;
    ll now_da = 0;
    while(now_da < n){
        ll ri, mi;
        cin >> ri >> mi;
        for(ll j = 0; j < ri; j++){
            ll pij;
            cin >> pij;
            rlist_ofday[pij].emplace_back(now_da, now_da + 6);
        }
        for(ll i = 0; i < mi; i++){
            ll u_day, ui, u_ri;
            cin >> u_day >> ui >> u_ri;
            ulist[ui].push_back({now_da, u_day, u_ri});
        }
        now_da++;
    }

    ll da = 0;
    while(da < n){
        vector<ll> ans;
        for(auto &u_info : ulist){
            ll u_name = u_info.first;
            auto &recs = u_info.second;
            bool ok = false;
            for(auto &rec : recs){
                ll d0 = rec.rec_day;
                ll d1 = rec.visit_day;
                ll rid = rec.rid;
                if(d0 <= da -7 || d0 > da) continue;
                if(d1 <= da -7 || d1 > da) continue;
                if(check(d1, rid, da)){
                    ok = true;
                    break;
                }
            }
            if(ok){
                ans.push_back(u_name);
            }
        }
        sort(ans.begin(), ans.end());
        cout << da;
        for(auto x : ans){
            cout << " " << x;
        }
        cout << "\n";
        da++;
    }
    return 0;
}














#include<iostream>
#include<unordered_map>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;

const ll OFFSET = 1000;
unordered_map<ll, vector<bool>> risk;

struct Record {
    ll rec_day;
    ll visit_day;
    ll rid;
};
unordered_map<ll, vector<Record>> user_rec;

bool is_risk(ll rid, ll D) {
    auto it = risk.find(rid);
    if (it == risk.end()) return false;
    ll pos = D + OFFSET;
    if (pos >= it->second.size()) return false;
    return it->second[pos];
}

bool check(ll d1, ll rid, ll da) {
    for (ll D = d1; D <= da; D++) {
        if (!is_risk(rid, D)) {
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    ll now_da = 0;
    while (now_da < n) {
        ll rc, mc;
        cin >> rc >> mc;
        for (ll j = 0; j < rc; j++) {
            ll rid;
            cin >> rid;
            auto &tab = risk[rid];
            for (ll t = 0; t <= 6; t++) {
                ll D = now_da + t;
                ll pos = D + OFFSET;
                if (pos >= tab.size()) {
                    tab.resize(pos + 1, false);
                }
                tab[pos] = true;
            }
        }
        for (ll i = 0; i < mc; i++) {
            ll d1, u, r;
            cin >> d1 >> u >> r;
            user_rec[u].push_back({now_da, d1, r});
        }
        now_da++;
    }

    ll da = 0;
    while (da < n) {
        vector<ll> ans;
        for (auto &p : user_rec) {
            ll u = p.first;
            bool ok = false;
            for (auto &rec : p.second) {
                ll d0 = rec.rec_day;
                ll d1 = rec.visit_day;
                ll rid = rec.rid;
                if (d0 <= da - 7 || d0 > da) continue;
                if (d1 <= da - 7 || d1 > da) continue;
                if (check(d1, rid, da)) {
                    ok = true;
                    break;
                }
            }
            if (ok) ans.push_back(u);
        }
        sort(ans.begin(), ans.end());
        cout << da;
        for (ll x : ans) {
            cout << " " << x;
        }
        cout << "\n";
        da++;
    }
    return 0;
}
