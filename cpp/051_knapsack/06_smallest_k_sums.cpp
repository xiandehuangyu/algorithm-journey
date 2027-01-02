// n 个数，都不是负数。所有的子序列（包括空的）都求一个和，从小到大排，输出最小的 k 个
// 对应原库：class073/Code06_TopKMinimumSubsequenceSum.java
// 测试链接：无
//
// 输入：第一行 n k（1 到 100000，保证子序列至少有 k 个），第二行 n 个数（0 到 1000000）
// 输出：最小的 k 个和，从小到大
// 样例输入：
// 3 6
// 1 2 4
// 样例输出：
// 0 1 2 3 4 5

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    sort(a.begin(), a.end());
    cout << 0;  // 最小的一定是空的
    // 小根堆，每个元素是（和，最右边选了第几个）
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
    heap.push({a[0], 0});
    for (int i = 1; i < k; i++) {
        auto [sum, r] = heap.top();
        heap.pop();
        cout << " " << sum;
        if (r + 1 < n) {
            heap.push({sum + a[r + 1], r + 1});         // 后面再加上一个
            heap.push({sum - a[r] + a[r + 1], r + 1});  // 最右边的，换成下一个
        }
    }
    cout << "\n";
    return 0;
}
