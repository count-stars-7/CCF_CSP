// #include<iostream>
// #include<string>
// #include<vector>
// #include<unordered_map>
// using namespace std;

// int n,m,q;
// struct charter{
//     string name;
//     int nv,no,nn,ns;
//     vector<string> pos;
//     vector<string> source_class;
//     vector<string> source_name;
//     vector<string> rel_g;
//     vector<string> rel_u;
//     vector<string> rel;
//     charter(string name)
//         :name(name)
//     {}
// };

// vector<charter*>charter_list(n);//存每一个角色指针

// int main(){
//     cin>>n>>m>>q;

//     //读入操作
//     charter *p;
//     for(int i=0;i<n;i++){
//         string name;
//         p=new charter(name);
//         int nv,no,nn;
//         cin>>nv;p->nv=nv;
//         for(int j=1;j<=nv;j++){
//             string pos_j;cin>>pos_j;
//             p->pos.push_back(pos_j);
//         }
//         cin>>no;p->no=no;
//         for(int j=1;j<=no;j++){
//             string source_class_j;cin>>source_class_j;
//             p->source_class.push_back(source_class_j);
//         }  
//         cin>>nn;p->nn=nn;
//         for(int j=1;j<=nn;j++){
//             string source_name_j;cin>>source_name_j;
//             p->source_name.push_back(source_name_j);
//         }
//         // charter_list[i]=p;            
//     }

//     //读入关系
//     for(int i=1;i<=m;i++){
//         string name;cin>>name;
//         int ns;cin>>ns;        
//         for(auto chat:charter_list){
//             if(chat->name==name){
//                 chat->ns=ns;
//                 for(int j=1;j<=ns;j++){
//                     string x;cin>>x;
//                     string _n;
//                     if(x=="g"){
//                         cin>>_n;
//                         chat->rel_g.push_back(_n);
//                     }
//                     else{
//                         cin>>_n;
//                         chat->rel_g.push_back(_n);                        
//                     }
//                     chat->rel.push_back(_n);
//                 }               
//             }
//         } 
//     }

//     unordered_map<string,int>chat_x;
//     for(int i=0;i<m;i++){
//         string name=charter_list[i]->name;
//         chat_x.insert({name,i});
//     }

//     for(int i=1;i<=q;i++){
//         bool success=false;
//         string u_name;cin>>u_name;
//         int ng;cin>>ng;
//         vector<string>u_relg;
//         for(int j=1;j<=ng;j++){
//             string rel_g;cin>>rel_g;
//             u_relg.push_back(rel_g);
//         }
//         string fin_pos,fin_soclas,socnam;
//         cin>>fin_pos>>fin_soclas>>socnam;
//         for(auto chat:charter_list){
//             bool flag=false;//有无角色与这个用户关联
//             bool have_source_class=false;//有无这个操作类别
//             vector<int>index;
//             for(auto chat_rel:chat->rel){
//                 for(auto u_rel:u_relg){
//                     if(chat_rel==u_rel){
//                         flag=true;
//                         index.push_back(chat_x[u_rel]);//哪些角色与这个用户有关联
//                         break;
//                     }
//                 }
//                 // if(flag)    break;
//             }
//             if(flag){
//                 for(auto chat_index:index){
//                     charter* chat=charter_list[chat_index];//对关联的角色判断能否操作
//                     if(!chat->source_name.empty()){
//                         bool have_sourcename=false;
//                         for(auto source_name_x:chat->source_name){
//                             if(source_name_x==socnam){
//                                 have_sourcename=true;
//                                 break;
//                             }
//                         }
                        
//                         if(have_sourcename){
//                             if(chat->source_class[0]!="*"){
//                                 for(auto source_class_x:chat->source_class){
//                                     if(source_class_x==fin_soclas){
//                                         have_source_class=true;
//                                         break;                                        
//                                     }
//                                 }
//                             }
//                         }
//                         // else{
//                         //     cout<<0<<"\n";
//                         //     break;
//                         // }
//                     }
//                 }

//             }
//         }

//     }


// }


























































