// n 个人，m 个项目，每人最多去一个，也可以不去。第 i 个项目去了 x 个人，每个人的票价是 max(K * x + B, 0)，K 是负数。
// 不管大家怎么选，都要付得起，最少准备多少钱（也就是最多会花多少钱）
// 对应原库：class091/Code03_GroupBuyTickets1.java、class091/Code03_GroupBuyTickets2.java
// 测试链接：https://www.luogu.com.cn/problem/P12331 （整个文件直接提交）
//
// 输入：第一行 n m，接下来 m 行，每行 K 和 B
// 输出：最少准备多少钱
// 样例输入：
// 4 2
// -4 10
// -2 7
// 样例输出：
// 12

#include <bits/stdc++.h>
using namespace std;

long long maxCost(int n, vector<pair<int, int>>& games) {
    // 去了 x 个人，一共花 x * (K * x + B)。再多一个人，多花 K * (2x + 1) + B，
    // 所以第 1 个人多花 K + B，以后每多一个人，多花的钱都比上一个少 2 * |K|
    priority_queue<pair<int, int>> heap;  // (再去一个人多花多少, K)，多的在上面
    for (auto [k, b] : games)
        if (k + b > 0) heap.push({k + b, k});
    long long ans = 0;  // 最多 10 万个人，每人 10 万，有 100 亿
    while (n-- && !heap.empty()) {
        auto [add, k] = heap.top();  // 一个人一个人地选，每次去多花最多的那个项目
        heap.pop();
        ans += add;
        if (add + 2 * k > 0) heap.push({add + 2 * k, k});  // 再去人，钱反而变少，就不放回去了
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> a(m);
    for (auto& [k, b] : a) cin >> k >> b;
    cout << maxCost(n, a) << "\n";
    return 0;
}
