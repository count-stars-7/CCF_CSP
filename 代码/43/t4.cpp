// #include<iostream>
// #include<vector>
// #include<cmath>
// #include<algorithm>
// using namespace std;

// long long cnt;
// long long n,k,op;
// vector<long long>num;
// vector<vector<long long>>mp;

// int isin(long long low,long long high,long long rlow,long long rhigh,long long s){
//     if(op==1){
//         for(long long i=low;i<high;i++)
//         {
//             if(mp[s][i]!=0)  
//             return 1;
//         }
//         for(long long i=rlow;i<rhigh;i++){
//             if(mp[s][i]!=0)  
//             return 1;
//         }
//         return 0;
//     }
//     else{
//         if(mp[s][i]||mp[s][])
//             return 1;
//     }
//     return 0;
// }

// int main()
// {
//     cin>>n>>k>>op;
//     mp.resize(n + 10, vector<long long>(n + 10, 0));
//     num.resize(n);
//     for(int i=0;i<n;i++){
//         cin>>num[i];
//     }
//     for(long long i=0;i<n;i++){
//         long long low=num[i]/(k+1);long long high=num[i]/k;
//         long long rlow=num[i]*k;long long rhigh=num[i]*(k+1);  
//         long long lindex=num[i]/k;long long rindex=num[i]*k;
//         for(long long j=0;j<n;j++)
//         {
//             if(!isin(low,high,rlow,rhigh,j)){
//                 mp[j][num[i]]=num[i];
//                 cnt=max(cnt,j);
//                 break;
//             }
//         }
//     }
//     long long sum=0;
//     cout<<cnt<<endl;
//     vector<long long> ji(n);
//     for(int i=0;i<=cnt;i++){
//         for(int j=0;j<n;j++){
//             if(mp[i][j]){
//                 ji[sum]=mp[i][j];
//                 sum++;
//             }
//         }
//         cout<<sum<<" ";
//         for(int h=0;h<sum;h++){
//             cout<<ji[h]<<" ";
//         }cout<<endl;
//     sum=0;
//     }

//     return 0;

// }












#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int n,k,op;

bool canPut(long long x,vector<long long>& g)
{
    for(auto y:g)
    {
        if(op==1)
        {
            if(x/y == k)
                return false;
        }
        else
        {
            if(x == y*k)
                return false;
        }
    }
    return true;
}

int main()
{
    cin>>n>>k>>op;
    vector<long long> a(n);
    for(int i=0;i<n;i++)
        cin>>a[i];
    sort(a.begin(),a.end());
    vector<vector<long long>> grp;
    for(auto num:a)
    {
        bool ok=false;
        for(auto &g:grp)
        {
            if(canPut(num,g))
            {
                g.push_back(num);
                ok=true;
                break;
            }
        }
        if(!ok)
        {
            grp.push_back({num});
        }
    }
    cout<<grp.size()<<endl;
    for(auto &g:grp)
    {
        cout<<g.size();
        for(auto v:g)
            cout<<" "<<v;
        cout<<endl;
    }
    return 0;
}
