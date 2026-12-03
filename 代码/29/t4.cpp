
// #include<iostream>
// #include<vector>
// #include<set>
// #include<string>

// using namespace std;

// int hex2int(char ch) {
//     if(ch >= '0' && ch <= '9') return ch - '0';
//     if(ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
//     if(ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
//     return 0;
// }

// int main(){
//     int n,q;
//     cin>>n>>q;
//     int k=n/16;
//     set<pair<pair<long long,long long>,int>>g;

//     for(int i=0;i<q;i++){
//         int flag=0;cin>>flag;
//         if(flag==1){
//             int id;cin>>id;
//             long long l=0;
//             for(int j=k-1;j>=0;j--){
//                 for(int s=3;s<=0;s--){
//                     char x;cin>>x;
//                     int x_int=hex2int(x);
//                     l+=x_int*(16>>(4*x_int));
//                 }
//                 l=l>>(j*4);
//                 if(j)
//                     cin.ignore();
//             }
//             long long r=0;
//             for(int j=k-1;j>=0;j--){
//                 for(int s=3;s<=0;s--){
//                     char x;cin>>x;
//                     int x_int=hex2int(x);
//                     r+=x_int*(16>>(4*x_int));
//                 }
//                 r=r>>(j*4);
//                 if(j)
//                     cin.ignore();
//             }

//         }





//     }



// }







#include <cstring>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <climits>
using namespace std;

using ull = unsigned long long;
const int W = 8;

struct BigNum {
    ull v[W];
    BigNum() {
        memset(v, 0, sizeof(v));
    }
    bool operator<(const BigNum& o) const {
        for (int i = W - 1; i >= 0; --i) {
            if (v[i] != o.v[i]) {
                return v[i] < o.v[i];
            }
        }
        return false;
    }
    bool operator==(const BigNum& o) const {
        for (int i = 0; i < W; ++i) {
            if (v[i] != o.v[i]) return false;
        }
        return true;
    }
};

int hex2int(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return 0;
}

BigNum str2bn(const string &s, int n) {
    BigNum res;
    vector<string> groups;
    string tmp;
    for (char ch : s) {
        if (ch == ':') {
            groups.push_back(tmp);
            tmp.clear();
        } else {
            tmp += ch;
        }
    }
    groups.push_back(tmp);
    int k = n / 16;
    for (int i = 0; i < k; i++) {
        ull val = 0;
        for (char ch : groups[i]) {
            val = val * 16 + hex2int(ch);
        }
        int total_shift = (k - 1 - i) * 16;
        int block_idx = W - 1 - (total_shift / 64);
        int shift_in_block = total_shift % 64;
        res.v[block_idx] |= val << shift_in_block;
    }
    return res;
}

struct Node {
    BigNum l, r;
    int id;
    Node(BigNum L = BigNum(), BigNum R = BigNum(), int x = 0) : l(L), r(R), id(x) {}
    bool operator<(const Node& o) const {
        return l < o.l;
    }
};

set<Node> odt;

auto split(BigNum x) {
    auto it = odt.lower_bound(Node(x));
    if (it != odt.end() && it->l == x) {
        return it;
    }
    --it;
    BigNum L = it->l;
    BigNum R = it->r;
    int v = it->id;
    odt.erase(it);
    odt.insert(Node(L, x, v));
    return odt.insert(Node(x, R, v)).first;
}

BigNum make_max(int n) {
    BigNum mx;
    int full = n / 64;
    int rem = n % 64;
    for(int i = 0; i < full; i++) {
        mx.v[W - 1 - i] = ULLONG_MAX;
    }
    if(rem > 0) {
        int pos = W - 1 - full;
        mx.v[pos] = (1ULL << rem) - 1;
    }
    return mx;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    BigNum zero;
    BigNum maxbn = make_max(n);
    odt.insert(Node(zero, maxbn, 0));

    while(q--) {
        int op;
        cin >> op;
        if(op == 1) {
            int id;
            string sl, sr;
            cin >> id >> sl >> sr;
            BigNum l = str2bn(sl, n);
            BigNum r = str2bn(sr, n);
            auto itr = split(r);
            auto itl = split(l);
            bool has_other = false, has_zero = false;
            for(auto it = itl; it != itr; ++it) {
                if(it->id != 0 && it->id != id) {
                    has_other = true;
                }
                if(it->id == 0) {
                    has_zero = true;
                }
            }
            if(has_other || !has_zero) {
                cout << "NO\n";
            } else {
                odt.erase(itl, itr);
                odt.insert(Node(l, r, id));
                cout << "YES\n";
            }
        } else if(op == 2) {
            string s;
            cin >> s;
            BigNum x = str2bn(s, n);
            auto it = odt.lower_bound(Node(x));
            if(it != odt.begin()) --it;
            cout << it->id << '\n';
        } else if(op == 3) {
            string sl, sr;
            cin >> sl >> sr;
            BigNum l = str2bn(sl, n);
            BigNum r = str2bn(sr, n);
            auto itr = split(r);
            auto itl = split(l);
            int tar = itl->id;
            bool ok = true;
            for(auto it = itl; it != itr; ++it) {
                if(it->id != tar) {
                    ok = false;
                    break;
                }
            }
            cout << (ok ? tar : 0) << '\n';
        }
    }
    return 0;
}









