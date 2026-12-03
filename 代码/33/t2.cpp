#include <iostream>
#include <unordered_set>
#include <string>
// #include <cctype>
using namespace std;

string tolower_str(string s)
{
    for(int i=0;i<s.size();i++)
    {
        s[i] = tolower(s[i]);
    }
    return s;
}

int main()
{
    int n,m;
    cin >> n >> m;
    unordered_set<string> A,B;
    string word;
    for(int i=0;i<n;i++)
    {
        cin >> word;
        A.insert(tolower_str(word));
    }
    for(int i=0;i<m;i++)
    {
        cin >> word;
        B.insert(tolower_str(word));
    }
    int jiaoji = 0;
    for(auto &s : A)
    {
        if(B.count(s)) jiaoji++;
    }
    int bingji = A.size() + B.size() - jiaoji;
    cout << jiaoji << '\n';
    cout << bingji << '\n';
    return 0;
}
