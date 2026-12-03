#include <iostream>
#include <vector>
#include <set>
using namespace std;
typedef pair<int,int> pii;

int main(){
    int n,L,S;
    cin>>n>>L>>S;
    set<pii> tree;
    vector<pii> pts;
    for(int i=0;i<n;i++){
        int x,y;
        cin>>x>>y;
        tree.insert({x,y});
        pts.emplace_back(x,y);
    }
    vector<vector<int>> B(S+1,vector<int>(S+1));
    // 注意输入顺序：先读B[S]，最后读B[0]
    for(int i=S;i>=0;i--){
        for(int j=0;j<=S;j++){
            cin>>B[i][j];
        }
    }
    int ans=0;
    for(auto [x,y]:pts){
        if(x+S > L || y+S > L) continue;
        bool ok=true;
        for(int i=0;i<=S && ok;i++){
            for(int j=0;j<=S && ok;j++){
                int nx=x+i, ny=y+j;
                int real = tree.count({nx,ny}) ? 1 : 0;
                if(real != B[i][j]) ok=false;
            }
        }
        if(ok) ans++;
    }
    cout<<ans<<endl;
    return 0;
}
