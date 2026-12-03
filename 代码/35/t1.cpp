#include<iostream>
#include<vector>
#include<string>

using namespace std;

int main(){
    int n;
    cin>>n;
    vector<pair<bool,int>>asii(128,{false,0});
    vector<string>s(n);
    for(int j=0;j<n;j++){
        int s_len=s[j].length();
        for(int i=0;i<s_len;i++){
            char c=s[j][i];
            asii[(int)c]={true,asii[(int)c].second++};
        }
        int num=0;
        if(asii[35].first)  num=max(num,asii[35].second);
    }
}
