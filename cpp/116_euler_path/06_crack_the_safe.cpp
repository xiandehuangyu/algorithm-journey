// 保险箱的密码有 n 位，每一位是 0 到 k - 1。一位一位地输，最近输的 n 位和密码一样，就打开了。
// 不知道密码是什么，写一个最短的字符串，照着输，一定打得开。一样短的，写最小的
// 对应原库：class188/Code06_CrackingTheSafe1.java、class188/Code06_CrackingTheSafe2.java
// 测试链接：https://leetcode.cn/problems/cracking-the-safe/
//
// 输入：一行 n（最大 4）、k（最大 10），密码最多 4096 个
// 输出：这个字符串
// 样例输入：
// 2 2
// 样例输出：
// 00110

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int k, m;
vector<int> cur;  // 从这个点出去，下一个要走的数字。数字从小到大走，答案就是最小的
string path;

// 点：最近的 n - 1 位。边：再输一位，正好就是一个密码。
// 最多 4096 条边，路不长，写成递归，代码短
void walk(int u) {
    while (cur[u] < k) {
        int d = cur[u]++;
        walk((u * k + d) % m);  // 后面接上 d，再去掉最前面的一位
        path += '0' + d;        // 后面的都走完了，才记这条边，所以是倒着的
    }
}

string crackSafe(int n, int k_) {
    k = k_, m = 1;
    for (int i = 1; i < n; i++) m *= k;  // n - 1 位，一共有几种
    cur.assign(m, 0), path = "";
    walk(0);
    path += string(n - 1, '0');  // 一开始站的点，就是 n - 1 个 0，也要输
    reverse(path.begin(), path.end());
    return path;
}
// ===== 提交区结束 =====

int main() {
    int n, kinds;
    cin >> n >> kinds;
    cout << crackSafe(n, kinds) << "\n";
    return 0;
}
