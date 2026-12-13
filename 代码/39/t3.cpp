// // #include<iostream>
// // #include<string>
// // #include<vector>

// // using namespace std;
// // string s;int s_length;
// // vector<char>s_hanfuman(10000000);

// // // void hafuman(int x);

// // void hafuman(){
// //      for(int i=0;i<s_length;i++){
// //         int index=i;
// //         if(s[i]=='0'){
// //             // s_hanfuman.push_back(s[i]);
// //             i=index*2;
// //         }
// //         else{           
// //             // hafuman(i);
// //             s_hanfuman[i]=s[i+1];
// //             i=index;
// //         }

// //     }
// // }


// // int main(){
// //     cin>>s;
// //     s_length=s.length();
// //     // for(int i=0;i<s_length;i++){
// //     //     if(s[i]!='1')
// //     //     {
// //     //         s.push_back(s_temp[i]);
// //     //     }
// //     // }    


// //     return 0;
// // }







// #include <iostream>
// #include <string>
// using namespace std;

// struct Node {
//     char ch;
//     Node *l, *r;
//     Node() : l(nullptr), r(nullptr) {}
//     Node(char c) : ch(c), l(nullptr), r(nullptr) {}
// };

// Node* build(const string &s, int &idx) {

//     if(s[idx]=='1'){
//         idx++;
//         char c=s[idx];
//         idx++;
//         return new Node(c);
//     }
//     else{
//         idx++;
//         Node *p=new Node();
//         p->l=build(s,idx);
//         p->r=build(s,idx);
//         return p;
//     }

// }

// void serialize(Node *u, string &res) {
//     if (!u) return;
//     if (!u->l && !u->r) {
//         res += '1';
//         res += u->ch;
//         return;
//     }
//     res += '0';
//     serialize(u->l, res);
//     serialize(u->r, res);
// }

// // 遍历，用来查huffman编码（根到叶子，0左1右）
// void getCode(Node *u, string now) {
//     // if (!u) return;
//     // if (!u->l && !u->r) {
//     //     cout << u->ch << " : " << now << '\n';
//     //     return;
//     // }
//     // getCode(u->l, now + '0');
//     // getCode(u->r, now + '1');

//     if(!u)  return ;

//     // if(!u->l&&!u->r){
//     //     cout<<
//     // }

//     getCode(u->l,now+'0');
//     getCode(u->r,now+'1');
// }

// int main() {
//     string s = "001b01c1d1a";
//     int pos = 0;
//     Node *root = build(s, pos);
//     getCode(root, "");

//     string out;
//     serialize(root, out);
//     cout << "serialize back: " << out << endl;
//     return 0;
// }











#include<bits/stdc++.h>
using namespace std;

int s,d;
map<char,string> huffman_biao;
map<string,char> huff_dec;
vector<pair<string,string>> jing;
deque<pair<string,string>> dong;
string huffman;
vector<pair<string,string>> ans;

struct node{
    char c;
    node *l;
    node *r;
    node(char c):c(c),l(nullptr),r(nullptr){}
    node():l(nullptr),r(nullptr){}
};

node* huffman_fun(int &index){
    if(huffman[index]=='1'){
        index++;
        char c=huffman[index];
        index++;
        return new node(c);
    }else{
        index++;
        node*p=new node();
        p->l=huffman_fun(index);
        p->r=huffman_fun(index);
        return p;
    }
}

void dfs(node* root, string cur, map<char,string> &mp){
    if(root == nullptr) return;
    if(root->l == nullptr && root->r == nullptr){
        mp[root->c] = cur;
        huff_dec[cur] = root->c;
        return;
    }
    dfs(root->l, cur+'0', mp);
    dfs(root->r, cur+'1', mp);
}

void work_1(int i){
    i=i-1;
    if(i<s){
        auto it=jing.begin();
        for(int j=0;j<i;j++) it++;
        string k=it->first;string v=it->second;
        ans.push_back({k,v});
    }else{
        i-=s;
        auto temp=dong;
        for(int j=0;j<i;j++) temp.pop_front();
        auto it=temp.front();
        string k=it.first;string v=it.second;
        ans.push_back({k,v});
    }
}

int hex2val(char c){
    if(c>='0'&&c<='9') return c-'0';
    return 10 + (c-'a');
}

string jiema(string s){
    if(s.empty() || s[0] != 'H') return s;
    string hex_str = s.substr(1);
    vector<uint8_t> bytes;
    for(int i=0;i<hex_str.size();i+=2){
        int hi = hex2val(hex_str[i]);
        int lo = hex2val(hex_str[i+1]);
        bytes.push_back((hi << 4) | lo);
    }
    if(bytes.empty()) return "";
    int p = bytes.back();
    bytes.pop_back();
    string bits;
    for(uint8_t b : bytes){
        for(int i=7;i>=0;i--){
            if(b & (1 << i)) bits += '1';
            else bits += '0';
        }
    }
    if(p <= (int)bits.size()) bits.resize(bits.size() - p);
    string cur, res;
    for(char ch : bits){
        cur += ch;
        auto it = huff_dec.find(cur);
        if(it != huff_dec.end()){
            res += it->second;
            cur.clear();
        }
    }
    return res;
}

void work_2(){
    int flag;cin>>flag;
    string k,v;
    if(flag!=0){
        int i;cin>>i;
        work_1(i);
        k=ans.back().first;ans.pop_back();
        cin>>v;
    }else{
        cin>>k>>v;
    }
    k = jiema(k);
    v = jiema(v);
    ans.push_back({k,v});
    if(dong.size() >= d) dong.pop_back();
    dong.push_front({k,v});
}

void work_3(){
    int flag;cin>>flag;
    string k,v;
    if(flag!=0){
        int i;cin>>i;
        work_1(i);
        k=ans.back().first;ans.pop_back();
        cin>>v;
    }else{
        cin>>k>>v;
    }
    k = jiema(k);
    v = jiema(v);
    ans.push_back({k,v});
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>s>>d;
    for(int i=0;i<s;i++){
        string k,v;
        cin>>k>>v;
        jing.push_back({k,v});
    }
    cin>>huffman;
    int index=0;
    node* tree=huffman_fun(index);
    dfs(tree,"",huffman_biao);
    int n;cin>>n;
    for(int i=0;i<n;i++){
        int op;cin>>op;
        if(op == 1){
            int pos;cin>>pos;
            work_1(pos);
        }else if(op == 2){
            work_2();
        }else{
            work_3();
        }
    }
    for(auto t:ans){
        cout<<t.first<<": "<<t.second<<"\n";
    }
    return 0;
}
