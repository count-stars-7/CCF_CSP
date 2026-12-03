// #include<iostream>
// #include<vector>

// using namespace std;

// int main()
// {
//     ios::sync_with_stdio(false); cin.tie(nullptr);
//     int n,k,m;
//     cin>>n>>m>>k;
//     vector<pair<int,int>>shijian(n);
//     for(int i=0;i<n;i++)    cin>>shijian[i].first>>shijian[i].second;
//     // vector<int>cha(m);
//     int index=0;
//     for(int i=0;i<m;i++){
//         int cha;cin>>cha;
//         int cnt=0;
//         for(int j=index;j<n;j++){
//             int t=shijian[j].first;int s=shijian[j].second;
//             if(cha+k>t) index=j;//太早了，检测结果没出
//             if(t>=cha+k&&t<=cha+k+s-1)    cnt++;
//         }
//         cout<<cnt<<"\n";
//     }    
//     return 0;
// }





// #include<iostream>
// #include<algorithm>
// using namespace std;
// const int MAXQ=200000;
// int d[MAXQ+2];
// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n,m,k;
//     cin>>n>>m>>k;
//     for(int i=0;i<n;i++)
//     {
//         int t,c;
//         cin>>t>>c;
//         int A = t - c + 1 - k;
//         int B = t - k;
//         int L = max(A,1);
//         int R = min(B,MAXQ);
//         if(L>R) continue;
//         d[L]++;
//         d[R+1]--;
//     }
//     int pre=0;
//     int ans[MAXQ+1];
//     for(int i=1;i<=MAXQ;i++)
//     {
//         pre += d[i];
//         ans[i]=pre;
//     }
//     for(int i=0;i<m;i++)
//     {
//         int q;
//         cin>>q;
//         cout<<ans[q]<<'\n';
//     }
//     return 0;
// }





#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m,k;
    cin>>n>>m>>k;
    vector<pair<int,int>> evt;
    for(int i=0;i<n;i++)
    {
        int t,c;
        cin>>t>>c;
        int A = t - c + 1 - k;
        int B = t - k;
        evt.emplace_back(A, 1);
        evt.emplace_back(B+1, -1);
    }
    sort(evt.begin(), evt.end());
    int p=0;
    int now=0;
    for(int i=0;i<m;i++)
    {
        int q;
        cin>>q;
        while(p < evt.size() && evt[p].first <= q)
        {
            now += evt[p].second;
            p++;
        }
        cout<<now<<'\n';
    }
    return 0;
}
