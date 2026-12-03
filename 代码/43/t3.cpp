
// #include <iostream>
// #include <deque>
// #include <algorithm>
// using namespace std;

// // n：任务数量，m：队列数量，T：全局轮转周期
// int n, m;
// long long T;
// // t_slice[j]：第j个队列的时间片长度
// int t_slice[105];
// // a[i]：任务i的总工作量
// int a[105];
// // is_pref[i][j]：标记任务i是否偏好队列j
// bool is_pref[105][105];

// // queues[q]：第q个队列，存放排队等待的任务编号，deque方便队头取出
// deque<int> queues[105];
// // remaining_work[i]：任务i当前剩余还需要完成的工作量
// int remaining_work[105];
// // first_process_time[i]：任务i第一次被CPU调度运行的时刻
// long long first_process_time[105];
// // done_time[i]：任务i全部完成的时刻
// long long done_time[105];

// // cpu_queue[j]：CPU[j] 当前正在负责服务哪一个队列
// int cpu_queue[105];
// // cpu_task[j]：CPU[j] 当前正在运行的任务编号，-1代表空闲
// int cpu_task[105];
// // cpu_end_time[j]：CPU[j] 当前任务预计结束的时间点
// long long cpu_end_time[105];
// // cpu_start_remaining[j]：CPU[j]开始执行当前任务时，该任务当时的剩余工作量
// int cpu_start_remaining[105];

// int main()
// {
//     // 关闭cin同步，加速输入输出，比赛常用
//     ios_base::sync_with_stdio(false);
//     cin.tie(nullptr);

//     // 读入任务数n、队列数m、轮转周期T
//     cin >> n >> m >> T;
//     // 读入每个队列的时间片
//     for (int i = 1; i <= m; ++i)
//     {
//         cin >> t_slice[i];
//     }
//     // 读每个任务信息：总工作量a[i]，k个偏好队列
//     for (int i = 1; i <= n; ++i)
//     {
//         int k;
//         cin >> a[i] >> k;
//         for (int j = 0; j < k; ++j)
//         {
//             int x;
//             cin >> x;
//             is_pref[i][x] = true; // 标记任务i偏好队列x
//         }
//     }

//     // 任务初始分配：按顺序轮询放入m个队列
//     for (int i = 1; i <= n; ++i)
//     {
//         int q = (i - 1) % m + 1; // 任务i分配到队列q，下标从1开始
//         queues[q].push_back(i);
//         remaining_work[i] = a[i]; // 剩余工作量初始化为总工作量
//         first_process_time[i] = -1; // -1代表还没有被调度过
//         done_time[i] = -1;          // -1代表还没有完成
//     }

//     // CPU初始化：CPU j一开始服务队列j，初始空闲
//     for (int j = 1; j <= m; ++j)
//     {
//         cpu_queue[j] = j;
//         cpu_task[j] = -1;
//         cpu_end_time[j] = -1;
//     }

//     long long current_time = 0; // 当前模拟时间
//     int done_count = 0;         // 已经全部做完的任务数量

//     // ========== 初始化阶段：所有CPU先尝试取一个任务开始跑 ==========
//     for (int j = 1; j <= m; ++j)
//     {
//         if (!queues[cpu_queue[j]].empty())
//         {
//             int task = queues[cpu_queue[j]].front(); // 取出队首任务
//             queues[cpu_queue[j]].pop_front();
//             cpu_task[j] = task;
//             // 如果这个任务是第一次运行，记录首次运行时间
//             if (first_process_time[task] == -1)
//             {
//                 first_process_time[task] = current_time;
//             }
//             int rem = remaining_work[task];
//             cpu_start_remaining[j] = rem;
//             long long t_prime;
//             // 偏好队列：本次最多运行 min(时间片, (剩余+1)/2 )
//             if (is_pref[task][j])
//             {
//                 t_prime = min((long long)t_slice[j], (long long)(rem + 1) / 2);
//             }
//             // 非偏好队列：本次最多运行 min(时间片, 剩余工作量)
//             else
//             {
//                 t_prime = min((long long)t_slice[j], (long long)rem);
//             }
//             cpu_end_time[j] = current_time + t_prime; // 计算该任务结束时刻
//         }
//     }

//     // ========== 主事件循环：只要还有任务没做完就继续模拟 ==========
//     while (done_count < n)
//     {
//         // next_time：最近的一个CPU任务跑完的时间，初始设极大值
//         long long next_time = 2000000000000000LL;
//         for (int j = 1; j <= m; ++j)
//         {
//             if (cpu_task[j] != -1)
//             {
//                 next_time = min(next_time, cpu_end_time[j]);
//             }
//         }
//         // next_shift：下一次全局轮转的时刻（T的整数倍）
//         long long next_shift = (current_time / T + 1) * T;
//         // event_time：本次要跳到的事件时间，取两个事件里更早发生的
//         long long event_time = min(next_time, next_shift);

