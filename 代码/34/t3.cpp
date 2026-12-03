
#include<iostream>
#include<set>
// #include<unordered_set>
#include<map>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

int main(){
    cin.tie(nullptr);ios::sync_with_stdio(false);
    vector<string>token_list;//token词表
    
    int n,m;cin>>n>>m;
    vector<pair<string,int>>ci(n);//输入的单词，频率
    vector<pair<vector<string>,int>>chai_ci(n);//拆分与合并token后的各个词
    set<string>chu_token_list;//初始化时的token表,单字母

    for(int i=0;i<n;i++)    cin>>ci[i].first>>ci[i].second;

    for(int i=0;i<n;i++){//token初始化
        string ci_x=ci[i].first;
        int ci_xlen=ci_x.size();
        chai_ci[i].first.resize(ci_xlen);
        for(int j=0;j<ci_xlen;j++){
            string token=string(1,ci_x[j]);
            chu_token_list.insert(token);//char--->string,长1
            chai_ci[i].first[j]=token;
        }
        chai_ci[i].second=ci[i].second;
    }

    for(auto x:chu_token_list)  token_list.push_back(x);//初始化词表加入全局词表

    while(token_list.size()<m){
        map<string,int>temp_token;//待比较的token表
        // map<pair<string,string>, long long> cnt;
        for(int i=0;i<n;i++){                   //遍历chai_ci表的第i个（对应第i个string）
            int ci_cnt=chai_ci[i].second;
            vector<string>chai_ci_x=chai_ci[i].first;
            int chaici_len=chai_ci_x.size();
            
            for(int j=0;j+1<chaici_len;j++){             //这个词的第j个拆下来的token
                string new_token=chai_ci_x[j]+chai_ci_x[j+1];              
                // temp_token.insert({new_token,0});//将所有合并的token放入temp_token等待比较
                temp_token[new_token] += ci_cnt;//没有这个new_token时自动添加
            }
        }

        vector<pair<string,int>> vec(temp_token.begin(), temp_token.end());
        auto cmp=[](const auto &p1,const auto &p2){
            if(p1.second!=p2.second){
                return p1.second>p2.second;
            }
            else{
                return p1.first<p2.first;
            }
        };
        sort(vec.begin(),vec.end(),cmp);//把temp_token排序，第一个就是频率最高字典序最小的新token
        string new_token=vec[0].first;
        token_list.push_back(new_token);//加入全局token表的新token

        //更新旧的每个词的词表，出现了新token的组合就加为一体
        for(int i=0;i<n;i++){           
            int len=chai_ci[i].first.size();
            vector<string>chaici_temp;
            for(int j=0;j<len;){
                // string zuhe=chai_ci[i].first[j]+chai_ci[i].first[j+1];//拼接<1,2>
                if(j+1<len&&chai_ci[i].first[j]+chai_ci[i].first[j+1]==new_token){
                    chai_ci[i].first[j]=new_token;
                    chaici_temp.push_back(new_token);
                    j+=2;
                }
                else{
                    chaici_temp.push_back(chai_ci[i].first[j]);
                    j++;
                }
            }
            chai_ci[i].first = chaici_temp;
        }
    }




//     while(token_list.size()<m){
//     map<pair<string,string>, long long> cnt;
//     for(int i=0;i<n;i++){
//         int ci_cnt = chai_ci[i].second;
//         auto &seq = chai_ci[i].first;
//         int L = seq.size();
//         for(int j=0;j+1<L;j++){
//             pair<string,string> pr = {seq[j], seq[j+1]};
//             cnt[pr] += ci_cnt;
//         }
//     }
//     vector<pair<pair<string,string>,long long>> vec(cnt.begin(), cnt.end());
//     if(vec.empty()) break;
// auto cmp = [](const auto &x, const auto &y) {
//     auto &p1 = x.first;
//     auto &p2 = y.first;
//     long long cnt1 = x.second;
//     long long cnt2 = y.second;
//     string s1 = p1.first + p1.second;
//     string s2 = p2.first + p2.second;
//     if(cnt1 != cnt2) return cnt1 > cnt2;
//     if(s1.size() != s2.size()) return s1.size() < s2.size();
//     if(p1.first.size() != p2.first.size()) return p1.first.size() < p2.first.size();
//     return s1 < s2;
// };

//     sort(vec.begin(), vec.end(), cmp);
//     auto best_pair = vec[0].first;
//     string new_token = best_pair.first + best_pair.second;
//     token_list.push_back(new_token);

//     // 合并更新序列
//     for(int i=0;i<n;i++){
//         int len=chai_ci[i].first.size();
//         vector<string>chaici_temp;
//         for(int j=0;j<len;){
//             if(j+1<len && chai_ci[i].first[j]+chai_ci[i].first[j+1]==new_token){
//                 chaici_temp.push_back(new_token);
//                 j+=2;
//             }else{
//                 chaici_temp.push_back(chai_ci[i].first[j]);
//                 j++;
//             }
//         }
//         chai_ci[i].first = chaici_temp;
//         }
//     }


    for(auto x:token_list){
        cout<<x<<"\n";
    }
    return 0;
}


// #include <iostream>
// #include <vector>
// #include <string>
// #include <map>
// #include <algorithm>
// #include <set>
// using namespace std;
// using ll = long long;

// using P = pair<string, string>;

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n, m;
//     cin >> n >> m;
//     vector<pair<string, ll>> raw(n);
//     set<char> chs;
//     for (int i = 0; i < n; i++) {
//         cin >> raw[i].first >> raw[i].second;
//         for (char c : raw[i].first) chs.insert(c);
//     }
//     vector<string> vocab;
//     for (char c : chs) vocab.push_back(string(1, c));
//     vector<vector<string>> seqs(n);
//     vector<ll> fs(n);
//     for (int i = 0; i < n; i++) {
//         string s = raw[i].first;
//         fs[i] = raw[i].second;
//         for (char c : s) seqs[i].push_back(string(1, c));
//     }
//     while (vocab.size() < m) {
//         map<P, ll> cnt;
//         for (int i = 0; i < n; i++) {
//             auto &v = seqs[i];
//             ll f = fs[i];
//             for (int j = 0; j + 1 < v.size(); j++) {
//                 cnt[{v[j], v[j+1]}] += f;
//             }
//         }
//         P best;
//         ll bestfreq = -1;
//         for (auto &pr : cnt) {
//             P p = pr.first;
//             ll f = pr.second;
//             string cat = p.first + p.second;
//             string bcat = best.first + best.second;
//             bool ok = false;
//             if (f > bestfreq) ok = true;
//             else if (f == bestfreq) {
//                 if (cat.size() < bcat.size()) ok = true;
//                 else if (cat.size() == bcat.size()) {
//                     if (p.first.size() < best.first.size()) ok = true;
//                     else if (p.first.size() == best.first.size()) {
//                         if (cat < bcat) ok = true;
//                     }
//                 }
//             }
//             if (ok) {
//                 best = p;
//                 bestfreq = f;
//             }
//         }
//         string newtok = best.first + best.second;
//         vocab.push_back(newtok);
//         for (int i = 0; i < n; i++) {
//             auto &v = seqs[i];
//             vector<string> nw;
//             for (int j = 0; j < v.size(); ) {
//                 if (j + 1 < v.size() && v[j] == best.first && v[j+1] == best.second) {
//                     nw.push_back(newtok);
//                     j += 2;
//                 } else {
//                     nw.push_back(v[j]);
//                     j += 1;
//                 }
//             }
//             v.swap(nw);
//         }
//     }
//     for (auto &s : vocab) cout << s << '\n';
//     return 0;
// }
