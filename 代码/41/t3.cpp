#include<iostream>
#include<vector>
#include<string>
#define MAX 5000005
using namespace std;

int n,q;
vector<vector<pair<int,int>>>process_queue;//first=index,second=length
vector<int>neicun(MAX,0);//初始长度不清楚，也一定会超时

vector<int>output;

// int find_len(int l){
//     int cnt=0,start=0;
//     for(int i=0;i<MAX;i++){
//         if(neicun[i]==0){
//             if(cnt==0) start=i;
//             cnt++;
//             if(cnt==l) return start;
//         }else{
//             cnt=0;
//         }
//     }
//     return -1;
// }


int find_len(int L){
    int bestLen = INT_MAX, bestStart = -1;
    int cnt = 0, start = 0;
    for (int i = 0; i <= MAX; i++) {       
        if (i < MAX && neicun[i] == 0) {
            if (cnt == 0) start = i;
            cnt++;
        } else {
            // 一段 0 结束（遇到 1 或到达末尾）
            if (cnt >= L && cnt < bestLen) {  // < 严格小于 → 等长保留最左
                bestLen = cnt;
                bestStart = start;
            }
            cnt = 0;
        }
    }
    return bestStart;
}


int new_fun(int one,int two){//进程号，长度
    int l=find_len(two);
    process_queue[one].push_back({l,two});
    for(int i=l;i<=two+l-1;i++){
        neicun[i]=1;//  1表示内存占用，2表示有消息
    }
    return l;
}

int fin_send_messge(int index,int length){
    for(int i=index;i<=index + length - 1;i++){
        if(neicun[i]!=2){
            neicun[i]=2;
            return i;
        }
    }
    return index;
}

int send_fun(int p){//进程号
    int pprocess_len=process_queue[p].size();//p进程下面有几个内存条（pair）
    int ans=0;
    for(int i=0;i<pprocess_len;i++){
        int index=process_queue[p][i].first;
        int length=process_queue[p][i].second;
        ans+=fin_send_messge(index,length);
    }
    return ans;
}

void del(int p,int idx){
    int st = process_queue[p][idx].first;
    int len = process_queue[p][idx].second;
    for(int k=st;k<=st+len-1;k++){
        neicun[k]=0;
    }
    for(int j=process_queue[p].size()-1;j>idx;j--){
        process_queue[p][j-1]=process_queue[p][j];
    }
    process_queue[p].pop_back();
}


// process_queue[p].erase(process_queue[p].begin()+idx);

int main(){

    ios::sync_with_stdio(false);
    cin.tie(nullptr);   

    cin>>n>>q;
    process_queue.resize(105);
    while(q>0){
        q--;
        string s;cin>>s;
        if(s=="new"){
            int one,two;cin>>one>>two;
            int e=new_fun(one-1,two);
            output.push_back(e);
        }
        if(s=="send"){
            int p;cin>>p;
            int e=send_fun(p-1);
            output.push_back(e);
        }
        if(s=="delete"){
            int p,i;
            cin>>p>>i;
            del(p-1,i-1);
        }
    }

    for(auto x:output){
        cout<<x<<"\n";
    }
    return 0;
}








