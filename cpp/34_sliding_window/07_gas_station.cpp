// 环形路上有 n 个加油站，第 i 个能加 gas[i] 升油，从 i 开到下一个要用 cost[i] 升。
// 从某个加油站出发，一开始油箱是空的，能不能开完一圈？能就输出出发的编号，不能就输出 -1
// 对应原库：class049/Code04_GasStation.java
// 测试链接：https://leetcode.cn/problems/gas-station/
//
// 输入：第一行 n；第二行 n 个 gas；第三行 n 个 cost（1 <= n <= 1e5，保证答案最多只有一个）
// 输出：编号（从 0 开始）
// 样例输入：
// 5
// 1 2 3 4 5
// 3 4 5 1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int n = gas.size();
    for (int l = 0; l < n;) {
        int sum = 0, len = 0;  // 从 l 出发，已经走过了 len 站，油箱里还有 sum 升
        while (len < n) {
            int r = (l + len) % n;  // 环形：走到末尾，就回到 0
            if (sum + gas[r] - cost[r] < 0) break;  // 油不够，开不到下一站
            sum += gas[r] - cost[r];
            len++;
        }
        if (len == n) return l;
        // 从 l 出发，在第 l + len 站开不动了，那么从中间的任何一站出发，也会在这里开不动，全部跳过。
        // 因为从 l 开到中间那一站时，油箱里的油 >= 0，而直接从那一站出发，油是 0，只会更差
        l += len + 1;
    }
    return -1;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    cout << canCompleteCircuit(a, b) << "\n";
    return 0;
}
