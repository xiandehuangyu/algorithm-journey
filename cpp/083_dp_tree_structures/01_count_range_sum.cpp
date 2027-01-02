// 有几段连续的数，加起来在 lower 到 upper 之间
// 对应原库：class131/Code01_CountOfRangeSum1.java、class131/Code01_CountOfRangeSum2.java
// 测试链接：https://leetcode.cn/problems/count-of-range-sum/
//
// 输入：第一行 n lower upper；第二行 n 个数，可能是负的。n 最大 10 万
// 输出：有几段
// 样例输入：
// 3 -2 2
// -2 5 -1
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int countRangeSum(vector<int>& nums, int lower, int upper) {
    int n = nums.size();
    vector<long long> s(n + 1);  // 前缀和。s[0] 是 0，一个都不加
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] + nums[i - 1];
    vector<long long> v = s;  // 排好序，去掉一样的。前缀和是第几小，就是它在树状数组里的下标
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int m = v.size(), ans = 0;
    vector<int> t(m + 1);
    // 前面的前缀和里，不超过 x 的有几个
    auto count = [&](long long x) {
        int c = 0;
        for (int i = upper_bound(v.begin(), v.end(), x) - v.begin(); i > 0; i -= i & -i) c += t[i];
        return c;
    };
    for (long long x : s) {
        // 右头是 x，左头要在 x - upper 到 x - lower 之间
        ans += count(x - lower) - count(x - upper - 1);
        // 数完了，再把 x 放进去，给后面的用
        for (int i = lower_bound(v.begin(), v.end(), x) - v.begin() + 1; i <= m; i += i & -i) t[i]++;
    }
    return ans;
}
// ===== 提交区结束 =====

// 第二种写法：归并。s[l] 到 s[r] 里，数出来有几对，同时从小到大排好
int solve(vector<long long>& s, int l, int r, int lower, int upper) {
    if (l == r) return 0;
    int m = (l + r) / 2, ans = solve(s, l, m, lower, upper) + solve(s, m + 1, r, lower, upper);
    // 右边的 x 从小到大，左边能和它配对的，是 s[a] 到 s[b - 1]。x 越大，a 和 b 都只会往右
    for (int i = m + 1, a = l, b = l; i <= r; i++) {
        while (a <= m && s[a] < s[i] - upper) a++;
        while (b <= m && s[b] <= s[i] - lower) b++;
        ans += b - a;
    }
    inplace_merge(s.begin() + l, s.begin() + m + 1, s.begin() + r + 1);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, lower, upper;
    cin >> n >> lower >> upper;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int ans = countRangeSum(a, lower, upper);
    vector<long long> s(n + 1);
    for (int i = 1; i <= n; i++) s[i] = s[i - 1] + a[i - 1];
    assert(ans == solve(s, 0, n, lower, upper));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
