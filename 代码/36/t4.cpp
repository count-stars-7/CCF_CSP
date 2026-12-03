// #include<iostream>
// #include<vector>
// #include<queue>

// using namespace std;

// long long read(){
//     long long x=0;
//     int f=1;
//     char ch=getchar();
//     while(ch<'0'||ch>'9'){
//         if(ch=='-')    f=-1;
//         ch=getchar();
//     }
//     while(ch>='0'&&ch<='9'){
//         x=x*10+(ch-'0');
//         ch=getchar();
//     }
//     return x*f;
// }

// long long n;
// vector<long long>a;vector<long long>k;

// int main(){
//     n=read();
//     a.resize(n);k.resize(n);
//     for(long long i=0;i<n;i++)  a[i]=read();
//     for(long long i=0;i<n;i++)  k[i]=read();

//     queue<long long>q;
//     vector<int>dis(n);
//     for(long long i=0;i<n;i++)  dis[i]=-1;

//     q.push(0);dis[0]=0;
//     while(!q.empty()){
//         long long now=q.front();
//         long long l=now+1;
//         long long r=min(n,now+k[now]);
//         q.pop();   
//         for(long long i=l;i<=r;i++){
//             if(i==n){
//                 cout<<dis[now]+1;return 0;
//             }
//             int w=i-a[i];
//             if(dis[w]==-1){
//                 dis[w]=dis[now]+1;
//                 q.push(w);
//             }
//         }
//     }
//     cout << -1 << endl;
//     return 0;
// }









#include<iostream>
#include<vector>
#include<queue>

using namespace std;

long long read(){
    long long x=0;
    int f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-')    f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+(ch-'0');
        ch=getchar();
    }
    return x*f;
}

long long find(long long x){
    if(fa[x]!=x){
        fa[x]=find(fa[x]);
    }
    return fa[x];
}

long long n;
vector<long long>a;vector<long long>k;
vector<long long>fa;//从 x 出发，第一个还没有被处理的位置

int main(){
    n=read();
    a.resize(n);k.resize(n);
    fa.resize(n);
    for(long long i=0;i<n;i++)  a[i]=read();
    for(long long i=0;i<n;i++)  k[i]=read();
    for(long long i=0;i<n;i++)  fa[i]=i;

    queue<long long>q;
    vector<int>dis(n);
    for(long long i=0;i<n;i++)  dis[i]=-1;

    q.push(0);dis[0]=0;
    while(!q.empty()){
        long long now=q.front();
        long long l=now+1;
        long long r=min(n,now+k[now]);
        q.pop();  

        if(r==n){
            cout<<dis[now]+1;return 0;
        }        
        int v=find(l);
        while(v<=r){
            fa[v]=find(v+1);
            int w=v-a[v];
            if(dis[w]==-1){
                dis[w]=dis[now]+1;
                q.push(w);
            }
            v=find(v+1);
        }
    }
    cout << -1 << endl;
    return 0;
}



