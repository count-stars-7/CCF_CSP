#include<iostream>
#include<vector>
#include<unordered_set>
#include<unordered_map>
#include<cctype>
#include<cmath>
using namespace std;

int n;int n_temp;
vector<string>wuzhi_list;
unordered_map<string,unordered_map<string,int>>wuzhi_yuansu;//物质s，s的元素列表和值（pair）
unordered_set<string>all_yuansu_list;//全局元素列表

void chuli(string s){
    unordered_set<string>yuansu_list;//字符串s元素的列表
    int p=0;int len=s.size();
    string temp_s="";string temp_int="";
    for(int i=0;i<len;i++){
        if(isalpha(s[i]))
        {
            temp_s+=s[i];
            continue;
        }
        if(isdigit(s[i])){
            temp_int+=s[i];
            if(!isdigit(s[i+1])&&i+1<len){
                yuansu_list.insert(temp_s);
                all_yuansu_list.insert(temp_s);
                wuzhi_yuansu[s][temp_s]+=(stoi(temp_int));
                temp_s="";temp_int="";             
            }
        }
    }
}

int yuansu_cnt=all_yuansu_list.size();
vector<vector<int>>fangzhen(yuansu_cnt,vector<int>(n_temp));
void qiu_fangzheng(){
    vector<string>all_yuansu_list_vc(all_yuansu_list.begin(),all_yuansu_list.end());
    for(int j=0;j<yuansu_cnt;j++){//元素
        for(int i=0;i<n_temp;i++){//物质
            string wuzhi=wuzhi_list[i];
            fangzhen[j][i]=wuzhi_yuansu[wuzhi][all_yuansu_list_vc[j]];
        }
    }
}


// bool gaosi(vector<vector<int>>fangzhen){
//     while(1){
//         vector<vector<int>>fangzhen_current=fangzhen;
//         int fangzhen_llen=fangzhen_current.size();
//         int fangzhen_rlen=fangzhen[0].size();
//         bool flag=false;//第j列有一个不为0默认false
//         int index=0;//第index行非0
//             for(int i=0;i<fangzhen_llen;i++){
//                 if(fangzhen[i][0]!=0){
//                 flag=true;
//                 index=i;
//                 }
//                 if(flag){
//                    for(int p=0;p<fangzhen_llen;p++){
//                         for(int q=0;q<fangzhen_rlen;q++){
//                             if(p==0)
//                                 fangzhen_current[0][q]=fangzhen[index][q];
//                             if(p==index)
//                                 fangzhen_current[index][q]=fangzhen[0][q];
//                             fangzhen_current[p][q]=fangzhen[p][q];
//                         }
//                     }
//                     break;
//                 }
//             }
//             if(!flag){//第一列全0
//                 for(int s=0;s<fangzhen_llen;s++){
//                     for(int k=0;k<fangzhen_rlen;k++){
//                         fangzhen_current[s][k]=fangzhen[s][k+1];
//                     }
//                 }

//             }
//         }
//     }                


// 返回true：存在非零解；false：只有零解
bool gaosi(vector<vector<double>> fangzhen)
{
    const double eps = 1e-8;
    int n = fangzhen.size();
    if(n == 0)
    {
        return true;
    }
    int m = fangzhen[0].size();
    int rank = 0;

    // c：当前处理的列（主元列），r是当前主元行
    for(int c = 0; c < m && rank < n; c++)
    {
        // 在[rank, n-1]行找本列第一个非0行
        int index = -1;
        for(int i = rank; i < n; i++)
        {
            if(fabs(fangzhen[i][c]) > eps)
            {
                index = i;
                break;
            }
        }
        if(index == -1)
        {
            // 剩下行这一列全是0，跳过这一列
            continue;
        }
        // 交换主元行到rank行
        swap(fangzhen[rank], fangzhen[index]);

        // 归一化：主元变成1
        double div = fangzhen[rank][c];
        for(int j = c; j < m; j++)
        {
            fangzhen[rank][j] = fangzhen[rank][j] / div;
        }

        // 消去下面所有行的这一列
        for(int i = rank + 1; i < n; i++)
        {
            double factor = fangzhen[i][c];
            for(int j = c; j < m; j++)
            {
                fangzhen[i][j] = fangzhen[i][j] - factor * fangzhen[rank][j];
            }
        }
        rank++;
    }
    // 齐次方程有非零解条件：秩 < 未知数个数（列数m）
    if(rank < m)
    {
        return true;
    }
    else
    {
        return false;
    }
}




int main(){
    cin>>n;
    for(int i=0;i<n;i++){
        string s;cin>>s;
        cin>>n_temp;
        wuzhi_list.push_back(s);
        chuli(s);
    }

}





