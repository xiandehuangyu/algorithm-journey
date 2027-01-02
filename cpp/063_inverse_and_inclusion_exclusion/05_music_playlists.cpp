// 有 n 首歌，要排一个长度是 goal 的歌单。每首歌至少放一次；同一首歌，中间要隔至少 k 首别的歌。
// 有几种歌单？对 10^9+7 取余
// 对应原库：class099/Code06_NumberOfMusicPlaylists.java
// 测试链接：https://leetcode.cn/problems/number-of-music-playlists/
//
// 输入：n goal k（0 <= k < n <= goal <= 100）
// 输出：几种歌单
// 样例输入：
// 2 3 0
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
typedef long long ll;
const ll MOD = 1e9 + 7;
static const int N = 100;
ll fac[N + 1], inv[N + 1];

ll power(ll a, ll b) {
    ll ans = 1;
    for (; b > 0; b >>= 1) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
    }
    return ans;
}

int numMusicPlaylists(int n, int goal, int k) {
    fac[0] = 1;
    for (int i = 1; i <= N; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[N] = power(fac[N], MOD - 2);
    for (int i = N; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;

    ll ans = 0;
    // 不许用其中的 i 首，只剩 m 首可以用。m 不超过 k 的时候，放完 k 首就没有歌可以放了，是 0 种，不用算
    for (int i = 0; n - i > k; i++) {
        ll m = n - i;
        // 只管"隔 k 首"，不管"至少放一次"，有几种：
        // 前 k 首都不能一样，是 m × (m - 1) × …… × (m - k + 1)，也就是 m! ÷ (m - k)!；
        // 后面每一首，都不能和刚放的 k 首一样，有 m - k 种，一共 goal - k 首
        ll cur = fac[m] * inv[m - k] % MOD * power(m - k, goal - k) % MOD;
        // 从 n 首里选 i 首不许用，有 C(n, i) 种
        cur = cur * (fac[n] * inv[i] % MOD * inv[n - i] % MOD) % MOD;
        ans += i % 2 == 0 ? cur : MOD - cur;  // 一加一减。减 cur，就是加 MOD - cur，不会变成负数
    }
    return ans % MOD;
}
// ===== 提交区结束 =====

int main() {
    int n, goal, k;
    cin >> n >> goal >> k;
    cout << numMusicPlaylists(n, goal, k) << "\n";
    return 0;
}
