// n 个数，每一问有 l、r、t：第 l 个到第 r 个里（从 0 开始数），至少出现 t 次的数里面，出现最多的是哪个
// 一样多的，取小的。都不到 t 次，答案是 -1
// 对应原库：class177/Code02_ThresholdMajority1.java、class177/Code02_ThresholdMajority2.java
// 测试链接：https://leetcode.cn/problems/threshold-majority-queries/
//
// 输入：第一行 n（最大 1 万）、m（最大 5 万）；第二行 n 个数（1 到 10^9）；后面 m 行，每行 l、r、t
// 输出：每问一行
// 样例输入：
// 6 3
// 1 1 2 2 1 1
// 0 5 4
// 0 3 3
// 2 3 2
// 样例输出：
// 1
// -1
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> subarrayMajority(vector<int>& nums, vector<vector<int>>& queries) {
    int n = nums.size(), m = queries.size(), B = max(1, int(n / sqrt(m)));
    vector<int> all(nums);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    for (int& x : nums) x = lower_bound(all.begin(), all.end(), x) - all.begin();
    vector<int> ord(m);  // 先做第几问，再做第几问
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) {
        auto &x = queries[i], &y = queries[j];
        if (x[0] / B != y[0] / B) return x[0] / B < y[0] / B;
        return x[1] < y[1];
    });
    vector<int> cnt(all.size()), ans(m);
    int mx = 0, who = 0;  // 最多的出现了几次，是哪个数
    auto add = [&](int x) {
        cnt[x]++;
        if (cnt[x] > mx || (cnt[x] == mx && x < who)) mx = cnt[x], who = x;
    };
    for (int i = 0; i < m;) {
        int k = queries[ord[i]][0] / B, e = k * B + B - 1;
        fill(cnt.begin(), cnt.end(), 0);
        mx = 0;
        int r = e;
        for (; i < m && queries[ord[i]][0] / B == k; i++) {
            auto& t = queries[ord[i]];
            int x = t[0], y = t[1];
            while (r < y) add(nums[++r]);
            int oldMx = mx, oldWho = who;  // 记两样，就要退两样
            for (int j = min(e, y); j >= x; j--) add(nums[j]);
            ans[ord[i]] = mx >= t[2] ? all[who] : -1;
            for (int j = min(e, y); j >= x; j--) cnt[nums[j]]--;
            mx = oldMx, who = oldWho;
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<vector<int>> q(m, vector<int>(3));
    for (auto& t : q) cin >> t[0] >> t[1] >> t[2];
    for (int x : subarrayMajority(a, q)) cout << x << "\n";
    return 0;
}
