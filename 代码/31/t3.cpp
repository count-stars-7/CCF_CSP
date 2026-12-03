#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

string line;
long long length;
vector<long long>x_v;

long long mod_f(long long x){
    return ((x%(1000000007)+1000000007)%1000000007);
}

long long work(long long target){
    vector<pair<long long,long long>> s;//(a,da)
    // stack<char>fuhao;
    // long long i=0;
    for(long long j = 0; j < length; ){
        if(j < length&&line[j]==' '){
            j++;continue;
        }

        if(line[j]=='+'||line[j]=='-'||line[j]=='*'){
            // fuhao.push(line[j]);
            // if(s.size()>=2){
                long long temp_second,temp_first;
                pair<long long,long long> r=s.back();s.pop_back();
                pair<long long,long long> l=s.back();s.pop_back();
                
                if(line[j]=='+'){
                    temp_first=mod_f(r.first)+mod_f(l.first);
                    temp_second=r.second+l.second;
                }
                else if(line[j]=='-'){
                    temp_first=mod_f(l.first)-mod_f(r.first);
                    temp_second=l.second-r.second;
                }
                else{
                    temp_first=mod_f(l.first)*mod_f(r.first);
                    temp_second=mod_f(l.first)*r.second+mod_f(r.first)*l.second;
                }
                // fuhao.pop();
                s.push_back({mod_f(temp_first),mod_f(temp_second)});
                j++;
            // }
            continue;
        }
        
        if(j < length &&line[j]=='x'){
            j++;long long v=0;
            while(line[j]!=' '){
                v=v*10+(line[j]-'0');
                j++;
            }
            if(v==target){
                s.push_back({mod_f(x_v[v]),1});
            }
            else    s.push_back({mod_f(x_v[v]),0});
            continue;
        }
        
        if(isdigit(line[j])|| line[j] == '-'){
            long long temp=0;
            int sign = 1;
            if(line[j]=='-'){
                sign=-1;j++;
            }
            while(line[j]!=' '){
                temp=temp*10+(line[j]-'0');
                j++;
            }
            temp*=sign;
            s.push_back({mod_f(temp),0});
            continue;
        }
        j++;
    }
    return s.back().second;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    cin.ignore();
    getline(cin, line);
    length=line.size();
    x_v.resize(n+1);
    for(int j=1;j<=m;j++){
        long long target;cin>>target;
        
        for(int i=1;i<=n;i++){
            cin>>x_v[i];
        }
        cout<<mod_f(work(target))<<"\n";
    }
    
    return 0;
}
