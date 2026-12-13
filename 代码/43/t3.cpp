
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






#include<bits/stdc++.h>
using namespace std;

struct cpu{
    int t;
    long long end_time = 2e18;
    int coast;
    int que_id;
    int current_task = -1;
};
vector<cpu> cpu_list;

vector<int> task_a;
vector<long long> task_first;
vector<long long> task_end;
vector<vector<char>> task_pref;
vector<queue<int>> task_list;

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    
    int n, m, T;
    cin >> n >> m >> T;
    cpu_list.resize(m + 1);

    task_a.resize(n + 1);
    task_first.resize(n + 1, -1);
    task_end.resize(n + 1);
    task_pref.resize(n + 1, vector<char>(m + 1, 0));
    task_list.resize(m + 1);

    for(int i = 1; i <= m; i++){
        cin >> cpu_list[i].t;
        cpu_list[i].que_id = i;
    }
    
    for(int i = 1; i <= n; i++){
        cin >> task_a[i];
        int k; cin >> k;
        while(k--){
            int x; cin >> x;
            task_pref[i][x] = 1;
        }
        task_list[(i - 1) % m + 1].push(i);
    }

    int task_cnt = 0;
    long long now = 0;
    vector<long long> task_ans(n + 1);
    
    while(task_cnt < n)
    {
        long long eventtime = 2e18;

        for(int i = 1; i <= m; i++){
            auto &cpu = cpu_list[i];
            if(cpu.current_task == -1) continue; 
            int tid = cpu.current_task;
            if(cpu.end_time == now){
                cpu.current_task = -1;
                if(task_end[tid] > now){
                    if(task_pref[tid][i]) task_a[tid] -= cpu.t * 2;
                    else task_a[tid] -= cpu.t;
                    task_list[cpu.que_id].push(tid);
                }else{
                    task_cnt++;
                    task_ans[tid] = now - task_first[tid]; 
                }
            }
        }

        if(now > 0 && now % T == 0){
            for(int i = 1; i <= m; i++){ 
                auto &cpu = cpu_list[i];
                cpu.que_id = cpu.que_id % m + 1;
            }
        }
        
        for(int i = 1; i <= m; i++){
            auto &cpu = cpu_list[i];
            auto &task_que = task_list[cpu.que_id];
            if(cpu.current_task == -1 && !task_que.empty()){
                int tid = task_que.front();
                task_que.pop();
                cpu.current_task = tid;

                cpu.coast = task_a[tid];
                if(task_pref[tid][i]) cpu.coast = (task_a[tid] + 1) / 2;

                if(task_first[tid] == -1){
                    task_first[tid] = now;
                }
                task_end[tid] = now + cpu.coast;
                cpu.end_time = now + min((long long)cpu.t, (long long)cpu.coast);
            }
        }

        long long next_rotate = ((now / T) + 1) * (long long)T;
        long long min_cpu_end = 2e18;
        for(int i = 1; i <= m; i++){
            if(cpu_list[i].current_task != -1){
                min_cpu_end = min(min_cpu_end, cpu_list[i].end_time);
            }
        }
        eventtime = min(min_cpu_end, next_rotate);
        now = eventtime;
    }

    for(int i = 1; i <= n; i++){
        cout << task_ans[i] << " ";
    }
    return 0;
}
