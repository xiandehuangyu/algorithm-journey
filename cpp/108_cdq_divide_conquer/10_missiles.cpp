// n 枚导弹一枚一枚地来，每枚有高度和速度。拦下一枚以后，再拦的，高度和速度都不能比它大。要拦得最多。
// 拦得最多的方案可能有很多种，会随便选一种。打印最多几枚，还有每一枚被拦下来的概率
// 对应原库：class171/Code04_Interceptor1.java、class171/Code04_Interceptor2.java
// 测试链接：https://www.luogu.com.cn/problem/P2487
//
// 输入：第一行 n（最大 5 万）；后面 n 行，每行 h、v：高度和速度（1 到 10^9）
// 输出：第一行，最多拦几枚；第二行 n 个小数，每一枚被拦下来的概率，保留 5 位
// 样例输入：
// 4
// 3 30
// 4 40
// 6 60
// 3 30
// 样例输出：
// 2
// 0.33333 0.33333 0.33333 1.00000

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, s;
int h[N], v[N], id[N];
struct Best {
    int len;     // 最多几枚
    double cnt;  // 有几种方案。可能有很多很多种，题目保证 double 放得下
} f[N], g[N], t[N];

// 两边都是"最多几枚、几种"，合在一起
void upd(Best& a, const Best& b) {
    if (b.len > a.len) a = b;
    else if (b.len == a.len) a.cnt += b.cnt;
}

void add(int p, const Best& x) {
    for (; p <= s; p += p & -p) upd(t[p], x);
}

void clear(int p) {
    for (; p <= s; p += p & -p) t[p] = {0, 0};
}

Best ask(int p) {
    Best x = {0, 0};
    for (; p; p -= p & -p) upd(x, t[p]);
    return x;
}

// 算 f[l] 到 f[r]：拦了第 i 枚，而且它是最后一枚，最多几枚、几种
void cdq(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    iota(id + l, id + r + 1, l);
    auto high = [](int i, int j) { return h[i] > h[j]; };  // 高的排前面
    sort(id + l, id + mid + 1, high);
    sort(id + mid + 1, id + r + 1, high);
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        int y = id[j];
        for (; i <= mid && h[id[i]] >= h[y]; i++) add(v[id[i]], f[id[i]]);
        Best x = ask(v[y]);
        upd(f[y], {x.len + 1, x.cnt});
    }
    while (i > l) clear(v[id[--i]]);
    cdq(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> h[i] >> v[i];
    // 速度换成"第几快"：最快的是 1。这样"速度不比它小"，就是"编号不比它大"
    vector<int> vs(v + 1, v + n + 1);
    sort(vs.begin(), vs.end(), greater<int>());
    vs.erase(unique(vs.begin(), vs.end()), vs.end());
    s = vs.size();
    for (int i = 1; i <= n; i++)
        v[i] = lower_bound(vs.begin(), vs.end(), v[i], greater<int>()) - vs.begin() + 1;
    fill(f + 1, f + n + 1, Best{1, 1});
    cdq(1, n);
    copy(f + 1, f + n + 1, g + 1);  // g[i]：第 i 枚是最后一枚
    // 再算第 i 枚是第一枚的。从后往前看，高度和速度就反过来，越来越大；
    // 把顺序、高度、速度都倒过来，就又变回了同一个问题
    reverse(h + 1, h + n + 1);
    reverse(v + 1, v + n + 1);
    for (int i = 1; i <= n; i++) h[i] = -h[i], v[i] = s + 1 - v[i];
    fill(f + 1, f + n + 1, Best{1, 1});
    cdq(1, n);
    reverse(f + 1, f + n + 1);  // f[i]：第 i 枚是第一枚
    Best all = {0, 0};
    for (int i = 1; i <= n; i++) upd(all, g[i]);
    cout << all.len << "\n" << fixed << setprecision(5);
    for (int i = 1; i <= n; i++) {
        bool on = g[i].len + f[i].len - 1 == all.len;  // 它自己在两边都算了一次，减掉 1
        cout << (on ? g[i].cnt * f[i].cnt / all.cnt : 0) << " \n"[i == n];
    }
    return 0;
}
