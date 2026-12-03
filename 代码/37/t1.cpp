#include<iostream>

using namespace std;

long long b,c,l,r;
long long f(long long x){
    return x*x+b*x+c;
}
int main(){
    cin>>b>>c>>l>>r;
    long long res=0;
    if(l%2==0){
        for(int i=l;i<=r;i+=2){
            res+=f(i);
        }        
    }
    else{
        for(int i=l+1;i<=r;i+=2){
            res+=f(i);
        }       
    }

    cout<<(long long)2*res;
    return 0;
}