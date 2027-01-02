// 输入输出风格 2：ACM 风格，自己读入和输出；空间用 vector 临时申请
// 对应原库：class019/Code02_SpecifyAmount.java
// 测试链接：https://www.nowcoder.com/practice/cb82a97dcd0d48a7b1f4ee917e2c0409
//
// 输入：有多组数据。每组第一行 n m，接下来 n 行，每行 m 个整数。读到文件结束为止
// 输出：每组输出一行，最大子矩阵累加和
// 样例输入：
// 3 3
// 1 2 -3
// 3 4 -5
// -5 -6 -7
// 样例输出：
// 10
//
// 这份代码整个文件都可以直接提交。
// 但是更推荐下一个文件 03_static_space.cpp 的写法，理由在那边说。

#include <bits/stdc++.h>
using namespace std;

int maxSumSubarray(const vector<int>& arr) {
    int best = INT_MIN, cur = 0;
    for (int x : arr) {
        cur += x;
        best = max(best, cur);
        if (cur < 0) cur = 0;
    }
    return best;
}

int maxSumSubmatrix(const vector<vector<int>>& mat, int n, int m) {
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        vector<int> arr(m, 0);
        for (int j = i; j < n; j++) {
            for (int k = 0; k < m; k++) arr[k] += mat[j][k];
            best = max(best, maxSumSubarray(arr));
        }
    }
    return best;
}

int main() {
    // 关同步 + 解绑，让 cin 快起来，几乎每道题都写。
    // 写了之后就不要再混用 scanf/printf，否则输出顺序可能错乱
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    // 为什么 while (cin >> n >> m) 能读到文件结束？
    // cin >> n 返回 cin 自己，放在条件里表示"刚才读成功了吗"，读到末尾失败，循环就结束。
    // 对应 Java 的 in.nextToken() != StreamTokenizer.TT_EOF
    while (cin >> n >> m) {
        vector<vector<int>> mat(n, vector<int>(m));  // 每组数据都重新申请
        for (auto& row : mat)
            for (int& x : row) cin >> x;
        // 用 "\n" 而不是 endl：endl 每次都会强制刷新缓冲区，输出行数一多会慢很多
        cout << maxSumSubmatrix(mat, n, m) << "\n";
    }
    return 0;
}
