// #include<iostream>
// #include<string>
// #include<vector>

// using namespace std;
// string s;int s_length;
// vector<char>s_hanfuman(10000000);

// // void hafuman(int x);

// void hafuman(){
//      for(int i=0;i<s_length;i++){
//         int index=i;
//         if(s[i]=='0'){
//             // s_hanfuman.push_back(s[i]);
//             i=index*2;
//         }
//         else{           
//             // hafuman(i);
//             s_hanfuman[i]=s[i+1];
//             i=index;
//         }

//     }
// }


// int main(){
//     cin>>s;
//     s_length=s.length();
//     // for(int i=0;i<s_length;i++){
//     //     if(s[i]!='1')
//     //     {
//     //         s.push_back(s_temp[i]);
//     //     }
//     // }    


//     return 0;
// }







#include <iostream>
#include <string>
using namespace std;

struct Node {
    char ch;
    Node *l, *r;
    Node() : l(nullptr), r(nullptr) {}
    Node(char c) : ch(c), l(nullptr), r(nullptr) {}
};

Node* build(const string &s, int &idx) {

    if(s[idx]=='1'){
        idx++;
        char c=s[idx];
        idx++;
        return new Node(c);
    }
    else{
        idx++;
        Node *p=new Node();
        p->l=build(s,idx);
        p->r=build(s,idx);
        return p;
    }

}

void serialize(Node *u, string &res) {
    if (!u) return;
    if (!u->l && !u->r) {
        res += '1';
        res += u->ch;
        return;
    }
    res += '0';
    serialize(u->l, res);
    serialize(u->r, res);
}

// 遍历，用来查huffman编码（根到叶子，0左1右）
void getCode(Node *u, string now) {
    // if (!u) return;
    // if (!u->l && !u->r) {
    //     cout << u->ch << " : " << now << '\n';
    //     return;
    // }
    // getCode(u->l, now + '0');
    // getCode(u->r, now + '1');

    if(!u)  return ;

    // if(!u->l&&!u->r){
    //     cout<<
    // }

    getCode(u->l,now+'0');
    getCode(u->r,now+'1');
}

int main() {
    string s = "001b01c1d1a";
    int pos = 0;
    Node *root = build(s, pos);
    getCode(root, "");

    string out;
    serialize(root, out);
    cout << "serialize back: " << out << endl;
    return 0;
}
