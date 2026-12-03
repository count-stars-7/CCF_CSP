// #include<iostream>
// #include<vector>
// #include<cmath>

// using namespace std;

// vector<int> tohex(int e){//将输入数转成二进制vector
//     vector<int>e_to_two;
//     while(e){
//         e_to_two.push_back(e%2);
//         e/=2;
//     }
//     int length=e_to_two.size();
//     for(int i=length;i<=9;i++){
//         e_to_two.push_back(0);
//     }
//     e_to_two.erase(e_to_two.begin(),e_to_two.end());//4====000 000 100
//     return e_to_two;
// }

// vector<int> two_ten_3(vector<int>x){
//     vector<int>x_3wei;
//     int res=0;
//     for(int i=0;i<9;i++){
//         res+=x[i]*(pow(2,9-i-1));
//         if((i+1)%3==0)  x_3wei.push_back(res);
//     }
//     return x_3wei;
// }

// // vector<int> tohex_little(int e){
// //     vector<int>e_to_two_little;
// //     while(e){
// //         e_to_two_little.push_back(e%2);
// //         e/=2;
// //     }
// //     return e_to_two_little;
// // }

// int yihuo(int e,vector<int>&k,int i){
//     vector<int> e_9wei=tohex(e);
//     vector<int> e_3wei=two_ten_3(e_9wei);
//     vector<int>yihuo_3;
//     vector<int>yihuo_9;
//     for(int i=0;i<3;i++){
//         int x=(((e_3wei[i]*e_3wei[i])+(k[i]*k[i]))%8)^k[i];
//         while(x){
//             yihuo_3.push_back(x%2);
//             x/=2;
//         }
//         yihuo_3.erase(yihuo_3.begin(),yihuo_3.end());
//         yihuo_9.push_back(yihuo_3[i]);
//     }
//     int res=0;
//     for(int i=0;i<9;i++){
//         res+=yihuo_9[i]*(pow(2,))
//     }
    
// }





// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
    
//     int n,m;cin>>n>>m;
//     vector<int>k(m);vector<long long>a(n);
//     for(int i=0;i<m;i++)    cin>>k[i];  for(int i=0;i<n;i++)    cin>>a[i];
//     for(int i=0;i<n;i++){
//         for(long long x=0;i<a[i];x++){
//             if(x<8){

//             }
//         }
//     }

// }





// AI生成
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// 定义 f(x, k) = ((x^2 + k^2) mod 8) XOR k
int f(int x, int k) {
    return ((x * x + k * k) % 8) ^ k;
}

// 定义 g(x, k): 将 x 的9位拆成 a,b,c，输出新9位数
int g(int x, int k) {
    int a = (x >> 6) & 7;  // 高3位
    int b = (x >> 3) & 7;  // 中3位
    int c = x & 7;         // 低3位

    int new_b = b;
    int new_c = c ^ f(b, k);
    int new_a = a ^ f(c, k);

    return (new_b << 6) | (new_c << 3) | new_a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> k(m);
    for (int i = 0; i < m; ++i) {
        cin >> k[i];
    }

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // 预处理: 对每个输入 x in [0, 512)，计算经过 m 步后的输出 y
    unordered_map<int, int> output_to_input;  // y -> x
    for (int x = 0; x < 512; ++x) {
        int cur = x;
        for (int i = 0; i < m; ++i) {
            cur = g(cur, k[i]);
        }
        output_to_input[cur] = x;
    }

    // 对每个查询 a_i，输出对应的输入
    for (int i = 0; i < n; ++i) {
        cout << output_to_input[a[i]];
        if (i < n - 1) cout << " ";
    }
    cout << endl;

    return 0;
}
