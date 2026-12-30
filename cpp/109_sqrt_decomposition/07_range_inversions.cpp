// 1 到 n 排成一行，每个数正好一次。m 次问：第 l 个到第 r 个里面，有几对"左边的比右边的大"
// 对应原库：class173/Code04_Inversion1.java、class173/Code04_Inversion2.java
// 测试链接：https://www.luogu.com.cn/problem/P5046
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数；后面 m 行，每行两个数。
//       这两个数，都要先异或上一次的答案，才是真正的 l、r（第一次的时候，上一次的答案是 0）
// 输出：每问一行，有几对
// 样例输入：
// 4 1
// 1 4 2 3
// 2 4
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 330, K = N / B + 2;

int n, m;
int a[N];
int cnt[K][N];      // cnt[k][v]：前 k 块里，不超过 v 的有几个
int pre[N];         // pre[i]：从这一块的开头，到第 i 个，里面有几对
int suf[N];         // suf[i]：从第 i 个，到这一块的末尾，里面有几对
int ord[N];         // 每一块里的位置，按数从小到大排好
long long f[K][K];  // f[x][y]：第 x 块到第 y - 1 块里，有几对

// 前一个数在第 x 块的 l1 到 r1 里，后一个数在第 y 块的 l2 到 r2 里，有几对。x 和 y 可以是同一块
int cross(int x, int l1, int r1, int y, int l2, int r2) {
    int ans = 0, c = 0;
    int j = y * B, e = min(n, j + B);
    for (int i = x * B; i < min(n, x * B + B); i++) {  // 前面的数，从小到大一个一个来
        int p = ord[i];
        if (p < l1 || p > r1) continue;
        for (; j < e && a[ord[j]] < a[p]; j++)  // 后面比它小的，都数进来。下一个更大，不用从头数
            c += l2 <= ord[j] && ord[j] <= r2;
        ans += c;
    }
    return ans;
}

void prepare() {
    int last = (n - 1) / B;
    for (int k = 0; k <= last; k++) {
        int l = k * B, r = min(n, l + B);
        for (int i = l; i < r; i++) {
            ord[i] = i;
            cnt[k + 1][a[i]]++;
        }
        sort(ord + l, ord + r, [](int i, int j) { return a[i] < a[j]; });
        for (int i = l + 1; i < r; i++) {
            pre[i] = pre[i - 1];
            for (int j = l; j < i; j++) pre[i] += a[j] > a[i];
        }
        for (int i = r - 2; i >= l; i--) {
            suf[i] = suf[i + 1];
            for (int j = i + 1; j < r; j++) suf[i] += a[i] > a[j];
        }
    }
    for (int k = 1; k <= last; k++) {
        int s = 0;  // 第 k - 1 块里，不超过 v 的有几个
        for (int v = 1; v <= n; v++) {
            s += cnt[k][v];
            cnt[k][v] = cnt[k - 1][v] + s;
        }
    }
    for (int x = 0; x <= last; x++)
        for (int y = x; y < last; y++) {
            // 多了第 y 块：它自己里面有几对，再加上前一个数在第 x 块到第 y - 1 块里的
            long long s = pre[y * B + B - 1];
            for (int i = y * B; i < y * B + B; i++) s += (y - x) * B - (cnt[y][a[i]] - cnt[x][a[i]]);
            f[x][y + 1] = f[x][y] + s;
        }
}

long long ask(int l, int r) {
    int x = l / B, y = r / B;
    if (x == y) {  // 在同一块：从开头到 r 的，减掉前一个数在 l 前面的
        if (l == x * B) return pre[r];
        return pre[r] - pre[l - 1] - cross(x, x * B, l - 1, x, l, r);
    }
    x++;                                             // 中间整的块，是第 x 块到第 y - 1 块
    long long ans = f[x][y] + suf[l] + pre[r];       // 三段里面，各自有几对
    ans += cross(x - 1, l, x * B - 1, y, y * B, r);  // 前一个在左边零散的里，后一个在右边零散的里
    for (int i = l; i < x * B; i++)                  // 前一个在左边零散的里，后一个在中间
        ans += cnt[y][a[i]] - cnt[x][a[i]];
    for (int i = y * B; i <= r; i++)  // 前一个在中间，后一个在右边零散的里
        ans += (y - x) * B - (cnt[y][a[i]] - cnt[x][a[i]]);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    prepare();
    long long ans = 0;  // 答案最大大约 50 亿，int 放不下
    while (m--) {
        long long l, r;
        cin >> l >> r;
        ans = ask((l ^ ans) - 1, (r ^ ans) - 1);
        cout << ans << "\n";
    }
    return 0;
}
