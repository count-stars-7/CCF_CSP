#include<iostream>
#include<vector>
using namespace std;

int main()
{
    int n,m;
    cin>>n>>m;int dx=0,dy=0;
    for(int i=0;i<n;i++){
        int x,y;
        cin>>x>>y;
        dx+=x;dy+=y;
    }
    for(int i=0;i<m;i++){
        int x,y;
        cin>>x>>y;
        cout<<x+dx<<" "<<y+dy<<"\n";
    }
    return 0;
}