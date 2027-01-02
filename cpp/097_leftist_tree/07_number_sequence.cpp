// 给一个长度是 n 的序列 t，找一个递增的序列 z（后一个一定比前一个大），
// 让 |t1 - z1| + |t2 - z2| + … + |tn - zn| 最小。打印这个最小值，再打印 z，有很多种打印哪种都行
// 对应原库：class154/Code05_NumberSequence1.java、class154/Code05_NumberSequence2.java
// 测试链接：https://www.luogu.com.cn/problem/P4331
//
// 输入：第一行 n（最大 10^6）。后面 n 行，每行一个数（0 到 2×10^9）
// 输出：第一行是最小值，后面 n 行是 z
// 样例输入：
// 7
// 9
// 4
// 8
// 20
// 14
// 15
// 18
// 样例输出：
// 13
// 3
// 4
// 8
// 13
// 14
// 15
// 18
// （题面给的是另一种：6 7 8 13 14 15 18，加起来也是 13）

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1000005;

int val[N];  // t[i] - i。最小 -10^6，最大 2×10^9，int 放得下
int ls[N], rs[N], dist[N];
// 分成一段一段，每一段的 z（减过 i 的）是同一个数。第 k 段：
int from[N];  // 从第几个数开始，到下一段的前面为止
int root[N];  // 大根堆的头。堆里只留这一段里较小的一半，所以头就是正中间的数

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] < val[j]) swap(i, j);
    rs[i] = merge(rs[i], j);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    return i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
        val[i] -= i;  // 减去 i，"后一个一定更大"就变成了"后一个不能更小"
    }
    dist[0] = -1;
    for (int i = 1; i <= n; i++) {
        from[++top] = i, root[top] = i;  // 第 i 个数先自己一段
        // 前一段的数更大，不行，两段合成一段
        while (top > 1 && val[root[top - 1]] > val[root[top]]) {
            int a = from[top] - from[top - 1], b = i - from[top] + 1;  // 两段的长度
            top--;
            int h = merge(root[top], root[top + 1]);
            if (a % 2 && b % 2) h = merge(ls[h], rs[h]);  // 两段都是奇数，一共多留了一个，去掉最大的
            root[top] = h;
        }
    }
    from[top + 1] = n + 1;
    ll sum = 0;
    for (int k = 1; k <= top; k++)
        for (int i = from[k]; i < from[k + 1]; i++) sum += abs((ll)val[root[k]] - val[i]);
    cout << sum << "\n";
    for (int k = 1; k <= top; k++)
        for (int i = from[k]; i < from[k + 1]; i++) cout << val[root[k]] + i << "\n";  // i 加回来
}
