

#include <iostream>
#include <algorithm>
using namespace std;
int main()
{
    int n,a,b;
    cin>>n>>a>>b;
    long long ans=0;
    for(int i=1;i<=n;i++)
    {
        int x1,y1,x2,y2;
        cin>>x1>>y1>>x2>>y2;
        int lx=max(x1,0);
        int ly=max(y1,0);
        int rx=min(x2,a);
        int ry=min(y2,b);
        if(rx>lx && ry>ly)
        {
            ans += 1LL*(rx-lx)*(ry-ly);
        }
    }
    cout<<ans<<endl;
    return 0;
}
