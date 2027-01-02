// 输入输出风格 3：ACM 风格 + 全局静态数组（竞赛最推荐的写法，本仓库以这种为主）
// 对应原库：class019/Code03_StaticSpace.java
// 测试链接：https://www.nowcoder.com/practice/cb82a97dcd0d48a7b1f4ee917e2c0409
//
// 输入、输出、样例都和 02_specify_amount.cpp 相同
// 样例输入：
// 3 3
// 1 2 -3
// 3 4 -5
// -5 -6 -7
// 样例输出：
// 10
//
// 和上一个文件相比，只有"空间从哪来"不同：按最大数据量一次开好，所有数据组重复使用。
// 好处：1) 多组数据时不用反复申请释放，快；2) 函数不用传一堆参数；
//      3) 总内存在写代码时就能算出来，不会运行到一半才超内存。

#include <bits/stdc++.h>
using namespace std;

const int N = 205;  // 题目说行列最大 200，多开几个，防止下标写到边界外面

int mat[N][N];
int arr[N];
int n, m;  // n、m 规定了"这一组数据实际用到数组的哪一部分"

int maxSumSubarray() {
    int best = INT_MIN, cur = 0;
    for (int i = 0; i < m; i++) {
        cur += arr[i];
        best = max(best, cur);
        if (cur < 0) cur = 0;
    }
    return best;
}

int maxSumSubmatrix() {
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        // 全局数组重复使用，最大的坑就在这里：用之前必须清掉上次留下的数据。
        // 只清用到的 m 个，不要每次 memset 整个数组：
        // 数据组数很多而每组很小时，清整个大数组会超时
        fill(arr, arr + m, 0);
        for (int j = i; j < n; j++) {
            for (int k = 0; k < m; k++) arr[k] += mat[j][k];
            best = max(best, maxSumSubarray());
        }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> m) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) cin >> mat[i][j];
        cout << maxSumSubmatrix() << "\n";
    }
    return 0;
}
