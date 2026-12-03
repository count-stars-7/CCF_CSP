#include <iostream>
#include<algorithm>
#include<cmath>
#include<vector>

using namespace std;

int main(){
    int n;
    cin >> n ;
    vector<double>num(n);
    double toal=0;
    for(int i=0;i<n;i++){
        double x;cin>>x;
        num[i]=x;
        toal+=x;
    }
    toal/=1.0*n;
    
    double fangcha=0;
    for(int i=0;i<n;i++){
        fangcha+=(num[i]-toal)*(num[i]-toal);
    }
    fangcha/=1.0*n;
    fangcha=sqrt(fangcha);
    for(int i=0;i<n;i++){
        double ans=(num[i]-toal)/fangcha;
        printf("%.16lf",ans);
        cout<<"\n";
    }    
    return 0;

}