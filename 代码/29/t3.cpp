#include<iostream>
#include<vector>
#include<unordered_map>

using namespace std;

// struct DN{
//     int id;
//     vector<long long>shu;

//     DN():shu(500+1,0){};//构造函数初始化
//     // vector<long long> shu{500, 0};   //或者({})初始化,结构体内不能（）初始化
// };

unordered_map<long long,unordered_map<long long,long long>>ulist;//用户i的属性表，属性表：属性k的值v

// bool check(auto &u,long long k,long long v){
//     if(u.count(k)&&u[k]==v) return true;
// }

int main(){
    int n;cin>>n;
    // vector<DN>uslist(n+1);
    while(n--){
        long long id;cin>>id;
        int shu_cnt;cin>>shu_cnt;
        for(long long i=0;i<shu_cnt;i++){
            long long k;cin>>k;
            long long v;cin>>v;
            ulist[id].insert({k,v});
        }
    }
    int m;cin>>m;
    cin.ignore();
    while(m--){
        string work;getline(cin, work);
        int length=work.size();

        bool hasAnd = (work.find('&') != string::npos);
        bool hasOr  = (work.find('|') != string::npos);

        if(hasAnd){
            for(auto &u:ulist){//传入用户
                bool flag=true;
                for(int i=2;i<work.size();i+=2){
                    long long k=work[i]-'0';long long v=work[i+2]-'0';
                    auto &inner = u.second;
                    if(work[i+1]==':'){
                        if(!inner.count(k)||inner[k]!=v){
                            flag=false;break;
                        }                         
                    }
                    else{
                        if(!inner.count(k)||inner[k]==v){
                            flag=false;break;
                        }                         
                    }
                }
                if(flag)    cout<<u.first<<" ";
            }
            cout<<"\n";
        }


        if(hasOr){
            for(auto &u:ulist){//传入用户
                bool flag=false;
                for(int i=2;i<work.size();i+=2){
                    long long k=work[i]-'0';long long v=work[i+2]-'0';
                    auto &inner = u.second;
                    if(work[i+1]==':'){
                        if(inner.count(k)&&inner[k]==v){
                            flag=true;break;
                        }                         
                    }
                    else{
                        if(inner.count(k)&&inner[k]!=v){
                            flag=true;break;
                        }                         
                    }
                  
                }
                if(flag)   cout<<u.first<<" ";                
            }
            cout<<"\n";
        }

        if(!hasAnd && !hasOr){
            long long k=work[0]-'0';
            long long v=work[2]-'0';
            if(work[1]==':'){
                for(auto &u:ulist){
                    auto &inner = u.second;
                    if(inner.count(k)&&inner[k]==v){
                        cout<<u.first<<" ";
                    }
                }
                cout<<"\n";
            }
            else{
                for(auto &u:ulist){
                    auto &inner = u.second;
                    if(inner.count(k)&&inner[k]!=v){
                        cout<<u.first<<" ";
                    }
                }
                cout<<"\n";               
            }            
        }
        cout<<"\n";
    }
    return 0;
}












#include<iostream>
#include<vector>
#include<unordered_map>
#include<string>
#include<stack>
#include<algorithm>

using namespace std;

unordered_map<long long, unordered_map<long long, long long>> ulist;

// 从 pos 开始读出一个 NUMBER，pos 传引用后移
long long read_num(const string &s, int &pos) {
    long long res = 0;
    while (pos < s.size() && isdigit(s[pos])) {
        res = res * 10 + s[pos] - '0';
        pos++;
    }
    return res;
}

// 对单个用户 u，解析整条表达式，返回是否满足
bool match_expr(const string &s, const unordered_map<long long, long long> &u) {
    stack<bool> val_stk;
    stack<char> op_stk;
    int pos = 0;
    while (pos < s.size()) {
        char ch = s[pos];
        if (ch == '(') {
            pos++;
        } else if (ch == ')') {
            pos++;
            // 右括号，尝试合并
            if (!op_stk.empty() && val_stk.size() >= 2) {
                bool r = val_stk.top(); val_stk.pop();
                bool l = val_stk.top(); val_stk.pop();
                char op = op_stk.top(); op_stk.pop();
                if (op == '&') val_stk.push(l && r);
                else val_stk.push(l || r);
            }
        } else if (ch == '&' || ch == '|') {
            op_stk.push(ch);
            pos++;
        } else if (isdigit(ch)) {
            long long k = read_num(s, pos);
            char op = s[pos++];
            long long v = read_num(s, pos);
            bool ok = false;
            auto it = u.find(k);
            if (it != u.end()) {
                if (op == ':') ok = (it->second == v);
                else ok = (it->second != v);
            }
            val_stk.push(ok);
        } else {
            pos++;
        }
    }
    return val_stk.top();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        long long id;
        int cnt;
        cin >> id >> cnt;
        for (int i = 0; i < cnt; ++i) {
            long long k, v;
            cin >> k >> v;
            ulist[id][k] = v;
        }
    }
    int m;
    cin >> m;
    while (m--) {
        string work;
        cin >> work;
        vector<long long> ans;
        for (auto &entry : ulist) {
            long long uid = entry.first;
            auto &attr = entry.second;
            if (match_expr(work, attr)) {
                ans.push_back(uid);
            }
        }
        sort(ans.begin(), ans.end());
        for (int i = 0; i < ans.size(); ++i) {
            if (i > 0) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
