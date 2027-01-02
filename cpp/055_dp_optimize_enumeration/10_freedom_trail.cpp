// 一个转盘上有一圈字母，指针开始指着第一个。每一步可以把转盘转一格，或者按一下按钮，拼出现在指着的字母。拼出 key，最少几步
// 对应原库：class083/Code03_FreedomTrail.java
// 测试链接：https://leetcode.cn/problems/freedom-trail/
//
// 输入：一行，转盘上的字母 ring 和要拼的 key
// 输出：最少几步
// 样例输入：
// godding gd
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findRotateSteps(string ring, string key) {
    int n = ring.size(), m = key.size();
    vector<int> dp(n);  // dp[i]：指着 i，把 key 剩下的拼完，最少几步。开始时什么都不剩，是 0
    for (int k = m - 1; k >= 0; k--) {
        vector<int> now(n);
        for (int i = 0; i < n; i++) {
            // 只要试最近的两个：往右第一个、往左第一个。更远的，会经过近的，不如在近的那里先按了
            int a = 0, b = 0;
            while (ring[(i + a) % n] != key[k]) a++;
            while (ring[(i - b + n) % n] != key[k]) b++;
            now[i] = min(a + dp[(i + a) % n], b + dp[(i - b + n) % n]) + 1;  // 加 1 是按按钮
        }
        dp = now;
    }
    return dp[0];
}
// ===== 提交区结束 =====

int main() {
    string ring, key;
    cin >> ring >> key;
    cout << findRotateSteps(ring, key) << "\n";
    return 0;
}
