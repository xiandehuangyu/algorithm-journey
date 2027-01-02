// 1 到 n 的所有排列，从小到大排好。给出其中一个，打印它后面的第 m 个
// 对应原库：class146/Code02_InverseCantorExpansion.java
// 测试链接：https://www.luogu.com.cn/problem/U72177
//
// 输入：第一行 n（最大 10^5）；第二行 m（最大 10^15）；第三行一个排列。保证后面有 m 个
// 输出：后面的第 m 个排列
// 样例输入：
// 5
// 3
// 1 2 3 4 5
// 样例输出：
// 1 2 4 5 3

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;

int n;
ll m;
int tree[N];
ll d[N];  // d[i]：第 i 个数后面，有几个比它小。它就是"第 i 位"，从 0 到 n - i

int sum(int i) {
    int ans = 0;
    for (; i > 0; i -= i & -i) ans += tree[i];
    return ans;
}

void add(int i, int v) {
    for (; i <= n; i += i & -i) tree[i] += v;
}

// 没用过的数里，第 k 小的是几。大步先跳，小步后跳：这一步跳过去的数，不够 k 个，就跳
int kth(int k) {
    int x = 0;
    for (int step = 1 << 16; step > 0; step >>= 1)
        if (x + step <= n && tree[x + step] < k) {
            x += step;     // 第 x + step 格，正好管 x + 1 到 x + step 这一段
            k -= tree[x];  // 跳过去的，都比要找的小
        }
    return x + 1;  // 1 到 x 都不够，再多一个就够了
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) tree[i] = i & -i;  // 都没用过
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        d[i] = sum(x - 1);
        add(x, -1);
    }
    // 最后一位加 m，再往前进位。第 i 位有 n - i + 1 种，满 n - i + 1 就进 1
    d[n] += m;
    for (int i = n; i > 1; i--) {
        d[i - 1] += d[i] / (n - i + 1);
        d[i] %= n - i + 1;
    }
    // 变回排列：第 i 位是 d[i]，就是没用过的数里，第 d[i] + 1 小的
    for (int i = 1; i <= n; i++) tree[i] = i & -i;
    for (int i = 1; i <= n; i++) {
        int x = kth(d[i] + 1);
        add(x, -1);
        cout << x << (i == n ? "\n" : " ");
    }
    return 0;
}
