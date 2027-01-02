// 1 到 n 里正好选 k 个数，让选出来的和、剩下的和，相差不超过 1。写出选了哪些
// 对应原库：class087/Code02_PickNumbersClosedSum.java
// 测试链接：无
//
// 输入：n k
// 输出：选的数，从小到大（有好几种时，任意一种）；做不到，输出 -1
// 样例输入：
// 7 4
// 样例输出：
// 1 2 4 7

#include <bits/stdc++.h>
using namespace std;

// 1 到 n 里正好选 k 个，加起来正好是 sum。做不到就返回空的
vector<int> pick(long long sum, int n, int k) {
    // 最小的选法是 1 到 k。用 1LL 开头，不然 n 是 100 万时，乘起来超出 int（原库的 Java 版没有注意）
    long long low = 1LL * k * (k + 1) / 2;
    int range = n - k;  // 从最小的选法开始，每个数最多能加 n - k
    if (sum < low || sum > low + 1LL * k * range) return {};
    vector<int> ans(k);
    iota(ans.begin(), ans.end(), 1);
    long long need = sum - low;  // 还差多少
    for (int i = k - 1; i >= 0 && need > 0; i--) {  // 从最大的开始加，能加多少加多少，前面的给它让出了位置
        int add = min<long long>(need, range);
        ans[i] += add;
        need -= add;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    long long sum = 1LL * n * (n + 1) / 2;
    vector<int> ans = pick(sum / 2, n, k);
    // 总和是奇数时，选出来的可以比剩下的多 1，也可以少 1，两种都要试
    if (ans.empty() && sum % 2 == 1) ans = pick(sum / 2 + 1, n, k);
    if (ans.empty()) cout << -1;
    for (int x : ans) cout << x << " ";
    cout << "\n";
    return 0;
}
