#include<iostream>
#include<string>

using namespace std;

int main(){
    int n,k;
    cin>>n>>k;
    for(int i=0;i<k;i++){
        int x,y;cin>>x>>y;
        string s;cin>>s;
        int s_length=s.length();
        for(int j=0;j<s_length;j++){
            if(s[j]=='f'){
                if(y+1<=n)  y=y+1; 
            }
            if(s[j]=='b'){
                if(y-1>=1)  y=y-1;
            }
            if(s[j]=='l'){
                if(x-1>=1)  x=x-1;
            }
            if(s[j]=='r'){
                if(x+1<=n)  x=x+1;
            }
        }
        cout<<x<<" "<<y<<"\n";
    }
    return 0;
}