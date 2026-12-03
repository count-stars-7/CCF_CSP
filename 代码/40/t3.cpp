// // // #include <iostream>
// // // #include <vector>
// // // using namespace std;


// // // void xuanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x){//传入具体的第x个操作
// // //     int wl=caozuo_x[1];int wr=caozuo_x[1]+caozuo_x[3]-1;
// // //     int hl=caozuo_x[2];int hr=caozuo_x[2]+caozuo_x[3]-1;
// // //     int d=caozuo_x[4];int r=caozuo_x[5];
// // //     int r_back=(360-(r*d))/90;

// // //     vector<vector<char>>img_little(caozuo_x[3],vector<char>(caozuo_x[3]));
// // //     for(int i=wl,i_lit=0;i<=wr;i++,i_lit++){
// // //         for(int j=hl,j_lit=0;j<=hr;j++,j_lit++){
// // //             img_little[i_lit][j_lit]=img[i][j];
// // //         }
// // //     } //复制小图

// // //     vector<vector<char>> img_lit_temp(img_little);//存旧状态
// // //     for(int k=0;k<r_back;k++){
// // //         for(int i=0;i<caozuo_x[3];i++){
// // //             for(int j=0;j<caozuo_x[3];j++){
// // //                 img_little[j][caozuo_x[3]-1-i]=img_lit_temp[i][j];
// // //             }
// // //         }
// // //         img_lit_temp=img_little;
// // //     }
// // //     for(int i=wl,i_lit=0;i<=wr;i++,i_lit++){
// // //         for(int j=hl,j_lit=0;j<=hr;j++,j_lit++){
// // //             img[i][j]=img_little[i_lit][j_lit];
// // //         }
// // //     }//小图覆盖大图上的一块区域
// // // }

// // // // void fanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x){
// // // //     int lenght=caozuo_x[2]-caozuo_x[1]+1;
// // // //     int wl=caozuo_x[1];int wr=caozuo_x[2];
// // // //     int hl=caozuo_x[3];int hr=caozuo_x[4];
// // // //     int oi=caozuo_x[5];

// // // //     vector<vector<char>>img_little(lenght,vector<char>(lenght));
// // // //     for(int i=wl,i_lit=0;i<=lenght+wl-1;i++,i_lit++){
// // // //         for(int j=hl,j_lit=0;j<=lenght+hl-1;j++,j_lit++){
// // // //             img_little[i_lit][j_lit]=img[i][j];
// // // //         }
// // // //     }//复制小
// // // //     vector<vector<char>> img_lit_temp(img_little);//存旧状态
// // // //     if(oi==1){//上下翻转
// // // //         for(int i=0;i<caozuo_x[2];i++){
// // // //             for(int j=0;j<caozuo_x[4];j++){
// // // //                 img_little[i][lenght-j+1]=img_lit_temp[i][j];
// // // //             }
// // // //         } 
// // // //     }
// // // //     if(oi==-1){//左右翻转
// // // //         for(int i=0;i<caozuo_x[2];i++){
// // // //             for(int j=0;j<caozuo_x[4];j++){
// // // //                 img_little[lenght-i+1][j]=img_lit_temp[i][j];
// // // //             }
// // // //         }
// // // //     }
// // // //     for(int i=wl,i_lit=0;i<=wr;i++,i_lit++){
// // // //         for(int j=hl,j_lit=0;j<=hr;j++,j_lit++){
// // // //             img[i][j]=img_little[i_lit][j_lit];
// // // //         }
// // // //     }
// // // // }

// // // void fanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x){
// // //     int ui = caozuo_x[1];
// // //     int di = caozuo_x[2];
// // //     int li = caozuo_x[3];
// // //     int ri = caozuo_x[4];
// // //     int oi = caozuo_x[5];

// // //     // 转成0下标
// // //     int wl = ui - 1;
// // //     int wr = di - 1;
// // //     int hl = li - 1;
// // //     int hr = ri - 1;
// // //     int H = di - ui + 1; // 子块行数
// // //     int W = ri - li + 1; // 子块列数

// // //     vector<vector<char>> img_little(H, vector<char>(W));
// // //     // 抠矩形子块
// // //     for(int i = wl, ix = 0; i <= wr; i++, ix++){
// // //         for(int j = hl, iy = 0; j <= hr; j++, iy++){
// // //             img_little[ix][iy] = img[i][j];
// // //         }
// // //     }
// // //     vector<vector<char>> temp = img_little;

