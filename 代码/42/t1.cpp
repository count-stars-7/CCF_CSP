#include<iostream>
#include<vector>
#include<string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    vector<int> round1(n), round2(n);
    string s;
    for(int i=0;i<n;i++){
        cin>>s;
        int pos = s.find('.');
        int a = stoi(s.substr(0, pos));
        int b = s[pos+1] - '0';

        // 四舍五入
        if(b <=4){
            round1[i] = a;
        }else{
            round1[i] = a+1;
        }

        // 银行家
        if(b !=5){
            round2[i] = round1[i];
        }else{
            if(a % 2 ==0){
                round2[i] = a;
            }else{
                round2[i] = a+1;
            }
        }
    }
    for(int i=0;i<n;i++) cout<<round1[i]<<" ";
    cout<<"\n";
    for(int i=0;i<n;i++) cout<<round2[i]<<" ";
    return 0;
}
