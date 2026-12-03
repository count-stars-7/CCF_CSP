// #include <bits/stdc++.h>
// using namespace std;

// vector<char> hex_chars = {'0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f'};
// string in_str, out_str, temp;
// int pin;

// int nextByte()
// {
//     int h = lower_bound(hex_chars.begin(), hex_chars.end(), in_str[pin]) - hex_chars.begin();
//     int l = lower_bound(hex_chars.begin(), hex_chars.end(), in_str[pin + 1]) - hex_chars.begin();
//     pin += 2;
//     return h * 16 + l;
// }

// void work()
// {
//     pin = 0;
//     in_str.clear();
//     out_str.clear();
//     int n;
//     cin >> n;
//     for (int i = 1; i <= (n + 7) / 8; ++i)
//     {
//         cin >> temp;
//         in_str += temp;
//     }

//     vector<int> vint_buf;
//     vint_buf.push_back(nextByte());
//     while (vint_buf.back() >= 128)
//     {
//         vint_buf.back() -= 128;
//         vint_buf.push_back(nextByte());
//     }
//     int m = 0;
//     for (int i = vint_buf.size() - 1; i >= 0; --i)
//     {
//         m = m * 128 + vint_buf[i];
//     }

//     while (pin < n * 2)
//     {
//         int byte = nextByte();
//         int type = byte & 3;
//         if (type == 0)
//         {
//             int len = (byte >> 2) + 1;
//             if (len == 61)
//             {
//                 len = nextByte() + 1;
//             }
//             else if (len == 62)
//             {
//                 len = nextByte() + nextByte() * 256 + 1;
//             }
//             else if (len == 63)
//             {
//                 len = nextByte() + nextByte() * 256 + nextByte() * 256 * 256 + 1;
//             }
//             else if (len == 64)
//             {
//                 len = nextByte() + nextByte() * 256 + nextByte() * 256 * 256 + nextByte() * 256 * 256 * 256 + 1;
//             }
//             while (len--)
//             {
//                 out_str += in_str[pin++];
//                 out_str += in_str[pin++];
//             }
//         }
//         else
//         {
//             int off, len;
//             if (type == 1)
//             {
//                 off = ((byte >> 5) << 8) + nextByte();
//                 len = ( (byte >> 2) & 7 ) + 4;
//             }
//             else
//             {
//                 off = nextByte() + nextByte() * 256;
//                 len = (byte >> 2) + 1;
//             }
//             off <<= 1;
//             len <<= 1;
//             string cpy = out_str.substr(out_str.size() - off, min(off, len));
//             while (len > 0)
//             {
//                 if (cpy.size() <= len)
//                 {
//                     out_str += cpy;
//                     len -= cpy.size();
//                 }
//                 else
//                 {
//                     out_str += cpy.substr(0, len);
//                     len = 0;
//                 }
//             }
//         }
//     }

//     for (int i = 0; i < (int)out_str.size(); i += 16)
//     {
//         cout << out_str.substr(i, min(16, (int)out_str.size() - i)) << '\n';
//     }
// }

// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     work();
//     return 0;
// }





#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
const int MAXN = 1005;
long long dp[MAXN][6];

int main()
{
int n;
cin >> n;
dp[1][0] = 1;
for(int i = 2; i <= n; i++)
{
dp[i][0] = dp[i-1][0] % MOD;
dp[i][1] = (dp[i-1][0] + dp[i-1][1] * 2) % MOD;
dp[i][2] = (dp[i-1][0] + dp[i-1][2]) % MOD;
dp[i][3] = (dp[i-1][1] + dp[i-1][3] * 2) % MOD;
dp[i][4] = (dp[i-1][1] + dp[i-1][2] + dp[i-1][4] * 2) % MOD;
dp[i][5] = (dp[i-1][3] + dp[i-1][4] + dp[i-1][5] * 2) % MOD;
}
cout << dp[n][5] << endl;
return 0;
}
