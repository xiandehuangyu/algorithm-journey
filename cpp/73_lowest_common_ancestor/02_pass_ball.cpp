// n 个人传球，编号 0 到 n - 1。i 拿到球，一定传给 receiver[i]，可以是自己。选一个人开始，一共传 k 次。
// 得分是每次拿着球的人的编号，加起来（开始的人也算，拿到几次就算几次）。得分最大是多少？
// 对应原库：class119/Code04_PassingBallMaximizeValue.java
// 测试链接：https://leetcode.cn/problems/maximize-value-of-function-in-a-ball-passing-game/
//
// 输入：第一行 n（最大 10^5）、k（最大 10^10）；第二行是 receiver
// 输出：最大的得分
// 样例输入：
// 5 3
// 1 1 1 2 3
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long getMaxFunctionValue(vector<int>& receiver, long long k) {
    int n = receiver.size();
    // to[i]：从 i 开始，传 1、2、4、8……次以后，到谁手里。sum[i]：这几次接到球的人，编号的和，不算 i 自己
    vector<int> to = receiver, to2(n), at(n);  // at[i]：一开始在 i 手里的球，现在到了谁手里
    vector<long long> sum(receiver.begin(), receiver.end()), sum2(n), ans(n);
    for (int i = 0; i < n; i++) at[i] = ans[i] = i;
    // 每个人都传 k 次，次数一样，所以不用把每一层都存着，用完一层，就把它变成下一层
    for (; k; k >>= 1) {
        if (k & 1)
            for (int i = 0; i < n; i++) {
                ans[i] += sum[at[i]];  // 要先加，再传。传完以后，at[i] 就变了
                at[i] = to[at[i]];
            }
        // 次数翻倍：先传一半，到了 to[i] 手里，再从 to[i] 开始传一半
        for (int i = 0; i < n; i++) {
            sum2[i] = sum[i] + sum[to[i]];
            to2[i] = to[to[i]];
        }
        swap(sum, sum2);
        swap(to, to2);
    }
    return *max_element(ans.begin(), ans.end());
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    cin >> n >> k;
    vector<int> receiver(n);
    for (int& x : receiver) cin >> x;
    cout << getMaxFunctionValue(receiver, k) << "\n";
    return 0;
}
