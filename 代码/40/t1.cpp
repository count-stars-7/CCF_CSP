#include<iostream>
#include<vector>
using namespace std;

    bool predict(vector<int> &s, vector<int> &t){
        int s_length=s.size();
        int t_length=t.size();
        if(s_length!=t_length)  return false ;//判断长度是否相等
        for(int i=0;i<s_length;i++){
            if(s[i]!=t[i])  return false;
        }
        return true;
    }

    bool yihuo(vector<int> &s, vector<int> &t, vector<long long> &a){
        int s_length=s.size();int t_length=t.size();
        int res_s=0,res_t=0;
        while(s_length){
            s_length--;
            res_s^=a[s[s_length]-1];
        }
        while(t_length){
            t_length--;
            res_t^=a[t[t_length]-1];
        }
        return res_s==res_t;
    }

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m;cin>>n>>m;
    vector<long long>a;
    while(n){
        int x;cin>>x;
        a.push_back(x);
        n--;
    }

    vector<vector<int>>s(m);    
    for(int i=0;i<m;i++){
        int length;cin>>length;
        for(int j=0;j<length;j++){
            int s_i;cin>>s_i;
            s[i].push_back(s_i);
        }
    }

    vector<vector<int>>t(m);
    for(int i=0;i<m;i++){
        int length;cin>>length;
        for(int j=0;j<length;j++){
            int t_i;cin>>t_i;
            t[i].push_back(t_i);
        }
    }

    for(int i=0;i<m;i++){
        auto &sx=s[i];auto &tx=t[i];
        if(predict(sx,tx)==yihuo(sx,tx,a))    cout<<"correct"<<"\n";
        else    cout<<"wrong"<<"\n";
    }
    return 0;
}