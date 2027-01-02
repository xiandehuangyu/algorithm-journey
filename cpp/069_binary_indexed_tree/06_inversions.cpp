// 前面的数比后面的大，就叫一个逆序对。一共有几个？
// 对应原库：class109/Code01_NumberOfReversePair1.java、class109/Code01_NumberOfReversePair2.java
// 测试链接：https://www.luogu.com.cn/problem/P1908
//
// 输入：第一行 n（最大 500000）；第二行 n 个数，每个不超过 10^9
// 输出：逆序对的个数，最多约 1250 亿
// 样例输入：
// 5
// 30 10 40 20 10
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
int n, m;
int a[N], b[N], h[N];
int t[N];

void add(int i, int v) {
    for (; i <= m; i += i & -i) t[i] += v;
}

int sum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

// 写法 1：树状数组。下标是"数值"，t 里放的是每个数值出现过几次
ll byTree() {
    // 离散化：数值最大 10^9，开不了这么大的数组。只关心谁大谁小，所以换成"第几小"
    copy(a + 1, a + n + 1, b + 1);
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    ll ans = 0;
    for (int i = n; i >= 1; i--) {  // 从右往左，走到 i 的时候，在里面的都是 i 右边的
        int x = lower_bound(b + 1, b + m + 1, a[i]) - b;
        ans += sum(x - 1);  // 右边有几个比它小的
        add(x, 1);
    }
    return ans;
}

// 写法 2：归并排序，顺便数。讲解在第 11 章
ll byMerge(int l, int r) {
    if (l >= r) return 0;
    int mid = (l + r) / 2;
    ll ans = byMerge(l, mid) + byMerge(mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid || j <= r) {
        if (j > r || (i <= mid && a[i] <= a[j])) {
            ans += j - mid - 1;  // 右边已经放好的，都比 a[i] 小
            h[k++] = a[i++];
        } else {
            h[k++] = a[j++];
        }
    }
    copy(h + l, h + r + 1, a + l);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    ll ans = byTree();
    assert(ans == byMerge(1, n));  // 两种写法对一对
    cout << ans << "\n";
    return 0;
}
