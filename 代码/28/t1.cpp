#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

int main(){
    int n;
    double rate;
    cin >> n >> rate;
    double ans = 0;
    for(int k = 0; k <= n; k++){
        double cash;
        cin >> cash;
        ans += cash * pow(1 + rate, -k);
    }
    printf("%.3lf", ans);
    return 0;
}
