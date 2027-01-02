// 两个数组，每次可以用 arr2 里的一个数（可以重复用），换掉 arr1 里的一个数。
// 要让 arr1 一个比一个大，最少换几次
// 对应原库：class087/Code04_MakeArrayStrictlyIncreasing.java
// 测试链接：https://leetcode.cn/problems/make-array-strictly-increasing/
//
// 输入：第一行 n m，第二行是 arr1，第三行是 arr2
// 输出：最少换几次，做不到就输出 -1
// 样例输入：
// 5 4
// 1 5 3 6 7
// 1 3 2 4
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：换了几次当下标，最后一个数当值
int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2) {
    const int INF = INT_MAX;  // 表示做不到。它比所有的数都大，后面什么都接不上，不用特别判断
    int n = arr1.size();
    sort(arr2.begin(), arr2.end());
    // dp[k]：看过的数已经一个比一个大，正好换了 k 次，最后一个数最小是多少。越小，后面越好接
    vector<int> dp(n + 1, INF);
    dp[0] = -1;  // 前面没有数，用 -1 表示，谁都能接上
    for (int x : arr1)
        for (int k = n; k >= 0; k--) {  // 要用上一轮的 dp[k - 1]，所以从大到小
            int now = dp[k] < x ? x : INF;  // 不换，要比前一个大
            if (k > 0) {                    // 换，选比前一个大的里面，最小的
                auto it = upper_bound(arr2.begin(), arr2.end(), dp[k - 1]);
                if (it != arr2.end()) now = min(now, *it);
            }
            dp[k] = now;
        }
    for (int k = 0; k <= n; k++)
        if (dp[k] != INF) return k;
    return -1;
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：只看没有换的数。提交时把 makeArrayIncreasing2 改名为 makeArrayIncreasing
int makeArrayIncreasing2(vector<int>& arr1, vector<int>& arr2) {
    const int INF = INT_MAX;
    // 前后各放一个一定不换的数，这样每一段要换的，都夹在两个没换的数中间
    vector<int> a = {-1};
    a.insert(a.end(), arr1.begin(), arr1.end());
    a.push_back(INF);
    sort(arr2.begin(), arr2.end());
    arr2.erase(unique(arr2.begin(), arr2.end()), arr2.end());  // 要一个比一个大，同样的数只能用一次
    int n = a.size();
    vector<int> small(n), notBig(n);  // arr2 里比 a[i] 小的有几个，不比 a[i] 大的有几个
    for (int i = 0; i < n; i++) {
        small[i] = lower_bound(arr2.begin(), arr2.end(), a[i]) - arr2.begin();
        notBig[i] = upper_bound(arr2.begin(), arr2.end(), a[i]) - arr2.begin();
    }
    vector<int> dp(n, INF);  // dp[i]：第 i 个没有换，到它为止都一个比一个大，最少换几次
    dp[0] = 0;
    for (int i = 1; i < n; i++)
        for (int j = 0; j < i; j++) {  // 前一个没有换的是 j，中间的全都换了
            int cnt = i - j - 1;       // 中间有几个
            // 比 a[j] 大、比 a[i] 小的数，要够用
            if (dp[j] != INF && a[j] < a[i] && small[i] - notBig[j] >= cnt) dp[i] = min(dp[i], dp[j] + cnt);
        }
    return dp[n - 1] == INF ? -1 : dp[n - 1];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    int ans = makeArrayIncreasing(a, b);
    assert(ans == makeArrayIncreasing2(a, b));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
