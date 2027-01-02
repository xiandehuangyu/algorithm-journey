// 必须删掉一个数，然后在剩下的数组里，找长度正好是 k 的一段，加起来最大是多少
// 对应原库：class071/Code06_DeleteOneNumberLengthKMaxSum.java
// 测试链接：无
//
// 输入：第一行 n k（1 到 100000），第二行 n 个数（-10000 到 10000）
// 输出：最大的和。如果删掉一个以后，不够 k 个，输出 0
// 样例输入：
// 5 2
// 1 5 -3 4 2
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    if (n <= k) {
        cout << 0 << "\n";
        return 0;
    }
    // 长度 k 加上删掉的那一个，是原来数组里连续的 k + 1 个。
    // 所以在每个长度 k + 1 的窗口里，去掉最小的，就是最大的
    deque<int> q;  // 单调队列，存下标，对应的数从小到大，最前面就是窗口里最小的
    int sum = 0, ans = INT_MIN;
    for (int i = 0; i < n; i++) {
        sum += a[i];
        while (!q.empty() && a[q.back()] >= a[i]) q.pop_back();
        q.push_back(i);
        if (i < k) continue;  // 窗口还不够 k + 1 个
        ans = max(ans, sum - a[q.front()]);
        // 窗口最左边的数是 i - k，下一步它就要离开了
        if (q.front() == i - k) q.pop_front();
        sum -= a[i - k];
    }
    cout << ans << "\n";
    return 0;
}
