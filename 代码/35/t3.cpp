#include<iostream>
#include<vector>
#include<string>

using namespace std;

vector<vector<int>> pos;
string erase_all_space(string s)
{
    string t;
    for(auto c : s)
    {
        if(c != ' ')
            t += c;
    }
    return t;
}

void pos_fun(string &line){
    string s = erase_all_space(line);
    size_t p1 = line.find('-');
    size_t p2 = line.find(',', p1+1);
    size_t p3 = line.find('+', p2+1);
    size_t p4 = line.find(',', p3+1);
    size_t p_at = line.find("@@", p4+1);

    string sNN = line.substr(p1+1, p2 - p1 - 1);
    string sMM = line.substr(p2+1, p3 - p2 - 1);
    string snn = line.substr(p3+1, p4 - p3 - 1);
    string smm = line.substr(p4+1, p_at - p4 - 1);

    int NN = stoi(sNN);
    int MM = stoi(sMM);
    int nn = stoi(snn);
    int mm = stoi(smm);

    pos.push_back({NN, MM, nn, mm});
}

int main(){
    int n;cin>>n;cin.ignore();
    bool flag=true;
    vector<string>txt;//输入的内容 
    string line;
    int k=-1;//记录操作数量
    vector<vector<string>>pos_i(10000);//第i个操作的内容

    while(getline(cin,line)){
        if(n>0){
            txt.push_back(line);n--;
        } 
        if(line[0]=='@'){
            pos_fun(line);
            k++;
        }
        if(k!=-1)   pos_i[k].push_back(line);
        line="";
    }
    pos_i.resize(k);
    vector<string>txt_yuanwen;
    if(k==-1)    flag=false;
    else{
        int M_cnt=0,m_cnt=0;
        int i=0;
        for(i=0;i<k;i++){
            if(pos_i[i][0]=="-"||pos_i[i][0]==" "){
                txt_yuanwen.push_back(pos_i[i][1]);
                M_cnt++;
            }
            else    m_cnt++;
        }
        if(M_cnt!=pos[i][1])    flag=false;  
        if(m_cnt!=pos[i][3])    flag=false;




    }
    


    

}





// #include <vector>
// #include <string>
// #include <sstream>
// #include<iostream>
// #include <regex>
// using namespace std;

// struct PatchBlock {
//     int NN, MM, nn, mm;
//     vector<string> lines;
//     int original_start_line;
// };

// bool parseHeader(const string& header, int& NN, int& MM, int& nn, int& mm) {
//     regex header_regex(R"(@@\s*-(\d+),(\d+)\s*\+(\d+),(\d+)\s*@@.*)");
//     smatch matches;
//     if (regex_match(header, matches, header_regex)) {
//         NN = stoi(matches[1].str());
//         MM = stoi(matches[2].str());
//         nn = stoi(matches[3].str());
//         mm = stoi(matches[4].str());
//         return true;
//     }
//     return false;
// }

// int main() {
//     int n;
//     cin >> n;
//     cin.ignore();
//     vector<string> original_file(n);
//     for (int i = 0; i < n; i++) {
//         getline(cin, original_file[i]);
//     }

//     vector<string> patch_lines;
//     string line;
//     while (getline(cin, line)) {
//         patch_lines.push_back(line);
//     }

//     vector<string> filtered_patch;
//     for (const string& patch_line : patch_lines) {
//         if (patch_line.empty() || patch_line[0] != '#') {
//             filtered_patch.push_back(patch_line);
//         }
//     }

//     vector<PatchBlock> blocks;
//     vector<int> block_starts;
//     for (int i = 0; i < filtered_patch.size(); i++) {
//         if (!filtered_patch[i].empty() && filtered_patch[i][0] == '@') {
//             block_starts.push_back(i);
//         }
//     }
//     if (block_starts.empty()) {
//         cout << "Patch is damaged." << endl;
//         return 0;
//     }