// // //     if(oi == 1){ // 上下翻转：行颠倒
// // //         for(int x = 0; x < H; x++){
// // //             for(int y = 0; y < W; y++){
// // //                 img_little[x][y] = temp[H-1 - x][y];
// // //             }
// // //         }
// // //     }
// // //     if(oi == -1){ // 左右翻转：列颠倒
// // //         for(int x = 0; x < H; x++){
// // //             for(int y = 0; y < W; y++){
// // //                 img_little[x][y] = temp[x][W-1 - y];
// // //             }
// // //         }
// // //     }
// // //     // 回填
// // //     for(int i = wl, ix = 0; i <= wr; i++, ix++){
// // //         for(int j = hl, iy = 0; j <= hr; j++, iy++){
// // //             img[i][j] = img_little[ix][iy];
// // //         }
// // //     }
// // // }



// // #include <iostream>
// // #include <vector>
// // using namespace std;
// // void xuanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x){
// //     int L = caozuo_x[3];
// //     int wl = caozuo_x[1] - 1;
// //     int wr = wl + L - 1;
// //     int hl = caozuo_x[2] - 1;
// //     int hr = hl + L - 1;
// //     int d=caozuo_x[4];
// //     int r=caozuo_x[5];
// //     int r_back=(360-(r*d))/90;

// //     vector<vector<char>>img_little(L,vector<char>(L));
// //     for(int i=wl,i_lit=0;i<=wr;i++,i_lit++){
// //         for(int j=hl,j_lit=0;j<=hr;j++,j_lit++){
// //             img_little[i_lit][j_lit]=img[i][j];
// //         }
// //     }
// //     vector<vector<char>> img_lit_temp(img_little);
// //     for(int k=0;k<r_back;k++){
// //         for(int i=0;i<L;i++){
// //             for(int j=0;j<L;j++){
// //                 img_little[j][L-1-i]=img_lit_temp[i][j];
// //             }
// //         }
// //         img_lit_temp=img_little;
// //     }
// //     for(int i=wl,i_lit=0;i<=wr;i++,i_lit++){
// //         for(int j=hl,j_lit=0;j<=hr;j++,j_lit++){
// //             img[i][j]=img_little[i_lit][j_lit];
// //         }
// //     }
// // }

// // void fanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x){
// //     int ui = caozuo_x[1];
// //     int di = caozuo_x[2];
// //     int li = caozuo_x[3];
// //     int ri = caozuo_x[4];
// //     int oi = caozuo_x[5];
// //     int wl = ui - 1;
// //     int wr = di - 1;
// //     int hl = li - 1;
// //     int hr = ri - 1;
// //     int H = di - ui + 1;
// //     int W = ri - li + 1;

// //     vector<vector<char>> img_little(H, vector<char>(W));
// //     for(int i = wl, ix = 0; i <= wr; i++, ix++){
// //         for(int j = hl, iy = 0; j <= hr; j++, iy++){
// //             img_little[ix][iy] = img[i][j];
// //         }
// //     }
// //     vector<vector<char>> temp = img_little;
// //     if(oi == 1){
// //         for(int x = 0; x < H; x++){
// //             for(int y = 0; y < W; y++){
// //                 img_little[x][y] = temp[H-1 - x][y];
// //             }
// //         }
// //     }
// //     if(oi == -1){
// //         for(int x = 0; x < H; x++){
// //             for(int y = 0; y < W; y++){
// //                 img_little[x][y] = temp[x][W-1 - y];
// //             }
// //         }
// //     }
// //     for(int i = wl, ix = 0; i <= wr; i++, ix++){
// //         for(int j = hl, iy = 0; j <= hr; j++, iy++){
// //             img[i][j] = img_little[ix][iy];
// //         }
// //     }
// // }


// // int main(){
// //     ios::sync_with_stdio(false);
// //     cin.tie(nullptr);   
    
// //     //input===========
// //     int z;cin>>z;
// //     vector<vector<char>>img(z,vector<char>(z));
// //     for(int i=0;i<z;i++){
// //         for(int j=0;j<z;j++){
// //             cin>>img[i][j];
// //         }
// //     }
// //     int k;cin>>k;
// //     int num;cin>>num;//把操作数单独读出来
// //     vector<vector<int>>caozuo(num,vector<int>(6));
// //     for(int i=0;i<num;i++){
// //         cin >> caozuo[i][0] >> caozuo[i][1] >> caozuo[i][2] >> caozuo[i][3] >> caozuo[i][4] >> caozuo[i][5];
// //     }
// //     for(int i=num-1;i>=0;i--){
// //         if(caozuo[i][0]==1) xuanzhuan(img,caozuo[i]);
// //         else    fanzhuan(img,caozuo[i]);
        
// //     }
// //     vector<vector<char>>img_finall;
// //     for(int i=0;i<img.size();i++){
// //         for(int j=0;j<img[i].size();j++){
// //             if(img[i][j]!='?')
// //                 cout<<img[i][j];            
// //         }
// //         cout<<"\n";
// //     }
// //     return 0;
// // }




