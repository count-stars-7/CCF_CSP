#include<vector>
#include<iostream>
#include<cmath>
#include<algorithm>

using namespace std;

double pi=acos(-1);
int n;
vector<int>num(64,0);
vector<vector<double>>m(8,vector<double>(8));
vector<vector<int>>q(8,vector<int>(8));//量化
vector<vector<int>>m_final(8,vector<int>(8));

void tianru(){
    int cnt=0;
    for(int s=0;s<=14;s++){
        if(s%2==1){
            int i=(s<8)?0:s-8+1;
            int j=s-i;
            while(i < 8 && j >= 0){
                m[i][j]=num[cnt];cnt++;
                i++;j--;
            }
        }
        else{
            int i=(s<8)?s:8-1;
            int j=s-i;
            while(i>=0&&j<8){
                m[i][j]=num[cnt];cnt++;
                i--;j++;
            }
        }
    }
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            m_final[i][j]=(int)(m[i][j]);
        }
    } 
}

void lianghua(){
    tianru();
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            m[i][j]*=q[i][j];
            m_final[i][j]=(int)(m[i][j]);
        }
    }    
}

void yuxian(){
    lianghua();
    vector<vector<double>>m_temp=m;
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            //处理m[i][j]
            double wai_ans=0;
            for(int u=0;u<8;u++){
                double nei_ans=0;
                for(int v=0;v<8;v++){
                    double au=(u!=0)?1:sqrt(0.5);
                    double av=(v!=0)?1:sqrt(0.5);
                    nei_ans+=au*av*m_temp[u][v]*cos(pi/8.0*(i+0.5)*u)*cos(pi/8.0*(j+0.5)*v);
                }
                wai_ans+=(0.25*nei_ans);
            }
            m[i][j]=wai_ans;
        }
    }    
}


void quzheng(){
    yuxian();
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            m[i][j]+=128;
            m[i][j]=max(0.0,m[i][j]);
            m[i][j]=min(255.0,m[i][j]);
            m_final[i][j]=(int)round(m[i][j]);
        }
    }  
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            cin>>q[i][j];
        }
    }
    cin>>n;
    int flag;cin>>flag;
    
    for(int i=0;i<n;i++)    cin>>num[i];

    if(flag==0) tianru();
    else if(flag==1)    lianghua();
    else    quzheng();

    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            cout<<m_final[i][j]<<" ";
        }
        cout<<"\n";
    }
    return 0;
}
