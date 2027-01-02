// 一排珠子，按顺序分成 k 段，一段的价格是第一个加最后一个。所有段加起来，最多和最少差多少
// 对应原库：class128/Code06_MarblesInBags.java
// 测试链接：https://leetcode.cn/problems/put-marbles-in-bags/
//
// 输入：第一行 n k；第二行 n 个数，每个珠子多重
// 输出：最多的减最少的
// 样例输入：
// 4 2
// 1 3 5 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long putMarbles(vector<int>& weights, int k) {
    // 在 i 和 i + 1 中间隔开，i 是一段的最后一个，i + 1 是一段的第一个，这两个都要加
    vector<int> cut;  // 每个数最大 10 亿，两个加起来，int 放得下
    for (int i = 0; i + 1 < (int)weights.size(); i++) cut.push_back(weights[i] + weights[i + 1]);
    sort(cut.begin(), cut.end());
    long long ans = 0;
    // 选 k - 1 个地方隔开。第一个和最后一个珠子，怎么分都要加，减掉就没有了，不用管
    for (int i = 0; i < k - 1; i++) ans += cut[cut.size() - 1 - i] - cut[i];
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> w(n);
    for (int& x : w) cin >> x;
    cout << putMarbles(w, k) << "\n";
    return 0;
}
