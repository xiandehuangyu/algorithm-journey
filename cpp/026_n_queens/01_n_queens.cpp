// N 皇后：n * n 的棋盘放 n 个皇后，任意两个不能同行、同列、同斜线，一共有几种放法
// 对应原库：class040/NQueens.java
// 测试链接：https://leetcode.cn/problems/n-queens-ii/
//
// 输入：一个整数 n（1 <= n <= 16）
// 输出：放法的数量
// 样例输入：
// 8
// 样例输出：
// 92

#include <bits/stdc++.h>
using namespace std;

// 三种写法试的方案完全一样，区别只在"怎么判断这一格能不能放"，一个比一个快

// 写法 1：记住每一行的皇后放在哪一列，判断时逐个比较，每次 O(n)
// ===== 提交区1开始 =====
int path[20];  // path[i]：第 i 行的皇后放在第几列

bool ok(int i, int j) {
    for (int k = 0; k < i; k++) {
        // 同一条斜线：走了几行，就走了几列，所以行差等于列差。绝对值把两个方向的斜线都包括了
        if (path[k] == j || i - k == abs(j - path[k])) return false;
    }
    return true;
}

// 0..i-1 行已经放好了，返回后面的行一共有几种放法
int f1(int i, int n) {
    if (i == n) return 1;  // 每一行都放好了，找到一种
    int ans = 0;
    for (int j = 0; j < n; j++) {
        if (ok(i, j)) {
            path[i] = j;  // 不用恢复现场：换下一列时，path[i] 会被直接覆盖，而 ok 只看 i 前面的行
            ans += f1(i + 1, n);
        }
    }
    return ans;
}

int totalNQueens(int n) { return f1(0, n); }
// ===== 提交区1结束 =====

// 写法 2：用三个数组记住哪些列、哪些斜线被占了，每次判断 O(1)。竞赛里最常见，也最容易改成打印方案
// 提交时改名为 totalNQueens
// ===== 提交区2开始 =====
// 写 = {} 是为了清零。全局数组本来就是 0，但是粘贴进 class Solution 之后，就成了成员，不写的话里面是乱的
bool usedCol[20] = {}, diag1[40] = {}, diag2[40] = {};

int f2(int i, int n) {
    if (i == n) return 1;
    int ans = 0;
    for (int j = 0; j < n; j++) {
        // 同一条 / 斜线上，行 + 列 相同；同一条 \ 斜线上，行 - 列 相同。所以这两个值可以当斜线的编号
        // i - j 可能是负数，不能当下标，所以统一加 n
        if (usedCol[j] || diag1[i + j] || diag2[i - j + n]) continue;
        usedCol[j] = diag1[i + j] = diag2[i - j + n] = true;
        ans += f2(i + 1, n);
        usedCol[j] = diag1[i + j] = diag2[i - j + n] = false;  // 全局数组是大家共用的，必须恢复现场
    }
    return ans;
}

int totalNQueens2(int n) { return f2(0, n); }
// ===== 提交区2结束 =====

// 写法 3：把三个数组压缩成三个整数，每一位表示一列。最快
// 提交时改名为 totalNQueens
// ===== 提交区3开始 =====
int limit;  // 低 n 位都是 1，表示棋盘的范围

// 对于当前这一行，三个数里是 1 的位置都不能放：
// col：正上方有皇后；l：右上方有皇后，斜着往左下延伸过来；r：左上方有皇后，斜着往右下延伸过来
// 它们都是普通参数，每层有自己的一份，所以不用恢复现场
int f3(int col, int l, int r) {
    if (col == limit) return 1;  // 每一列都有了皇后，说明 n 个全放完了
    int can = limit & ~(col | l | r);  // 能放的位置是 1。必须 & limit，因为取反之后，棋盘外面的高位也全变成了 1
    int ans = 0;
    while (can) {
        int p = can & -can;  // 取出最右边的 1（第 17 章），直接跳到能放的位置，不用一列一列地试
        can ^= p;
        // 往下走一行，左下方向的影响整体左移一格，右下方向的影响整体右移一格
        // 左移之后要 & limit，把移出棋盘的位去掉。Java 不去掉也没事；
        // C++ 里 n = 16 时，会一直移到 int 的符号位，那是未定义行为
        ans += f3(col | p, ((l | p) << 1) & limit, (r | p) >> 1);
    }
    return ans;
}

int totalNQueens3(int n) {
    limit = (1 << n) - 1;
    return f3(0, 0, 0);
}
// ===== 提交区3结束 =====

int main() {
    int n;
    cin >> n;
    int ans = totalNQueens3(n);
    cout << ans << "\n";
    // 前两种比较慢，n 小的时候才顺便检查
    if (n <= 10 && (totalNQueens(n) != ans || totalNQueens2(n) != ans)) cout << "三种写法结果不同，出错了\n";
    return 0;
}
