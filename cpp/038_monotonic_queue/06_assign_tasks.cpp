// n 个任务、m 个工人，力量大于等于任务的要求才能完成，每人最多做一个。
// 有 pills 颗药，吃一颗力量增加 strength，每人最多吃一颗。最多能完成几个任务
// 对应原库：class055/Code03_MaximumNumberOfTasksYouCanAssign.java
// 测试链接：https://leetcode.cn/problems/maximum-number-of-tasks-you-can-assign/
//
// 输入：第一行 n m pills strength；第二行 n 个整数，任务的要求；第三行 m 个整数，工人的力量
//       （1 <= n, m <= 5e4，0 <= pills <= m，其他都在 0 到 1e9 之间）
// 输出：最多完成几个任务
// 样例输入：
// 3 3 1 1
// 3 2 1
// 0 3 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 能不能完成 k 个任务。选最容易的 k 个任务、力量最大的 k 个工人，每个工人都必须做一个（两个数组都排好序了）
bool canFinish(vector<int>& tasks, vector<int>& workers, int k, int pills, int strength) {
    // 队列里是"当前这个工人吃了药能做"的任务，从头到尾，要求越来越高
    vector<int> q(k);
    int h = 0, t = 0;
    for (int i = (int)workers.size() - k, j = 0; i < (int)workers.size(); i++) {  // 工人从弱到强
        // 工人越来越强，能做的任务只增不减，所以 j 不用退回去。力量加药效最大 2e9，int 放得下
        while (j < k && tasks[j] <= workers[i] + strength) q[t++] = tasks[j++];
        if (h == t) return false;  // 吃了药也没有任务可做
        if (q[h] <= workers[i]) {
            h++;        // 不吃药就能做，那就不吃。做队头的，因为它最容易，取出来也最方便
        } else {
            if (--pills < 0) return false;
            t--;        // 必须吃药，就不要浪费，做能做的里面最难的
        }
    }
    return true;
}

int maxTaskAssign(vector<int>& tasks, vector<int>& workers, int pills, int strength) {
    sort(tasks.begin(), tasks.end());
    sort(workers.begin(), workers.end());
    int l = 0, r = min(tasks.size(), workers.size()), ans = 0;
    while (l <= r) {
        int m = (l + r) / 2;
        if (canFinish(tasks, workers, m, pills, strength)) ans = m, l = m + 1;
        else r = m - 1;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, p, s;
    cin >> n >> m >> p >> s;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cout << maxTaskAssign(a, b, p, s) << "\n";
    return 0;
}