#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
#include<unordered_set>
using namespace std;

struct charter{
    string name;
    int nv,no,nn;
    vector<string> pos;
    vector<string> source_class;
    vector<string> source_name;
    charter(string name)
        :name(name)
    {}
};

// 新增：角色绑定结构体，对应m条角色关联，不改动charter
struct Bind{
    string role_name;
    unordered_set<string> user_set;
    unordered_set<string> group_set;
};

// 【新增权限判断函数，严格按题目4条】
bool checkPermit(const charter *r, string op, string cls, string resname)
{
    bool hasOp = false;
    bool hasStarOp = false;
    for(auto &s : r->pos){
        if(s == op) hasOp = true;
        if(s == "*") hasStarOp = true;
    }
    if(!hasOp && !hasStarOp) return false;

    bool hasCls = false;
    bool hasStarCls = false;
    for(auto &s : r->source_class){
        if(s == cls) hasCls = true;
        if(s == "*") hasStarCls = true;
    }
    if(!hasCls && !hasStarCls) return false;

    if(!r->source_name.empty()){
        bool hasName = false;
        for(auto &s : r->source_name){
            if(s == resname){
                hasName = true;
                break;
            }
        }
        if(!hasName) return false;
    }
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m,q;
    cin>>n>>m>>q;

    vector<charter*> charter_list; // 改成空vector，后面push，修复n未读就初始化的bug
    unordered_map<string, charter*> chat_x; // 名字映射角色指针，保留你原来chat_x思路

    //读入n个角色，和你原来逻辑几乎一样
    for(int i=0;i<n;i++){
        string name;
        cin>>name;
        charter *p=new charter(name);
        int nv,no,nn;
        cin>>nv;
        p->nv=nv;
        for(int j=1;j<=nv;j++){
            string pos_j;cin>>pos_j;
            p->pos.push_back(pos_j);
        }
        cin>>no;
        p->no=no;
        for(int j=1;j<=no;j++){
            string source_class_j;cin>>source_class_j;
            p->source_class.push_back(source_class_j);
        }
        cin>>nn;
        p->nn=nn;
        for(int j=1;j<=nn;j++){
            string source_name_j;cin>>source_name_j;
            p->source_name.push_back(source_name_j);
        }
        charter_list.push_back(p);
        chat_x[name] = p; // 存入映射表
    }

    //读m条角色关联，放到Bind数组，不再塞到charter里！修复重大理解错误
    vector<Bind> bindList(m);
    for(int i=0;i<m;i++){
        string rname;cin>>rname;
        int ns;cin>>ns;
        Bind &b = bindList[i];
        b.role_name = rname;
        for(int j=1;j<=ns;j++){
            string type,val;
            cin>>type>>val;
            if(type=="u"){
                b.user_set.insert(val);
            }else{
                b.group_set.insert(val);
            }
        }
    }

    //处理q次查询，保留你原来查询循环的大框架
    for(int i=1;i<=q;i++){
        bool ok = false;
        string u_name;cin>>u_name;
        int ng;cin>>ng;
        vector<string> u_relg;
        for(int j=1;j<=ng;j++){
            string rel_g;cin>>rel_g;
            u_relg.push_back(rel_g);
        }
        string fin_pos,fin_soclas,socnam;
        cin>>fin_pos>>fin_soclas>>socnam;

        //遍历所有绑定记录（替代你原来遍历charter的匹配逻辑，但是结构接近）
        for(auto &b : bindList)
        {
            bool hit = false;
            //匹配用户名
            if(b.user_set.count(u_name)){
                hit = true;
            }else{
                //匹配用户组
                for(auto &g : u_relg){
                    if(b.group_set.count(g)){
                        hit = true;
                        break;
                    }
                }
            }
            if(!hit) continue;
            //命中，拿到角色指针
            charter *role = chat_x[b.role_name];
            if(checkPermit(role, fin_pos, fin_soclas, socnam)){
                ok = true;
                break;
            }
        }
        cout << (ok ? 1 : 0) << '\n';
    }
    return 0;
}
