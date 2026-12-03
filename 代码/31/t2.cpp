// #include<iostream>
// #include<vector>
// #include<cmath>
// using namespace std;

// int main()
// {
//     int n,m;
//     scanf("%d%d",&n,&m);
//     vector<pair<int,double>>caozuo(n);
//     for(int i=0;i<n;i++){
//         int op;
//         double v;
//         scanf("%d %lf",&op,&v);
//         caozuo[i]={op,v};
//     }
//     for(int k=0;k<m;k++){
//         int i,j;
//         double x,y;
//         scanf("%d %d %lf %lf",&i,&j,&x,&y);
//         for(int s=i-1;s<j;s++){
//             double tx=x,ty=y;
//             int op=caozuo[s].first;
//             double arg=caozuo[s].second;
//             if(op==1){
//                 x=arg*tx;
//                 y=arg*ty;
//             }else{
//                 double c=cos(arg),si=sin(arg);
//                 x=tx*c - ty*si;
//                 y=tx*si + ty*c;
//             }
//         }
//         printf("%.10f %.10f\n",x,y);
//     }
//     return 0;
// }






#include<iostream>
#include<vector>
#include<cmath>
#include<cstdio>
using namespace std;

struct Mat{
    double a,b;
    double c,d;
    Mat(){a=1,b=0,c=0,d=1;}
    Mat(double a_,double b_,double c_,double d_):a(a_),b(b_),c(c_),d(d_){}
};

Mat mul(const Mat &A,const Mat &B){
    return Mat(
        A.a*B.a + A.b*B.c,
        A.a*B.b + A.b*B.d,
        A.c*B.a + A.d*B.c,
        A.c*B.b + A.d*B.d
    );
}

Mat inv(const Mat &M){
    double det = M.a*M.d - M.b*M.c;
    double invdet = 1.0/det;
    return Mat(
        M.d * invdet, -M.b * invdet,
        -M.c * invdet, M.a * invdet
    );
}

const int MAXN = 100005;
Mat pre[MAXN];

int main(){
    int n,m;
    scanf("%d%d",&n,&m);
    pre[0] = Mat();
    for(int i=1;i<=n;i++){
        int op;
        double v;
        scanf("%d%lf",&op,&v);
        Mat t;
        if(op == 1){
            t = Mat(v,0,0,v);
        }else{
            double c = cos(v);
            double s = sin(v);
            t = Mat(c,-s,s,c);
        }
        pre[i] = mul(t, pre[i-1]);
    }
    while(m--){
        int L,R;
        double x,y;
        scanf("%d%d%lf%lf",&L,&R,&x,&y);
        Mat M = mul(pre[R], inv(pre[L-1]));
        double nx = M.a * x + M.b * y;
        double ny = M.c * x + M.d * y;
        printf("%.10f %.10f\n",nx,ny);
    }
    return 0;
}
