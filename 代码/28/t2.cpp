// #include <iostream>
// #include<vector>
// using namespace std;

// int main(){
//     int n,m;cin>>n>>m;
//     vector<int>qianqu(m);
//     vector<int>xiaohao(m);
//     for(int i=0;i<m;i++){
//         cin>>qianqu[i];
//     }
//     for(int i=0;i<m;i++){
//         cin>>xiaohao[i];
//     }   
//     for(int i=0;i<m;i++){
//         int ans=xiaohao[i];
//         int index=qianqu[i];
//         while(qianqu[index]!=0){
//             ans+=xiaohao[index];
//             index=qianqu[index];
//         }
//         cout<<ans<<" ";
//     } 
//     return 0;
// }





#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> p(m + 1);
    vector<int> t(m + 1);
    vector<int> early(m + 1);
    vector<int> late(m + 1);
    bool ok = true;

    // p[i]：i号科目的前驱；t[i]：i耗时
    for (int i = 1; i <= m; i++)
    {
        cin >> p[i];
    }
    for (int i = 1; i <= m; i++)
    {
        cin >> t[i];
    }

    // ========= 正向求最早开始 early =========
    for (int i = 1; i <= m; i++)
    {
        if (p[i] == 0)
        {
            early[i] = 1;
        }
        else
        {
            early[i] = early[p[i]] + t[p[i]];
        }
        // 判断最早安排下，能不能在n天内结束
        int end = early[i] + t[i] - 1;
        if (end > n)
        {
            ok = false;
        }
    }

    // 输出最早一行
    for (int i = 1; i <= m; i++)
    {
        if (i > 1) cout << " ";
        cout << early[i];
    }
    cout << endl;

    // 如果不能全部完成，到此结束，不输出late
    if (!ok)
    {
        return 0;
    }

    // ========= 反向求最晚开始 late =========
    for (int i = m; i >= 1; i--)
    {
        int min_son = 1e9;
        // 找所有后继j：j>i，p[j]==i
        for (int j = i + 1; j <= m; j++)
        {
            if (p[j] == i)
            {
                min_son = min(min_son, late[j]);
            }
        }
        if (min_son == 1e9)
        {
            // 没有后继，只要自己不超过n
            late[i] = n - t[i] + 1;
        }
        else
        {
            // 有后继：late[i] = 后继最小late - 自己耗时
            late[i] = min_son - t[i];
        }
    }

    // 输出最晚一行
    for (int i = 1; i <= m; i++)
    {
        if (i > 1) cout << " ";
        cout << late[i];
    }
    cout << endl;

    return 0;
}
