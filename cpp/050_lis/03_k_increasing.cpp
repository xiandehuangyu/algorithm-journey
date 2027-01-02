// 要让每个 i 都满足 arr[i - k] <= arr[i]，每次可以把一个数改成任意的正整数，最少改几次
// 对应原库：class072/Code03_MinimumOperationsToMakeArraykIncreasing.java
// 测试链接：https://leetcode.cn/problems/minimum-operations-to-make-the-array-k-increasing/
//
// 输入：第一行 n k，第二行 n 个正整数
// 输出：最少改几次
// 样例输入：
// 6 2
// 4 1 5 2 6 2
// 样例输出：
// 0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int kIncreasing(vector<int>& arr, int k) {
    int n = arr.size(), keep = 0;
    // 下标除以 k 余数相同的，才互相有关系，所以分成 k 组，每组单独算
    for (int start = 0; start < k; start++) {
        vector<int> ends;
        for (int i = start; i < n; i += k) {
            // 可以相等，所以用 upper_bound
            int p = upper_bound(ends.begin(), ends.end(), arr[i]) - ends.begin();
            if (p == (int)ends.size()) ends.push_back(arr[i]);
            else ends[p] = arr[i];
        }
        keep += ends.size();  // 最长不下降子序列不用改，其他的都要改
    }
    return n - keep;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> arr(n);
    for (int& x : arr) cin >> x;
    cout << kIncreasing(arr, k) << "\n";
    return 0;
}
