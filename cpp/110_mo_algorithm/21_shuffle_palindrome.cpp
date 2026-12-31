// 一个字符串，问 m 次：第 l 个到第 r 个字符里，有几段连着的，把里面的字符换换先后，就能变成回文
// 对应原库：class179/Code01_NiceDay1.java、class179/Code01_NiceDay2.java
// 测试链接：https://www.luogu.com.cn/problem/P3604
//
// 输入：第一行 n、m（最大都是 6 万）；第二行一个长 n 的字符串，全是小写字母；后面 m 行，每行 l、r
// 输出：每问一行，有几段
// 样例输入：
// 6 6
// zzqzzq
// 1 6
// 2 4
// 3 4
// 2 3
// 4 5
// 1 1
// 样例输出：
// 16
// 4
// 2
// 2
// 3
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 60005;

int n, m, B;
int s[N];  // s[i]：前 i 个字符里，每种字母出现了单数次还是双数次。单数次是 1，26 种字母正好 26 位
struct Ask {
    int l, r, id;
} q[N];
vector<int> to[N];  // to[v]：和第 v 种样子，最多差一位的，是哪几种。它自己也算
int cnt[N];
long long num, ans[N];

void add(int x) {
    for (int y : to[x]) num += cnt[y];
    cnt[x]++;
}

void del(int x) {
    cnt[x]--;
    for (int y : to[x]) num -= cnt[y];
}

bool before(const Ask& x, const Ask& y) {
    int p = x.l / B, t = y.l / B;
    if (p != t) return p < t;
    return p % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string str;
    cin >> n >> m >> str;
    vector<int> all{0};
    for (int i = 1; i <= n; i++) {
        s[i] = s[i - 1] ^ (1 << (str[i - 1] - 'a'));
        all.push_back(s[i]);
    }
    // 26 位的数有 6700 万种，可是出现过的，最多 6 万种。换成第几小，数组就小了
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    auto find = [&](int v) { return lower_bound(all.begin(), all.end(), v) - all.begin(); };
    for (int i = 0; i <= n; i++) s[i] = find(s[i]);
    // 谁和谁配得上，先找好。没有出现过的样子，不用放进来
    for (int v = 0; v < (int)all.size(); v++) {
        to[v].push_back(v);
        for (int b = 0; b < 26; b++) {
            int p = find(all[v] ^ (1 << b));
            if (p < (int)all.size() && all[p] == (all[v] ^ (1 << b))) to[v].push_back(p);
        }
    }
    for (int i = 0; i < m; i++) {
        cin >> q[i].l >> q[i].r;
        q[i].l--;  // 第 l 个到第 r 个，要用到 s[l - 1] 到 s[r]
        q[i].id = i;
    }
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 0, r = -1;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        while (l > x) add(s[--l]);
        while (r < y) add(s[++r]);
        while (l < x) del(s[l++]);
        while (r > y) del(s[r--]);
        ans[id] = num;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
