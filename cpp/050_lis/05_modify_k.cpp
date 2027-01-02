// 可以把连续的 k 个数，全部改成同一个任意的数，只能做一次。改完以后，最长不下降子序列最长是多少
// 对应原库：class072/Code05_LongestNoDecreaseModifyKSubarray.java
// 测试链接：https://www.luogu.com.cn/problem/P8776 （整个文件直接提交）
//
// 输入：第一行 n k，第二行 n 个数
// 输出：最长的长度
// 样例输入：
// 5 1
// 1 4 2 8 5
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    if (k >= n) {  // 全部改成一样的
        cout << n << "\n";
        return 0;
    }

    // from[i]：必须以第 i 个开头，往右最长不下降的长度。
    // 从右往左看，就是必须以第 i 个结尾、一个比一个小（可以相等）。再加上负号，又变成了不下降
    vector<int> from(n), ends;
    for (int i = n - 1; i >= 0; i--) {
        int p = upper_bound(ends.begin(), ends.end(), -a[i]) - ends.begin();
        if (p == (int)ends.size()) ends.push_back(-a[i]);
        else ends[p] = -a[i];
        from[i] = p + 1;  // 放在位置 p，说明以它结尾，长度是 p + 1
    }

    ends.clear();
    int ans = 0;
    // 改的 k 个是 i 到 j - 1，它们右边的第一个是 j。此时 ends 里是 0 到 i - 1 的
    for (int i = 0, j = k; j < n; i++, j++) {
        // 把这 k 个都改成 a[j]，一定可以接上 a[j]。左边的，最后一个不能超过 a[j]
        int lft = upper_bound(ends.begin(), ends.end(), a[j]) - ends.begin();
        ans = max(ans, lft + k + from[j]);
        int p = upper_bound(ends.begin(), ends.end(), a[i]) - ends.begin();
        if (p == (int)ends.size()) ends.push_back(a[i]);
        else ends[p] = a[i];
    }
    ans = max(ans, (int)ends.size() + k);  // 改的是最后 k 个，右边没有了，改成很大的数就行
    cout << ans << "\n";
    return 0;
}
