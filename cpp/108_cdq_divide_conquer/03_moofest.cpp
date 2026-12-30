// n 头牛站在一条直线上。两头牛聊天的音量，是 max(两头牛的听力) * 两头牛的距离。每两头都聊一次，音量加起来是多少
// 对应原库：class171/Code01_MooFest1.java、class171/Code01_MooFest2.java
// 测试链接：https://www.luogu.com.cn/problem/P5094
//
// 输入：第一行 n（最大 20 万）；后面 n 行，每行 v、x：一头牛的听力和位置（1 到 5 万）
// 输出：总和，对 998244353 取余
// 样例输入：
// 4
// 3 1
// 2 5
// 2 6
// 4 3
// 样例输出：
// 57

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, MOD = 998244353;

int n;
struct Cow {
    int v, x;
} a[N];
long long ans;

bool byX(const Cow& p, const Cow& q) { return p.x < q.x; }

// 进来的时候，a[l] 到 a[r] 按听力排着；出去的时候，变成按位置排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边挑一头，右半边挑一头：右边那头的听力更大（或者一样），所以 max 就是右边那头的 v
    int i = l;
    long long L = 0, R = 0;  // 左半边的牛里，站在 x 左边的，位置加起来是 L；站在右边的，加起来是 R
    for (int k = l; k <= mid; k++) R += a[k].x;
    for (int j = mid + 1; j <= r; j++) {
        long long x = a[j].x;
        for (; i <= mid && a[i].x <= x; i++) L += a[i].x, R -= a[i].x;
        // 左边有 i - l 头，右边有 mid + 1 - i 头。d 是到它们的距离，加起来
        long long d = (x * (i - l) - L) + (R - x * (mid + 1 - i));
        ans = (ans + d * a[j].v) % MOD;  // d 最大 10^10，乘 5 万，long long 放得下
    }
    inplace_merge(a + l, a + mid + 1, a + r + 1, byX);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i].v >> a[i].x;
    sort(a + 1, a + n + 1, [](const Cow& p, const Cow& q) { return p.v < q.v; });
    cdq(1, n);
    cout << ans << "\n";
    return 0;
}
