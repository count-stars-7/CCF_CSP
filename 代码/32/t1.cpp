#include<vector>
#include<iostream>

using namespace  std;

int main(){
    int n,m;cin>>n>>m;
    vector<vector<long long>>ku(n,vector<long long>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>ku[i][j];
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            bool flag=true;
            for(int k=0;k<m;k++){
                if(ku[j][k]<=ku[i][k]){
                    flag=false;
                    break;
                }
            }
            if(flag){
                cout<<j+1<<"\n";
                break;
            }
            if(j==n-1&&!flag){
                cout<<0<<"\n";
                break;
            }
        }
    }
    return 0;
}