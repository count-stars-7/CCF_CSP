// #include<iostream>
// #include<map>
// #include<string>

// using namespace std;
// map<string,string>biao;
// string s;

// void mo_one(){
//     biao[string(1,s[2])]="";//填入名称
//     int l_index=0;int r_index=0;
//     for(int i = 4; i < s.size(); i++){
//         if(s[i] == ' '){
//             if(r_index<=l_index) r_index=i;
//             else  l_index=i;//左闭右开
            
//             if(s[l_index]=='$'){
//                 string temp=s.substr(l_index+1,r_index-l_index-1);
//                 biao[string(1,s[2])]+=biao[temp];
//             }
//             else{
//                 string temp=s.substr(l_index,r_index-l_index);
//                 biao[string(1,s[2])]+=biao[temp];
//             }

//             }
//         }
//         if(s[r_index]=='$'){
//             string temp=s.substr(r_index+1,s.size()-r_index-1);
//             biao[string(1,s[2])]+=biao[temp];
//         }
//         else{
//             string temp=s.substr(r_index,s.size()-l_index);
//             biao[string(1,s[2])]+=biao[temp];
//         }

//     }

// void mo_two(){

// }


// int main(){
//     int n;cin>>n;
//     cin.ignore();
//     while(n--){
//         getline(cin,s);
//         if(s[0]=='1')   mo_one();
//         if(s[0]=='2')   mo_two();
//     }
// }




#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
const int MOD = 1000000007;

map<string, string> direct;
map<string, vector<string>> indirect;

vector<string> split(const string &s)
{
    vector<string> res;
    size_t l = 0, r;
    while ((r = s.find(' ', l)) != string::npos)
    {
        if (r > l)
        {
            res.push_back(s.substr(l, r - l));
        }
        l = r + 1;
    }
    if (l < s.size())
    {
        res.push_back(s.substr(l));
    }
    return res;
}

string eval_expr(const vector<string> &ops);

string get_var(const string &name)
{
    if (indirect.count(name))
    {
        return eval_expr(indirect[name]);
    }
    return direct[name];
}

string eval_expr(const vector<string> &ops)
{
    string ans;
    for (const string &op : ops)
    {
        if (op[0] == '$')
        {
            string varname = op.substr(1);
            ans += get_var(varname);
        }
        else
        {
            ans += op;
        }
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cin.ignore();
    while (n--)
    {
        string line;
        getline(cin, line);
        vector<string> parts = split(line);
        int type = stoi(parts[0]);
        if (type == 1 || type == 2)
        {
            string var = parts[1];
            vector<string> expr_ops;
            for (int i = 2; i < parts.size(); i++)
            {
                expr_ops.push_back(parts[i]);
            }
            if (type == 1)
            {
                // 直接赋值：算出表达式，存入direct，清除间接标记
                string val = eval_expr(expr_ops);
                direct[var] = val;
                indirect.erase(var);
            }
            else
            {
                // 间接赋值：保存操作数列表
                indirect[var] = expr_ops;
            }
        }
        else if (type == 3)
        {
            string var = parts[1];
            string res = get_var(var);
            cout << res.size() % MOD << '\n';
        }
    }
    return 0;
}









// #include<bits/stdc++.h>
// using namespace std;
// typedef long long ll; 
// const ll mod = 1000000007LL;

// struct Node{
//     ll len = 0;
//     vector<string> ne;
//     bool flag = false;
// };
// int n, op;
// unordered_map<string, Node> mp;
// unordered_map<string, ll> vis;

// ll dfs(string s){
//     // 变量从未定义，初始空串，长度0
//     if(!mp.count(s)){
//         return 0;
//     }
//     Node &u = mp[s];
//     if(u.flag == true){
//         return u.len;
//     }
//     // 记忆化：已经在本次查询算过
//     if(vis.count(s)){
//         return vis[s];
//     }
//     ll res = u.len % mod;
//     for(auto v : u.ne){
//         res = (res + dfs(v)) % mod;
//     }
//     vis[s] = res;
//     return res;
// }

// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(0);
//     cin >> n;
//     cin.ignore();
//     for(int i = 1; i <= n; i++){
//         vis.clear();
//         string s, key, value;
//         getline(cin, s);
//         Node temp;
//         stringstream ss(s);
//         ss >> op;
//         if(op == 1){
//             ss >> key;
//             temp.flag = true;
//             while(ss >> value){
//                 if(value[0] == '$'){
//                     temp.len = (temp.len + dfs(value.substr(1))) % mod;
//                 }else{
//                     temp.len = (temp.len + (ll)value.size()) % mod;
//                 }
//             }
//             mp[key] = temp;
//         }else if(op == 2){
//             ss >> key;
//             while(ss >> value){
//                 if(value[0] == '$'){
//                     temp.ne.push_back(value.substr(1));
//                 }else{
//                     temp.len = (temp.len + (ll)value.size()) % mod;
//                 }
//             }
//             temp.flag = false;
//             mp[key] = temp;
//         }else if(op == 3){
//             ss >> key;
//             cout << dfs(key) << '\n';
//         }
//     }
//     return 0;
// }
