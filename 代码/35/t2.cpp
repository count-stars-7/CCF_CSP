// #include<iostream>
// #include<vector>
// #include<string>
// using namespace std;

// string s;
// int n;long long  k;
// vector<string>f;
// vector<long long>f_k;

// string chuli(int k,string origin){
// string now = origin;
// while(k--){
//     string next = now;
//     for(int j=1;j<now.length()-1;j++){
//         for(int i=0;i<n;i++){
//             if(now[j]==f[i][1])   next[j]=f[i][2];
//         }
//     } 
//     now=next;      
// }
// return now;
// }

// int main(){
//     getline(cin,s);
//     cin>>n;
//     int n_temp=n;
//     cin.ignore();
//     while(n_temp--){
//         string temp;
//         getline(cin,temp);
//         f.push_back(temp);
//     }
//     cin>>k;
//     int k_temp=k;;
//     while(k_temp--){
//         int temp;cin>>temp;
//         f_k.push_back(temp);
//     }
//     for(int i=0;i<k;i++){
//         cout<<chuli(f_k[i],s)<<"\n";
//     }
//     return 0;
// }










#include<iostream>
#include<string>
using namespace std;

const int MAXT = 30;
// jump[t][ch] : ch 经过 2^t 次变换后的字符
char jump[MAXT][256];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);
    // 剥离首尾#
    string origin = s.substr(1, s.size() - 2);

    // 初始化：默认变换后是自己
    for(int c = 0; c < 256; c++)
        jump[0][c] = c;

    int n;
    cin >> n;
    cin.ignore();
    for(int i = 0; i < n; i++)
    {
        string rule;
        getline(cin, rule);
        // rule形如 #xy# → rule[1]=x, rule[2]=y
        char x = rule[1];
        char y = rule[2];
        jump[0][(unsigned char)x] = y;
    }

    // 倍增预处理
    for(int t = 1; t < MAXT; t++)
    {
        for(int c = 0; c < 256; c++)
        {
            jump[t][c] = jump[t-1][ (unsigned char)jump[t-1][c] ];
        }
    }

    int m;
    cin >> m;
    for(int q = 0; q < m; q++)
    {
        long long ki;
        cin >> ki;
        string res = origin;
        for(int p = 0; p < res.size(); p++)
        {
            char ch = res[p];
            long long k = ki;
            for(int t = 0; t < MAXT; t++)
            {
                if(k & (1LL << t))
                {
                    ch = jump[t][ (unsigned char)ch ];
                }
            }
            res[p] = ch;
        }
        cout << "#" << res << "#\n";
    }
    return 0;
}
