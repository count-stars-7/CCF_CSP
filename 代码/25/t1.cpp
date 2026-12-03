#include<iostream>
#include<set>

using namespace std;

int main(){
    int n,k;
    cin>>n>>k;
    set<int>g;
    int cnt=0;
    for(int i=0;i<k;i++){
        int x,y;cin>>x>>y;
        if(!g.count(y)&&y!=0)  cnt++;
        g.emplace(x);
    }
    cout<<cnt;
    return 0;
}