// #include <iostream>
// #include <vector>
// #include <string>
// using namespace std;

// void rotate_sub(vector<vector<char>>& mat, int sx, int sy, int L, int deg)
// {
//     vector<vector<char>> tmp(L, vector<char>(L));
//     for(int i=0;i<L;i++)
//         for(int j=0;j<L;j++)
//             tmp[i][j] = mat[sx+i][sy+j];
//     vector<vector<char>> res(L, vector<char>(L));
//     if(deg == 90)
//     {
//         for(int i=0;i<L;i++)
//             for(int j=0;j<L;j++)
//                 res[j][L-1-i] = tmp[i][j];
//     }
//     else if(deg == 180)
//     {
//         for(int i=0;i<L;i++)
//             for(int j=0;j<L;j++)
//                 res[L-1-i][L-1-j] = tmp[i][j];
//     }
//     else if(deg == 270)
//     {
//         for(int i=0;i<L;i++)
//             for(int j=0;j<L;j++)
//                 res[L-1-j][i] = tmp[i][j];
//     }
//     for(int i=0;i<L;i++)
//         for(int j=0;j<L;j++)
//             mat[sx+i][sy+j] = res[i][j];
// }

// void rotate_all_cw90(vector<vector<char>>& mat, int Z)
// {
//     vector<vector<char>> tmp = mat;
//     for(int i=0;i<Z;i++)
//         for(int j=0;j<Z;j++)
//             mat[j][Z-1-i] = tmp[i][j];
// }

// void xuanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x, int Z){
//     int u = caozuo_x[1];
//     int v = caozuo_x[2];
//     int L = caozuo_x[3];
//     int d = caozuo_x[4];
//     int r = caozuo_x[5];
//     int sx = u - 1;
//     int sy = v - 1;
//     for(int t=0; t<r; t++){
//         rotate_all_cw90(img, Z);
//     }
//     int rev_d;
//     if(d == 90) rev_d = 270;
//     else if(d == 180) rev_d = 180;
//     else rev_d = 90;
//     rotate_sub(img, sx, sy, L, rev_d);
// }

// void fanzhuan(vector<vector<char>>&img,vector<int>&caozuo_x){
//     int ui = caozuo_x[1];
//     int di = caozuo_x[2];
//     int li = caozuo_x[3];
//     int ri = caozuo_x[4];
//     int oi = caozuo_x[5];
//     int wl = ui - 1;
//     int wr = di - 1;
//     int hl = li - 1;
//     int hr = ri - 1;
//     int H = di - ui + 1;
//     int W = ri - li + 1;
//     vector<vector<char>> img_little(H, vector<char>(W));
//     for(int i = wl, ix = 0; i <= wr; i++, ix++){
//         for(int j = hl, iy = 0; j <= hr; j++, iy++){
//             img_little[ix][iy] = img[i][j];
//         }
//     }
//     vector<vector<char>> temp = img_little;
//     if(oi == 1){
//         for(int x = 0; x < H; x++){
//             for(int y = 0; y < W; y++){
//                 img_little[x][y] = temp[H-1 - x][y];
//             }
//         }
//     }
//     if(oi == -1){
//         for(int x = 0; x < H; x++){
//             for(int y = 0; y < W; y++){
//                 img_little[x][y] = temp[x][W-1 - y];
//             }
//         }
//     }
//     for(int i = wl, ix = 0; i <= wr; i++, ix++){
//         for(int j = hl, iy = 0; j <= hr; j++, iy++){
//             img[i][j] = img_little[ix][iy];
//         }
//     }
// }

// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int Z;
//     cin>>Z;
//     vector<vector<char>>img(Z,vector<char>(Z));
//     string s;
//     for(int i=0;i<Z;i++){
//         cin >> s;
//         for(int j=0;j<Z;j++){
//             img[i][j] = s[j];
//         }
//     }
//     int t;
//     cin >> t;
//     vector<vector<int>> caozuo(t, vector<int>(6));
//     for(int i=0;i<t;i++){
//         cin >> caozuo[i][0] >> caozuo[i][1] >> caozuo[i][2] >> caozuo[i][3] >> caozuo[i][4] >> caozuo[i][5];
//     }
//     for(int i = t-1; i >= 0; i--){
//         if(caozuo[i][0]==1)
//             xuanzhuan(img,caozuo[i], Z);
//         else
//             fanzhuan(img,caozuo[i]);
//     }
//     for(int i=0;i<img.size();i++){
//         for(int j=0;j<img[i].size();j++){
//             if(img[i][j]!='?')
//                 cout<<img[i][j];
//         }
//         cout<<"\n";
//     }
//     return 0;
// }

