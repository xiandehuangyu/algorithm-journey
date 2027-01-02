// n 个箱子，按顺序送到各自的码头。一辆车，一次最多装 maxBoxes 个，总重量最多 maxWeight，也要按顺序装
// 从仓库开到第一个码头，算一趟；挨着的两个箱子，码头不一样，要开一趟；送完一车，回仓库，又是一趟。最少几趟
// 对应原库：class130/Code08_DeliveringBoxes.java
// 测试链接：https://leetcode.cn/problems/delivering-boxes-from-storage-to-ports/
//
// 输入：第一行 n maxBoxes maxWeight；接着 n 行，每个箱子的码头和重量。都不超过 10 万，每个箱子都装得下
// 输出：最少几趟
// 样例输入：
// 5 3 6
// 1 2
// 3 3
// 3 1
// 3 1
// 2 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int boxDelivering(vector<vector<int>>& boxes, int portsCount, int maxBoxes, int maxWeight) {
    (void)portsCount;  // 用不上
    int n = boxes.size();
    vector<long long> w(n + 1);  // 前 i 个箱子的总重量
    vector<int> d(n + 1);        // d[i]：从第 1 个箱子送到第 i 个，中间换了几次码头
    for (int i = 1; i <= n; i++) {
        w[i] = w[i - 1] + boxes[i - 1][1];
        d[i] = d[i - 1] + (i > 1 && boxes[i - 1][0] != boxes[i - 2][0]);
    }
    vector<int> f(n + 1);  // f[i]：送完前 i 个，回到仓库，最少几趟
    vector<int> q(n + 1);  // 单调队列，存前面几车一共送了几个。从头到尾，val 越来越大
    // 最后一车送第 j + 1 到第 i 个：去 1 趟，中间 d[i] - d[j + 1] 趟，回来 1 趟。和 j 有关的放在一起，就是它
    auto val = [&](int j) { return f[j] - d[j + 1]; };
    int h = 0, t = 0;
    for (int i = 1; i <= n; i++) {
        while (h < t && val(q[t - 1]) >= val(i - 1)) t--;
        q[t++] = i - 1;
        // 一车装不下的，从队头去掉。i 往右，只会更装不下，所以去掉的不用再放回来
        while (i - q[h] > maxBoxes || w[i] - w[q[h]] > maxWeight) h++;
        f[i] = val(q[h]) + d[i] + 2;
    }
    return f[n];
}
// ===== 提交区结束 =====

// 原库的写法，不用队列，只记最后一车从哪里开始
int boxDelivering2(vector<vector<int>>& boxes, int maxBoxes, int maxWeight) {
    int n = boxes.size(), trip = 1;  // 最后一车是第 l + 1 到第 i 个，要 trip 趟
    long long weight = 0;
    vector<int> f(n + 1);
    for (int i = 1, l = 0; i <= n; i++) {
        weight += boxes[i - 1][1];
        trip += i == 1 || boxes[i - 1][0] != boxes[i - 2][0];
        // 装不下，最左边的箱子只能让给前面的车
        // 让给前面，前面的趟数一点也没有增加，那让了也不会更差
        while (i - l > maxBoxes || weight > maxWeight || (l + 1 < i && f[l] == f[l + 1])) {
            weight -= boxes[l][1];
            trip -= boxes[l][0] != boxes[l + 1][0];
            l++;
        }
        f[i] = f[l] + trip;
    }
    return f[n];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, a, b;
    cin >> n >> a >> b;
    vector<vector<int>> boxes(n, vector<int>(2));
    for (auto& x : boxes) cin >> x[0] >> x[1];
    int ans = boxDelivering(boxes, n, a, b);
    assert(ans == boxDelivering2(boxes, a, b));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
