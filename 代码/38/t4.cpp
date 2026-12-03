#include<iostream>
#include<vector>
#include<cmath>
using namespace std;

vector<bool>list;

int main(){
    int n,m;
    cin>>n>>m;
    list.resize(n+1,true);
    for(int i=0;i<m;i++){
        int e;cin>>e;
        list[e]=false;
    }
    int res=0;
    long long ans=0;
    for(int i=1;i<=n-9;i++){//从1开始
        if(list[i]&&list[i+1]&&list[i+2]){
            int l=i;
            for(int j=i+3;j<=n-6;j++){
                if(list[j]&&list[j+1]&&list[j+2]&&list[j+3]&&list[j+4]&&list[j+5])
                    {
                        int r=j;
                        ans+=(int)(pow(26,(n-9-m)))%998244353;
                    }
            }
        }
    }
    cout<<ans;
    return 0;

}