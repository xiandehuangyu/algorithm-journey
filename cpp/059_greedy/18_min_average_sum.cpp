// 把 n 个数分成正好 k 组，每组算平均值（向下取整），加起来最小是多少
// 对应原库：class091/Code04_SplitMinimumAverageSum.java
// 测试链接：无
//
// 输入：第一行 n k，第二行 n 个数
// 输出：最小的和
// 样例输入：
// 4 2
// 100 2 3 1
// 样例输出：
// 36

#include <bits/stdc++.h>
using namespace std;

long long minAverageSum(vector<int>& a, int k) {
    int n = a.size();
    sort(a.begin(), a.end());
    long long ans = 0, sum = 0;  // 10 万个 10 万，加起来有 100 亿，要用 long long（原库用的 int 会溢出）
    for (int i = 0; i < k - 1; i++) ans += a[i];  // 最小的 k-1 个，每个自己一组
    for (int i = k - 1; i < n; i++) sum += a[i];  // 剩下的都在一组，大的数被摊得最薄
    return ans + sum / (n - k + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minAverageSum(a, k) << "\n";
    return 0;
}