//         // ---------- 步骤1：处理在event_time时刻运行结束的CPU任务 ----------
//         for (int j = 1; j <= m; ++j)
//         {
//             if (cpu_task[j] != -1 && cpu_end_time[j] == event_time)
//             {
//                 int task = cpu_task[j];
//                 int rem = cpu_start_remaining[j];
//                 int work_done;
//                 // 偏好队列，计算本次实际消耗的工作量
//                 if (is_pref[task][j])
//                 {
//                     long long t_prime = min((long long)t_slice[j], (long long)(rem + 1) / 2);
//                     if (t_prime == (long long)(rem + 1) / 2)
//                     {
//                         work_done = rem; // 时间片足够，一次把剩余全部做完
//                     }
//                     else
//                     {
//                         work_done = (int)(2 * t_prime); // 时间片不够，运行t_prime时长，消耗2*t_prime工作量
//                     }
//                 }
//                 // 非偏好队列，消耗的工作量就是运行时长
//                 else
//                 {
//                     work_done = (int)min((long long)t_slice[j], (long long)rem);
//                 }
//                 remaining_work[task] -= work_done; // 扣掉本次完成的工作量
//                 cpu_task[j] = -1; // CPU标记为空闲

//                 if (remaining_work[task] == 0)
//                 {
//                     done_time[task] = event_time; // 任务完成，记录完成时间
//                     done_count++;
//                 }
//                 else
//                 {
//                     queues[cpu_queue[j]].push_back(task); // 没做完，放回当前队列尾部排队
//                 }
//             }
//         }

//         // ---------- 步骤2：如果到轮转时间，所有CPU同步切换负责的队列 ----------
//         if (event_time == next_shift)
//         {
//             for (int j = 1; j <= m; ++j)
//             {
//                 cpu_queue[j] = cpu_queue[j] % m + 1; // 队列编号+1，超过m回到1
//             }
//         }

//         // ---------- 步骤3：空闲CPU，从它当前负责的队列取新任务执行 ----------
//         for (int j = 1; j <= m; ++j)
//         {
//             if (cpu_task[j] == -1)
//             {
//                 if (!queues[cpu_queue[j]].empty())
//                 {
//                     int task = queues[cpu_queue[j]].front();
//                     queues[cpu_queue[j]].pop_front();
//                     cpu_task[j] = task;
//                     // 第一次运行，记录首次运行时间
//                     if (first_process_time[task] == -1)
//                     {
//                         first_process_time[task] = event_time;
//                     }
//                     int rem = remaining_work[task];
//                     cpu_start_remaining[j] = rem;
//                     long long t_prime;
//                     if (is_pref[task][j])
//                     {
//                         t_prime = min((long long)t_slice[j], (long long)(rem + 1) / 2);
//                     }
//                     else
//                     {
//                         t_prime = min((long long)t_slice[j], (long long)rem);
//                     }
//                     cpu_end_time[j] = event_time + t_prime;
//                 }
//             }
//         }
//         current_time = event_time; // 时间跳转到本次事件点
//     }

//     // 输出每个任务的周转时间：完成时刻 - 第一次被调度的时刻
//     for (int i = 1; i <= n; ++i)
//     {
//         cout << done_time[i] - first_process_time[i];
//         if (i < n) cout << " ";
//     }
//     cout << "\n";
//     return 0;
// }




#include<iostream>
#include<vector>
#include <queue>
#define MAX 105

using namespace std;

int time=0;//全局时间
int n,m,T;
vector<vector<int>>project;//读入完整的n行
vector<queue<int>>cpu_project;//每个cpu的任务队列
vector<int>pro_fin_tim(n,MAX);//每个任务完成得时间
vector<int>now_cputopro;//当前cpu对应的任务编号

