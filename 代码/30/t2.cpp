#include<iostream>
#include<vector>

using namespace std;

int main(){
    int n,d;cin>>n>>d;
    vector<vector<int>>q(n,vector<int>(d));
    vector<vector<int>>kt(n,vector<int>(d));
    vector<vector<int>>v(n,vector<int>(d));
    for(int i=0;i<n;i++){
        for(int j=0;j<d;j++){
            cin>>q[i][j];
        }
    }
    for(int i=0;i<d;i++){
        for(int j=0;j<n;j++){
            cin>>kt[i][j];
        }
    }   

    for(int i=0;i<n;i++){
        for(int j=0;j<d;j++){
            cin>>v[i][j];
        }
    }

    // vector<vector<int>>kt(d,vector<int>(n));
    // for(int i=0;i<n;i++){
    //     for(int j=0;j<d;j++){
    //         ;
    //     }
    // }    

    

}