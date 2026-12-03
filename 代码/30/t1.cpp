#include<iostream>
#include<vector>

using namespace std;

int main(){
    int n;cin>>n;
    vector<vector<vector<char>>>g(n,vector<vector<char>>(8,vector<char>(8,0)));
    for(int k=0;k<n;k++){
        for(int i=0;i<8;i++){
            for(int j=0;j<8;j++){
                cin>>g[k][i][j];
            }
        }
    }
int cnt;
    for(int i=0;i<n;i++){
        cnt=0;
        for(int j=i;j>=0;j--){
            bool flag=true;
            for(int k=0;k<8;k++){
                string temp=string(g[i][k].begin(),g[i][k].end());
                string target=string(g[j][k].begin(),g[j][k].end());
                if(temp!=target){
                    flag=false;break;
                }   
                
            }
            if(flag)    cnt++;
        }
        cout<<cnt<<"\n";
    }
    return 0;

}