//     for (int i = 0; i < block_starts.size(); i++) {
//         int start = block_starts[i];
//         int end = (i + 1 < block_starts.size()) ? block_starts[i + 1] : filtered_patch.size();
//         PatchBlock block;
//         if (!parseHeader(filtered_patch[start], block.NN, block.MM, block.nn, block.mm)) {
//             cout << "Patch is damaged." << endl;
//             return 0;
//         }

//         if (i > 0) {
//             int prev_end = blocks[i-1].NN + blocks[i-1].MM;
//             if (block.NN < prev_end) {
//                 cout << "Patch is damaged." << endl;
//                 return 0;
//             }
//         }

//         for (int j = start + 1; j < end; j++) {
//             if (filtered_patch[j].empty() || (filtered_patch[j][0] != '-' && filtered_patch[j][0] != '+' && filtered_patch[j][0] != ' ')) {
//                 cout << "Patch is damaged." << endl;
//                 return 0;
//             }
//             block.lines.push_back(filtered_patch[j]);
//         }

//         int minus_space_count = 0;
//         int plus_space_count = 0;
//         for (const string& patch_line : block.lines) {
//             if (patch_line[0] == '-' || patch_line[0] == ' ') {
//                 minus_space_count++;
//             }
//             if (patch_line[0] == '+' || patch_line[0] == ' ') {
//                 plus_space_count++;
//             }
//         }
//         if (minus_space_count != block.MM || plus_space_count != block.mm) {
//             cout << "Patch is damaged." << endl;
//             return 0;
//         }
//         blocks.push_back(block);
//     }

//     vector<string> result_file = original_file;
//     for (int block_idx = 0; block_idx < blocks.size(); block_idx++) {
//         PatchBlock& block = blocks[block_idx];
//         int best_delta = 0;
//         bool found = false;
//         int min_abs_delta = n + 10000;

//         for (int delta = -block.MM; delta <= block.MM; delta++) {
//             int actual_start = block.NN + delta - 1;
//             int actual_end = actual_start + block.MM;
//             if (actual_start < 0 || actual_end > (int)result_file.size()) {
//                 continue;
//             }
//             if (block_idx > 0) {
//                 int prev_end = blocks[block_idx-1].NN + blocks[block_idx-1].MM;
//                 if (actual_start <= prev_end) {
//                     continue;
//                 }
//             }

//             bool match = true;
//             int patch_idx = 0;
//             int file_idx = actual_start;
//             while (patch_idx < (int)block.lines.size() && file_idx < (int)result_file.size()) {
//                 if (block.lines[patch_idx][0] == '-' || block.lines[patch_idx][0] == ' ') {
//                     if (file_idx >= (int)result_file.size() || result_file[file_idx] != block.lines[patch_idx].substr(1)) {
//                         match = false;
//                         break;
//                     }
//                     file_idx++;
//                 }
//                 patch_idx++;
//             }
//             if (match && patch_idx == (int)block.lines.size()) {
//                 int abs_delta = abs(delta);
//                 if (abs_delta < min_abs_delta || (abs_delta == min_abs_delta)) {
//                     min_abs_delta = abs_delta;
//                     best_delta = delta;
//                     found = true;
//                 }
//             }
//         }
//         if (!found) {
//             cout << "Patch is damaged." << endl;
//             return 0;
//         }

//         int actual_start = block.NN + best_delta - 1;
//         vector<string> new_content;
//         for (const string& patch_line : block.lines) {
//             if (patch_line[0] == '+' || patch_line[0] == ' ') {
//                 new_content.push_back(patch_line.substr(1));
//             }
//         }
//         result_file.erase(result_file.begin() + actual_start, result_file.begin() + actual_start + block.MM);
//         result_file.insert(result_file.begin() + actual_start, new_content.begin(), new_content.end());

//         for (int j = block_idx + 1; j < (int)blocks.size(); j++) {
//             blocks[j].NN += best_delta;
//         }
//     }

//     for (const string& line : result_file) {
//         cout << line << endl;
//     }
//     return 0;
// }
