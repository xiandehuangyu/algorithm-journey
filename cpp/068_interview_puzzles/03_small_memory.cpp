// 内存只有 3KB。第 1 问：找一个没有出现过的数，随便哪个都行。第 2 问：找中位数（一共 n 个，就是第 n / 2 小的，往上取整）
// 对应原库：class107 的讲义（原库没有这个的代码）
//
// 真的题目：40 亿个数，每个都在 0 到 2^32 - 1 里，3KB 可以放 512 个计数器。这里把范围改小，做法完全一样
// 输入：第一行 b、s、n，n 个数都在 0 到 2^b - 1 里，n 小于 2^b，最多放 2^s 个计数器；下面是 n 个数
// 输出：第一行是一个没有出现过的数，和文件读了几遍；第二行是中位数，和文件读了几遍
// 样例输入：
// 4 2 13
// 3 0 1 2 5 4 0 6 9 15 8 11 12
// 样例输出：
// 7 2
// 5 2

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
int b, s, n, rounds;
vector<unsigned> file;  // 真的做的时候，这是硬盘上的文件，读一个用一个，不放进内存

// 把文件从头到尾读一遍。从 lo 开始，每 w 个数是一段，一共 m 段，数一数每一段有几个
vector<unsigned> scan(ll lo, ll w, int m) {
    rounds++;
    vector<unsigned> cnt(m);
    for (unsigned x : file)
        if (x >= lo && x < lo + w * m) cnt[(x - lo) / w]++;
    return cnt;
}

unsigned findMissing() {
    ll lo = 0, len = 1LL << b;  // 答案在从 lo 开始的 len 个数里面
    while (len > 1) {
        int m = min(1LL << s, len);  // 分成 m 段
        ll w = len / m;              // 每一段有 w 个数
        vector<unsigned> cnt = scan(lo, w, m);
        int i = 0;
        while (cnt[i] >= w) i++;  // w 个数的一段，只出现了不到 w 次，就一定有数没出现过
        lo += i * w;              // 下一轮只看这一段
        len = w;
    }
    return lo;
}

// 第 k 小的数
unsigned kth(ll k) {
    ll lo = 0, len = 1LL << b;
    while (len > 1) {
        int m = min(1LL << s, len);
        ll w = len / m;
        vector<unsigned> cnt = scan(lo, w, m);
        int i = 0;
        while (cnt[i] < k) k -= cnt[i++];  // 前面的段加起来还不够 k 个，就跳过去
        lo += i * w;
        len = w;
    }
    return lo;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> b >> s >> n;
    file.resize(n);
    for (auto& x : file) cin >> x;
    unsigned x = findMissing();
    cout << x << " " << rounds << "\n";
    rounds = 0;
    x = kth((n + 1) / 2);
    cout << x << " " << rounds << "\n";
    return 0;
}
