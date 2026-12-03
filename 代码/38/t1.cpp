#include<iostream>
#include<vector>
using namespace std;
int main(){
    int k;cin>>k;
    vector<vector<int>>a(k,vector<int>(3));
    int i=0;
    while(i < k){
        cin>>a[i][0]>>a[i][1]>>a[i][2];
        int z=100*(a[i][2]-a[i][0])/a[i][1];
        double z_l=z/10+1;
        double z_r=z%10+1;
        cout<<z_l<<" "<<z_r<<"\n";
        i++;
    }
    return 0;
}
