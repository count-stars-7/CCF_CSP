#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
int n,m;
 vector<pair<int,int>>tree;
vector<pair<int,int>>temp;
    int chuli(int t){
        vector<pair<int,int>>wei_tree;
        for(int i=0;i<n;i++){
            int l=temp[i].first;
            int r=0;
            for(auto x:temp){
                if(x.first<=i){
                    r+=x.second;
                }
            }
            wei_tree.push_back({i,abs(l-r)});
        }
        sort( wei_tree.begin(), wei_tree.end(),[](const pair<int,int>&a,const pair<int,int>&b){
            return a.second<b.second;
        });
        int index=wei_tree[0].first;
        bool flag=true;
        int x=t;
        while(1){
            x=temp[x].first;
            if(x==index){
                flag=true;
                break;
            }
            if(x==0)    break;
        }
        if(!flag)
        {

        }
        vector<pair<int,int>>gengxin_temp;
        for(int i=0;i<temp.size();i++){
            if(temp[i].first<index){

            }
        }
    }

int main(){
    cin>>n>>m;
    tree.resize(n);
    for(int i=0;i<n;i++){
        cin>>tree[i].second;//weight
    }
    tree[0].first=0;//root
    for(int i=0;i<n-1;i++){
        cin>>tree[i].first;//father
    }
    while(m--){
        int t;cin>>t;
        temp=tree;
        while(temp.size()!=1){
            cout<<chuli(t)<<" ";
    }
    cout<<"\n";

    }
    return 0;
}




