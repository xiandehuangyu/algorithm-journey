// 写出最长递增子序列。有好几个时，要字典序最小的（先比第一个数，越小越好，一样再比第二个）
// 对应原库：class086/Code03_LIS.java
// 测试链接：https://www.nowcoder.com/practice/30fb9b3cab9742ecae9acda1c75bf927 （整个文件直接提交）
//          https://www.luogu.com.cn/problem/T386911 （一样的题）
//
// 输入：第一行 n，第二行 n 个数
// 输出：最长递增子序列
// 样例输入：
// 9
// 2 1 5 3 6 4 8 9 7
// 样例输出：
// 1 3 4 8 9

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), dp(n);  // dp[i]：必须以第 i 个开头，最长多长
    for (int& x : a) cin >> x;
    // 从右往左看，要一个比一个小。取相反数，就是一个比一个大，和第 50 章一样
    vector<int> ends;
    for (int i = n - 1; i >= 0; i--) {
        int p = lower_bound(ends.begin(), ends.end(), -a[i]) - ends.begin();
        if (p == (int)ends.size()) ends.push_back(-a[i]);
        else ends[p] = -a[i];
        dp[i] = p + 1;
    }
    int len = ends.size();
    vector<int> ans(len, INT_MAX);  // INT_MAX 表示还没有
    for (int i = 0; i < n; i++) {
        int p = len - dp[i];  // 后面还有 dp[i] - 1 个，所以它只能是答案里的第 p 个
        // 能接在前一个后面，就直接换上。不用比大小：dp 一样的，后来的一定不会更大
        if (p == 0 || ans[p - 1] < a[i]) ans[p] = a[i];
    }
    for (int x : ans) cout << x << " ";
    cout << "\n";
    return 0;
}
