// 有 2n 个数，分成两组，每组正好 n 个，让两组的和相差最少。返回最少差多少
// 对应原库：class063/Code04_PartitionMinimizeDifference.java
// 测试链接：https://leetcode.cn/problems/partition-array-into-two-arrays-to-minimize-sum-difference/
//
// 输入：第一行 n；第二行 2n 个数（1 <= n <= 15，-10^7 <= 每个数 <= 10^7）
// 输出：最少差多少
// 样例输入：
// 2
// 3 9 7 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 考虑 a[i..r-1] 每个选还是不选，前面已经选了 k 个，和是 sum。选好之后，按选了几个分开放
void expand(vector<int>& a, int i, int r, int k, int sum, vector<vector<int>>& res) {
    if (i == r) {
        res[k].push_back(sum);
        return;
    }
    expand(a, i + 1, r, k, sum, res);
    expand(a, i + 1, r, k + 1, sum + a[i], res);
}

int minimumDifference(vector<int>& nums) {
    int n = nums.size() / 2, ans = INT_MAX;
    int total = accumulate(nums.begin(), nums.end(), 0);
    vector<vector<int>> x(n + 1), y(n + 1);  // x[k]：前一半里正好选 k 个，所有可能的和。y 是后一半
    expand(nums, 0, n, 0, 0, x);
    expand(nums, n, 2 * n, 0, 0, y);
    for (int k = 0; k <= n; k++) {
        // 第一组从前一半选 k 个，就必须从后一半选 n - k 个，一共才是 n 个
        vector<int>&p = x[k], &q = y[n - k];
        sort(p.begin(), p.end());
        sort(q.begin(), q.end());
        int i = 0, j = (int)q.size() - 1;
        while (i < (int)p.size() && j >= 0) {
            // 第一组的和是 s，第二组就是 total - s，差是 2s - total。
            // 不去算 total / 2，因为 total 可能是奇数，也可能是负数，除法容易出错
            int d = 2 * (p[i] + q[j]) - total;
            ans = min(ans, abs(d));
            if (d < 0) i++;
            else j--;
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
    vector<int> a(2 * n);
    for (int& x : a) cin >> x;
    cout << minimumDifference(a) << "\n";
    return 0;
}
