#include<iostream>
#include<vector>

using namespace std;

vector<vector<int>> num;
int n,m,t;
int current_n,current_m;

void chongsu(int p,int q){
    vector<vector<int>>num_temp(p,vector<int>(q));
    int k_index=0;
    vector<int>num_k(n*m);
    for(int i=0;i<current_n;i++){
        for(int j=0;j<current_m;j++){
            num_k[k_index]=num[i][j];
            k_index++;
        }
    }
    int k_index_temp=0;
    for(int i=0;i<p;i++){
        for(int j=0;j<q;j++){
            num_temp[i][j]=num_k[k_index_temp];
            k_index_temp++; 
        }
    }
    current_n=p;current_m=q;
    num.resize(current_n,vector<int>(current_m,0));
    num=num_temp;
}

void zhuanzhi(){
    vector<vector<int>>num_temp(current_m,vector<int>(current_n));
    for(int i=0;i<current_m;i++){
        for(int j=0;j<current_n;j++){
            num_temp[i][j]=num[j][i];
        }
    }   
    int temp=current_n;
    current_n=current_m;current_m=temp;
    num.resize(current_n,vector<int>(current_m,0));
    num=num_temp;
}

int chaxun(int i,int j){
    return num[i][j];
}

using namespace std;
int main(){
    cin>>n>>m>>t;
    num.resize(n,vector<int>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>num[i][j];
        }
    }
    
    vector<vector<int>> pos(t,vector<int>(3));
    for(int i=0;i<t;i++){
        for(int j=0;j<3;j++){
            cin>>pos[i][j];
        }
    }
    current_n=n,current_m=m;
    for(int i=0;i<t;i++){
        if(pos[i][0]==1)    chongsu(pos[i][1],pos[i][2]);
        if(pos[i][0]==2)    zhuanzhi();
        if(pos[i][0]==3)    cout<<chaxun(pos[i][1],pos[i][2])<<"\n";
    }
    
    return 0;
}   
