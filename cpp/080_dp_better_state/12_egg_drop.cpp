// k 个鸡蛋，n 层楼。从某一层以上扔下去会碎，以下不会碎，碎了就不能再用。最少扔几次，一定能找出是哪一层
// 对应原库：class128/Code04_EggDrop.java
// 测试链接：https://leetcode.cn/problems/super-egg-drop/
//
// 输入：一行两个数，k n
// 输出：最少扔几次
// 样例输入：
// 2 6
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int superEggDrop(int k, int n) {
    vector<int> f(k + 1);  // f[i]：i 个鸡蛋，扔 times 次，最多能测几层楼
    int times = 0;
    while (f[k] < n) {
        times++;
        // 从大到小，f[i] 和 f[i - 1] 都还是少扔一次的
        // 碎了：下面最多 f[i - 1] 层；没碎：上面最多 f[i] 层；再加上扔的这一层
        for (int i = k; i >= 1; i--) f[i] = f[i - 1] + f[i] + 1;
    }
    return times;
}
// ===== 提交区结束 =====

int main() {
    int k, n;
    cin >> k >> n;
    cout << superEggDrop(k, n) << "\n";
    return 0;
}
