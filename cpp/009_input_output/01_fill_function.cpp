// 输入输出风格 1：填函数（力扣、牛客的"核心代码模式"）
// 对应原库：class019/Code01_FillFunction.java
// 测试链接：https://www.nowcoder.com/practice/840eee05dccd4ffd8f9433ce8085946b
//
// 题目：给一个 n*n 的矩阵，求累加和最大的子矩阵。
// 解法以后才讲，这里只看"数据是怎么进来、怎么出去的"。
//
// 特点：平台已经把输入读好，通过参数传给你；你只要 return 答案，不用写输入输出。
//
// 本地测试的输入：第一行 n，接下来 n 行，每行 n 个整数
// 样例输入：
// 3
// 1 2 -3
// 3 4 -5
// -5 -6 -7
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 子数组最大累加和：走到每个数时，如果之前的累加和是负的，就扔掉重新开始
int maxSumSubarray(vector<int>& arr) {
    int best = INT_MIN, cur = 0;
    for (int x : arr) {
        cur += x;
        best = max(best, cur);
        if (cur < 0) cur = 0;
    }
    return best;
}

int sumOfSubMatrix(vector<vector<int>> mat, int n) {
    int best = INT_MIN;
    // 枚举子矩阵的上边界 i、下边界 j，把这几行压成一行，就变成了一维的子数组问题
    for (int i = 0; i < n; i++) {
        vector<int> arr(n, 0);  // 填函数风格数据量一般不大，临时申请空间没关系
        for (int j = i; j < n; j++) {
            for (int k = 0; k < n; k++) arr[k] += mat[j][k];
            best = max(best, maxSumSubarray(arr));
        }
    }
    return best;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    vector<vector<int>> mat(n, vector<int>(n));
    for (auto& row : mat)
        for (int& x : row) cin >> x;
    cout << sumOfSubMatrix(mat, n) << "\n";
    return 0;
}
