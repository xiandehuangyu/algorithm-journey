// 文件里有很多个数，内存很小。第 1 问：哪些数没有出现过？第 2 问：哪些数正好出现了两次？
// 对应原库：class107 的讲义（原库没有这个的代码）
//
// 真的题目：40 亿个数，每个都在 0 到 2^32 - 1 里，内存 1G。这里把范围改小，做法完全一样
// 输入：第一行 R 和 n，n 个数都在 0 到 R - 1 里；下面是 n 个数
// 输出：第一行是没有出现过的，第二行是正好出现两次的，都从小到大
// 样例输入：
// 10 9
// 3 0 7 3 9 0 5 0 1
// 样例输出：
// 2 4 6 8
// 3

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned R, n;
    cin >> R >> n;
    vector<unsigned> file(n);  // 真的做的时候，这是硬盘上的文件，读一个用一个，不放进内存
    for (auto& x : file) cin >> x;

    // 第 1 问：一个数只用 1 位，出现过就是 1。32 个数合用一个 unsigned
    vector<unsigned> a(R / 32 + 1);
    for (unsigned x : file) a[x / 32] |= 1u << x % 32;
    for (unsigned x = 0; x < R; x++)
        if (!(a[x / 32] >> x % 32 & 1)) cout << x << " ";
    cout << "\n";

    // 第 2 问：一个数用 2 位，能表示 0、1、2、3。3 就是"3 次或者更多"。16 个数合用一个 unsigned
    vector<unsigned> b(R / 16 + 1);
    for (unsigned x : file) {
        unsigned c = b[x / 16] >> x % 16 * 2 & 3;
        if (c < 3) b[x / 16] += 1u << x % 16 * 2;  // 已经是 3 就不能再加，会进位到隔壁的数那里去
    }
    for (unsigned x = 0; x < R; x++)
        if ((b[x / 16] >> x % 16 * 2 & 3) == 2) cout << x << " ";
    cout << "\n";
    return 0;
}
