// 花园是 0 到 n 的一条线，0 到 n 每个整数点有一个水龙头，i 号能浇 i - ranges[i] 到 i + ranges[i]。
// 最少开几个，能浇到整个花园，做不到输出 -1
// 对应原库：class093/Code02_MinimumTaps.java
// 测试链接：https://leetcode.cn/problems/minimum-number-of-taps-to-open-to-water-a-garden/
//
// 输入：第一行 n，第二行 n + 1 个数
// 输出：最少开几个
// 样例输入：
// 7
// 1 2 1 0 2 1 0 1
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minTaps(int n, vector<int>& ranges) {
    vector<int> far(n + 1);  // far[i]：从 i 开始浇的那些水龙头，最远能浇到哪
    for (int i = 0; i <= n; i++) {
        int l = max(0, i - ranges[i]);
        far[l] = max(far[l], i + ranges[i]);
    }
    // 和跳跃游戏一样：开了 ans 个，0 到 cur 都浇到了；再开一个，最远能浇到 next
    int ans = 0, cur = 0, next = 0;
    for (int i = 0; i < n; i++) {
        next = max(next, far[i]);
        if (i == cur) {                // i 到 i+1 这一段还没有浇到，一定要再开一个
            if (next <= i) return -1;  // 没有水龙头能浇到这一段
            ans++;
            cur = next;
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int& x : a) cin >> x;
    cout << minTaps(n, a) << "\n";
    return 0;
}