void cpu_project_fenpei(){
    if(time%T==0){
        for(int i=0;i<n;i++)    now_cputopro[i]=now_cputopro[i]%m+1;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>T;

    vector<int>cpu_t(m);//每个cpu的工作效率
    for(int i=0;i<m;i++){
        cin>>cpu_t[i];
    }

    for(int j=0;j<n;j++){
        int a,k;
        cin>>a>>k;
        project.push_back({a,k});
        for(int s=0;s<k;s++){
            int e;cin>>e;
            project.back().push_back(e);
        }
    }

    for(int i=0;i<n;i++)
        now_cputopro.push_back(i%m+1);//初始化任务分配



}










#include <iostream>
#include <deque>
#include <algorithm>
using namespace std;

int n, m;
long long T;
int t_slice[105];
int a[105];
bool is_pref[105][105];

deque<int> queues[105];
long long remaining_work[105];
long long first_process_time[105];
long long done_time[105];

int cpu_queue[105];
int cpu_task[105];
long long cpu_end_time[105];
int cpu_start_remaining[105];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m >> T;
    for (int i = 1; i <= m; i++) {
        cin >> t_slice[i];//每个cpu单次运行时间上限
    }
    for (int i = 1; i <= n; i++) {
        int k;
        cin >> a[i] >> k;
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            is_pref[i][x] = true;//第i的任务的偏好x1 x2 x3....=true
        }
    }

    for (int i = 1; i <= n; i++) {
        int q = (i - 1) % m + 1;
        queues[q].push_back(i);//任务入队初始化
        remaining_work[i] = a[i];//任务i还没做完的工作量
        first_process_time[i] = -1;//任务i第一次被调度开始工作的时刻
        done_time[i] = -1;//任务i被完成的时刻
    }

    for (int j = 1; j <= m; j++) {
        cpu_queue[j] = j;//第1个cpu绑定第1个任务队列，以后只修改队列号映射
        cpu_task[j] = -1;//cpu任务为空
        cpu_end_time[j] = -1;//
    }

    long long current_time = 0;
    int done_count = 0;

    // 初始取出任务
    for (int j = 1; j <= m; j++) {
        if (!queues[cpu_queue[j]].empty()) {
            int task = queues[cpu_queue[j]].front();
            queues[cpu_queue[j]].pop_front();
            cpu_task[j] = task;
            if (first_process_time[task] == -1) {
                first_process_time[task] = current_time;
            }
            int rem = remaining_work[task];
            cpu_start_remaining[j] = rem;
            long long t_prime;
            if (is_pref[task][j]) {
                t_prime = min((long long)t_slice[j], (long long)(rem + 1) / 2);
            } else {
                t_prime = min((long long)t_slice[j], (long long)rem);
            }
            cpu_end_time[j] = current_time + t_prime;
        }
    }

    while (done_count < n) {
        long long next_time = 2000000000000000000LL;
        for (int j = 1; j <= m; j++) {
            if (cpu_task[j] != -1) {
                next_time = min(next_time, cpu_end_time[j]);
            }
        }
        long long next_shift = (current_time / T + 1) * T;
        long long event_time = min(next_time, next_shift);

        // 步骤1：处理完成的任务（放回队列）
        for (int j = 1; j <= m; j++) {
            if (cpu_task[j] != -1 && cpu_end_time[j] == event_time) {
                int task = cpu_task[j];
                int rem = cpu_start_remaining[j];
                long long work_done;
                if (is_pref[task][j]) {
                    long long ceil_half = (rem + 1LL) / 2;
                    long long t_prime = min((long long)t_slice[j], ceil_half);
                    if (t_prime >= ceil_half) {
                        work_done = rem;
                    } else {
                        work_done = 2 * t_prime;
                    }
                } else {
                    work_done = min((long long)t_slice[j], (long long)rem);
                }
                remaining_work[task] -= work_done;
                cpu_task[j] = -1;
                if (remaining_work[task] == 0) {
                    done_time[task] = event_time;
                    done_count++;
                } else {
                    queues[cpu_queue[j]].push_back(task);
                }
            }
        }

        // 步骤2：全局循环移位
        if (event_time == next_shift) {
            for (int j = 1; j <= m; j++) {
                cpu_queue[j] = cpu_queue[j] % m + 1;
            }
        }

        // 步骤3：空闲CPU取出任务
        for (int j = 1; j <= m; j++) {
            if (cpu_task[j] == -1) {
                if (!queues[cpu_queue[j]].empty()) {
                    int task = queues[cpu_queue[j]].front();
                    queues[cpu_queue[j]].pop_front();//移除旧任务
                    cpu_task[j] = task;
                    if (first_process_time[task] == -1) {
                        first_process_time[task] = event_time;
                    }
                    int rem = remaining_work[task];
                    cpu_start_remaining[j] = rem;
                    long long t_prime;
                    if (is_pref[task][j]) {
                        t_prime = min((long long)t_slice[j], (long long)(rem + 1) / 2);
                    } else {
                        t_prime = min((long long)t_slice[j], (long long)rem);
                    }
                    cpu_end_time[j] = event_time + t_prime;
                }
            }
        }
        current_time = event_time;
    }

    for (int i = 1; i <= n; i++) {
        cout << done_time[i] - first_process_time[i];
        if (i < n) cout << " ";
    }
    cout << "\n";
    return 0;
}
