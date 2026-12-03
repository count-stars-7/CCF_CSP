#include<iostream>
#include<vector>

using namespace std;
int main(){
    int n,a;
    cin>>n>>a;
    vector<vector<double>>num(n,vector<double>(2));
    int yuanwai=0;
    for(int i=0;i<n;i++){
        cin>>num[i][0]>>num[i][1];
        
        double r=num[i][0]*num[i][0]+num[i][1]*num[i][1];
        if(r>a*a)  yuanwai++;
    }
    double pai=4.0*(n-yuanwai)/n;//乘法不能用4，要用浮点数4.0
    printf("%.6lf",pai);
    return 0;
}