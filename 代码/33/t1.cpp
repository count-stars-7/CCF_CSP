
#include<iostream>
using namespace std;
int main(){
    int n,m;
    cin>>n>>m;
    int cnt_x[105]={0};
    int cnt_y[105]={0};
    for(int i=1;i<=n;i++){
        int vis[105]={0};
        int l;
        cin>>l;
        for(int j=1;j<=l;j++){
            int w;
            cin>>w;
            cnt_y[w]++;
            vis[w]=1;
        }
        for(int k=1;k<=m;k++){
            if(vis[k]) cnt_x[k]++;
        }
    }
    for(int i=1;i<=m;i++){
        cout<<cnt_x[i]<<" "<<cnt_y[i]<<endl;
    }
    return 0;
}









// #include<iostream>
// #include<cmath>
// #include<string>
// using namespace std;

// bool    isprime(long long x){
//     if(x < 2) return false;
//     long long  x_sqrt=sqrt(x);
//     for(long long  i=2;i<=x_sqrt;i++){
//         if(x%i==0)
//             return false;
//     }
//     return true;
// }

// // bool    ishui(long long x){
// //     string s=to_string(x);
// //     long long len=s.size();
// //     for(long long i=0;i<len/2;i++){
// //         long long j=len-i-1;
// //         if(s[i]!=s[j])
// //             return false;
// //     }
// //     return true;
// // }

// bool ishui(long long x) {
//     long long tmp = x;
//     long long rev = 0;
//     while(tmp > 0) {
//         rev = rev * 10 + tmp % 10;
//         tmp /= 10;
//     }
//     return rev == x;
// }

// int main(){
//     long long a,b;
//     scanf("%lld %lld",&a,&b);
//     for(long long i=a;i<=b;i++){
//         if(i != 2 && i % 2 == 0)  continue;
//         else{
//             if(isprime(i)&&ishui(i)){
//                     printf("%lld\n",i);
//                     // string s=to_string(i);
//                     // i+=pow(10,s.size()/2);                 
//             }
//         }
//     }
//     return 0;
// }