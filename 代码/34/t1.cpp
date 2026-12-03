#include<iostream>
#include<vector>

using namespace std;

int main(){
    int n,m,p,q;
    cin>>n>>m>>p>>q;
    vector<vector<int>>ori(n,vector<int>(m));
    vector<int>k(n*m);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>ori[i][j];
            k[i*m+j]=ori[i][j];
        }
    }
    vector<vector<int>>hou(p,vector<int>(q));
    int k_index=0;
    for(int i=0;i<p;i++){
        for(int j=0;j<q;j++){
            hou[i][j]=k[k_index];
            k_index++; 
            cout<<hou[i][j]<<" ";
        }
       cout<<"\n";
    }
    return 0;
}