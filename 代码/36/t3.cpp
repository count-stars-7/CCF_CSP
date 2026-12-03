#include<iostream>
#include<vector>

using namespace std;

int flag;long long index;
int n,N,q;
vector<vector<pair<int,bool>>>huancun;
int index_huan;

void gengxin(int first){
    auto huancun_temp=huancun[index_huan];
    huancun_temp[0]=huancun[index_huan][first];
    for(int i=0;i<n;i++){
        if(i!=first){
            huancun_temp.push_back(huancun[index_huan][i]);
        }
    }
    swap(huancun_temp,huancun[index_huan]);
}

int read(){
    int k=-1;
    for(int i=0;i<n;i++){
        if(huancun[index_huan][i].first==index){
            k=i;
            break;
        }
    }
    if(k!=-1){
        gengxin(k);
        return k;
    }
    else    return k;
}

void write(){
    int i=-1;
    for(i=0;i<n;i++){
        if(huancun[index_huan][i].first==0){
            huancun[index_huan][i].first=index;
            huancun[index_huan][i].second=true;
            cout<<index<<" "<<huancun[index_huan][i].first<<"\n";
            break;
        }
    }
    gengxin(i);
}

void tihuan(){
    int i=0;
    for(i=0;i<n;i++){
        if(huancun[index_huan][i].first==index) break;
    }
    huancun[index_huan][i].first=index;
    if(huancun[index_huan][i].second)   cout<<" "<<index<<huancun[index_huan][i].first<<"\n";
    gengxin(i);
}


int main(){
    cin>>n>>N>>q;
    huancun.resize(N,vector<pair<int,bool>>(n,{-1,false}));
    while(q--){
        cin>>flag>>index;
        index_huan=(index%(N*n))/n;

        if(flag==0){
            if(read()==-1){//读取发现没有
                cout<<flag<<" "<<index<<"\n";
                write();
            }
        }
        else{
            if(read()<n-1){//写入前读一下发现没满
                write();
            }
            if(huancun[index_huan][n].first!=-1){//写入前读取发现满，需要替换操作
                tihuan();
            }
            cout<<flag<<" "<<index<<"\n";
        }
    }
    return 0;
} 