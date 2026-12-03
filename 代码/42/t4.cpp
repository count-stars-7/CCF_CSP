#include<iostream>
#include<vector>

// typedef long long ll;
// using ll = long long;

using namespace std;

vector<long long>old_gap;
vector<vector<int>>new_gap;

vector<long long>pre0;
// vector<long long>pre1;

long long n,q;

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);

    cin>>n>>q;
    old_gap.resize(n);new_gap.resize(q, vector<int>(2,0));
    pre0.resize(n);
    
    for(long long i=0;i<=n;i++){
        cin>>old_gap[i];

        int j=0;
        while(j<2){
            cin>>new_gap[i][j];
            j++;
        }

        if(i=0)     pre0[0]=old_gap[0];
        else    pre0[i]=old_gap[i+new_gap[i][0]-1]^pre0[i-1];

    }

    long long cnt=0;
    for(long long i=0;i<=n;i++){
        long long l=new_gap[i][0];long long r=new_gap[i][1];
        for(int k=l;k<=r;k++){
            if(pre0[k]==0){
                cnt++;

            }
        }
    }   


}







#include<iostream>
#include<vector>
using namespace std;
typedef long long ll;

bool check(int L, int R, vector<ll>&b)
{
    vector<ll> sub;
    for(int i=L; i<=R; i++)
        sub.push_back(b[i]);
    ll x = 0;
    for(int k=0; k<sub.size(); k++)
    {
        if((k+1)%2 == 1) // 子仓库编号1 2 3 ...
            x ^= sub[k];
    }
    return x == 0;//返回x == 0的true或false状态
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q;
    cin >> n >> q;
    vector<ll> b(n+1);
    for(int i=1; i<=n; i++) cin >> b[i];

    while(q--)
    {
        int L,R;
        cin >> L >> R;
        int cur = L;
        int ans = 0;
        while(cur <= R)
        {
            int findr = -1;
            for(int r=cur; r<=R; r++)
            {
                if(check(cur, r, b))
                {
                    findr = r;
                    break;
                }
            }
            if(findr == -1) break;
            ans ++;
            cur = findr + 1;
        }
        cout << ans << '\n';
    }
    return 0;
}






#include<iostream>
#include<vector>
using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q;
    cin >> n >> q;
    vector<ll> b(n+1);
    vector<ll> pre0(n+1,0);
    vector<ll> pre1(n+1,0);
    for(int i=1;i<=n;i++)
    {
        cin >> b[i];
        pre0[i]=pre0[i-1];
        pre1[i]=pre1[i-1];
        if(i%2==0) pre0[i]^=b[i];
        else pre1[i]^=b[i];
    }

    auto check = [&](int L,int R)->bool{
        if(L%2==1)
            return (pre1[R]^pre1[L-1])==0;
        else
            return (pre0[R]^pre0[L-1])==0;
    };

    while(q--)
    {
        int L,R;
        cin >> L >> R;
        int cur = L;
        int ans = 0;
        while(cur <= R)
        {
            int findr = -1;
            for(int r=cur;r<=R;r++)
            {
                if(check(cur,r))
                {
                    findr=r;
                    break;
                }
            }
            if(findr == -1) break;
            ans++;
            cur = findr + 1;
        }
        cout << ans << '\n';
    }
    return 0;
}
