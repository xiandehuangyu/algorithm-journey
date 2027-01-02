// 每一段连续的数，算 总和 × 最小值。所有的段加起来，除以 10 亿零 7 的余数是多少
// 对应原库：class130/Code06_SumOfTotalStrength.java
// 测试链接：https://leetcode.cn/problems/sum-of-total-strength-of-wizards/
//
// 输入：第一行 n；第二行 n 个数。n 最大 10 万，每个数最大 10 亿
// 输出：余数
// 样例输入：
// 4
// 1 3 1 2
// 样例输出：
// 44

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int totalStrength(vector<int>& strength) {
    const int MOD = 1e9 + 7;
    int n = strength.size();
    // s[i]：前 i 个数的和。ss[i]：s[0] 加到 s[i - 1]，就是前缀和的前缀和
    vector<long long> s(n + 1), ss(n + 2);
    for (int i = 1; i <= n; i++) s[i] = (s[i - 1] + strength[i - 1]) % MOD;
    for (int i = 1; i <= n + 1; i++) ss[i] = (ss[i - 1] + s[i - 1]) % MOD;
    vector<int> st = {0};  // 单调栈，存第几个数，从底到顶越来越大。最下面放一个 0，左边没有更小的，就停在这里
    long long ans = 0;
    for (int r = 1; r <= n + 1; r++) {  // 最后多走一步，把栈里剩下的都拿出来
        while (st.size() > 1 && (r > n || strength[st.back() - 1] >= strength[r - 1])) {
            int m = st.back();
            st.pop_back();
            int l = st.back();
            // 最小值是第 m 个的段，左头是 l + 1 到 m，右头是 m 到 r - 1
            // 一段的和，是 s[右头] - s[左头 - 1]。每个右头用了 m - l 次，每个左头用了 r - m 次
            long long sum = (ss[r] - ss[m]) * (m - l) - (ss[m] - ss[l]) * (r - m);
            ans = (ans + sum % MOD * strength[m - 1]) % MOD;
        }
        st.push_back(r);
    }
    return (ans + MOD) % MOD;  // 减过，可能是负数
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << totalStrength(a) << "\n";
    return 0;
}
