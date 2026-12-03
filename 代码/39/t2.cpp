#include<iostream>
#include<vector>
using namespace std;

const bool pat[5][9] = {
    {1,1,1,1,1,1,1,1,1},
    {1,0,0,1,0,0,1,0,1},
    {1,0,0,1,1,1,1,1,0},
    {1,0,0,0,0,1,1,0,0},
    {1,1,1,1,1,1,1,0,0}
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, L;
    cin >> n >> L;
    vector<vector<int>> a(n, vector<int>(n));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            cin >> a[i][j];
    
    vector<bool> ok(L, false);
    for(int x=0; x <= n-5; x++){
        for(int y=0; y <= n-9; y++){
            int max_black = -1;
            int min_white = L-1;
            bool valid = true;
            for(int r=0;r<5;r++){
                for(int c=0;c<9;c++){
                    int v = a[x+r][y+c];
                    if(pat[r][c]){
                        if(v < min_white) min_white = v;
                    }else{
                        if(v > max_black) max_black = v;
                    }
                }
            }
            int l = max_black + 1;
            int r = min_white;
            if(l > r) continue;
            for(int k=l;k<=r;k++) ok[k]=true;
        }
    }
    for(int k=0;k<L;k++){
        if(ok[k]) cout << k << '\n';
    }
    return 0;
}
