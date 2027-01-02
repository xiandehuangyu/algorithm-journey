// 100 个囚犯，100 个盒子，盒子里是打乱的编号。每个人一个一个进去，最多打开 50 个盒子，要找到自己的编号。
// 有一个人没找到，所有人都要死。开始以后不能说话。怎么做，活下来的机会最大？
// 对应原库：class107/Code07_PrisonersEscapeGame.java
// 测试链接：https://leetcode.cn/problems/array-nesting/ （求最大的环）
//
// 输入：n 个人，每个人最多打开 k 个（k 不小于 n 的一半），做几次实验
// 输出：实验里活下来的比例；用公式算出来的机会
// 样例输入：
// 100 50 100000
// 样例输出：
// 0.3106
// 0.3118

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 从 i 出发，下一个去 a[i]，再去 a[a[i]]……一定会回到 i，绕成一个环。返回最大的环有几个
int arrayNesting(vector<int>& a) {
    int mx = 0;
    vector<bool> vis(a.size());
    for (int i = 0; i < (int)a.size(); i++) {
        int c = 0;
        // 一个数只在一个环里，走过的就不用再走了
        for (int x = i; !vis[x]; x = a[x]) {
            vis[x] = true;
            c++;
        }
        mx = max(mx, c);
    }
    return mx;
}
// ===== 提交区结束 =====

int main() {
    int n, k, times;
    cin >> n >> k >> times;
    mt19937 rng(1);  // 做实验，用固定的种子，每次运行结果都一样
    vector<int> a(n);
    int alive = 0;
    for (int t = 0; t < times; t++) {
        iota(a.begin(), a.end(), 0);
        shuffle(a.begin(), a.end(), rng);
        // 每个人都从自己的编号开始走，走一圈就能找到自己。所以最大的环不超过 k，就全都能找到
        if (arrayNesting(a) <= k) alive++;
    }
    printf("%.4f\n", (double)alive / times);
    double p = 1;
    for (int i = k + 1; i <= n; i++) p -= 1.0 / i;  // 有一个长度是 i 的环，机会正好是 1 / i
    printf("%.4f\n", p);
    return 0;
}
