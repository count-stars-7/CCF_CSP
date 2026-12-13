// #include<iostream>
// #include<vector>

// using namespace std;

// int flag;long long index;
// int n,N,q;
// vector<vector<pair<int,bool>>>huancun;
// int index_huan;

// void gengxin(int first){
//     auto huancun_temp=huancun[index_huan];
//     huancun_temp[0]=huancun[index_huan][first];
//     for(int i=0;i<n;i++){
//         if(i!=first){
//             huancun_temp.push_back(huancun[index_huan][i]);
//         }
//     }
//     swap(huancun_temp,huancun[index_huan]);
// }

// int read(){
//     int k=-1;
//     for(int i=0;i<n;i++){
//         if(huancun[index_huan][i].first==index){
//             k=i;
//             break;
//         }
//     }
//     if(k!=-1){
//         gengxin(k);
//         return k;
//     }
//     else    return k;
// }

// void write(){
//     int i=-1;
//     for(i=0;i<n;i++){
//         if(huancun[index_huan][i].first==0){
//             huancun[index_huan][i].first=index;
//             huancun[index_huan][i].second=true;
//             cout<<index<<" "<<huancun[index_huan][i].first<<"\n";
//             break;
//         }
//     }
//     gengxin(i);
// }

// void tihuan(){
//     int i=0;
//     for(i=0;i<n;i++){
//         if(huancun[index_huan][i].first==index) break;
//     }
//     huancun[index_huan][i].first=index;
//     if(huancun[index_huan][i].second)   cout<<" "<<index<<huancun[index_huan][i].first<<"\n";
//     gengxin(i);
// }


// int main(){
//     cin>>n>>N>>q;
//     huancun.resize(N,vector<pair<int,bool>>(n,{-1,false}));
//     while(q--){
//         cin>>flag>>index;
//         index_huan=(index%(N*n))/n;

//         if(flag==0){
//             if(read()==-1){//读取发现没有
//                 cout<<flag<<" "<<index<<"\n";
//                 write();
//             }
//         }
//         else{
//             if(read()<n-1){//写入前读一下发现没满
//                 write();
//             }
//             if(huancun[index_huan][n].first!=-1){//写入前读取发现满，需要替换操作
//                 tihuan();
//             }
//             cout<<flag<<" "<<index<<"\n";
//         }
//     }
//     return 0;
// } 





#include<bits/stdc++.h>

using namespace std;
int o;int a;
int n,N,q;
vector<pair<int,int>>ans;

struct node{
    int id;
    bool flag=false;
    bool operator==(int v) const {
        return this->id == v;
    }
};
vector<deque<node>>node_list;

int index_map(int x){
    return x/n%N;
}//在哪个缓存组内

void read_fun(){
    int index=index_map(a);
    auto &nodeG = node_list[index];
    auto it=find(nodeG.begin(),nodeG.end(),a);
    if(it==nodeG.end()){//缓存不存在这个值
        node temp; temp.flag=false;temp.id=a;
        ans.push_back({0,a});
        if(nodeG.size()>=n){//不存在，且队满
            auto t=nodeG.back();
            if(t.flag==true){//被修改过，写入内存
                ans.push_back({1,t.id});
            }
            nodeG.pop_back();//最后一个值直接弹出
        }
        //无论是否满，只要不存在就替换添加到缓存中
        nodeG.push_front(temp);
    }
    else{
        node tmp = *it;
        nodeG.erase(it);
        nodeG.push_front(tmp);
    }
    //存在，不操作
}

void write_fun(){
    int index=index_map(a);
    auto &nodeG = node_list[index];
    auto it=find(nodeG.begin(),nodeG.end(),a);
    if(it==nodeG.end()){//如果缓存里没有这个值
        node temp; temp.flag=true;temp.id=a;
        if(nodeG.size()>=n){//不存在，且队满
            auto t=nodeG.back();
            if(t.flag==true){
                ans.push_back({1,t.id});
            }
            nodeG.pop_back();
        }
        //无论是否满，只要不存在就添加到缓存中
        nodeG.push_front(temp);
        ans.push_back({0,a});//先从内存读取它
    }
    else{
        it->flag = true;
        node tmp = *it;
        nodeG.erase(it);
        nodeG.push_front(tmp);
    }
}

int main(){
    
    cin>>n>>N>>q;
    node_list.resize(N);
    while(q--){
        cin>>o>>a;
        if(o==0){
            read_fun();
        }else{
            write_fun();
        }

    }
    for(auto r:ans){
        cout<<r.first<<" "<<r.second<<"\n";
    }

    return 0;
}
