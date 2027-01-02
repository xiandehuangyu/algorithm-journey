// 给两个字符串 a 和 b。求两个数组：
// z[i]：b 从第 i 个字符开始的那一段，和 b 的开头，一直比，有几个字符一样
// e[i]：a 从第 i 个字符开始的那一段，和 b 的开头，一直比，有几个字符一样
// 每个数组只要输出一个数：把所有的 (i + 1) * (值 + 1) 异或起来（i 从 0 开始）
// 对应原库：class103/Code02_ExpandKMP.java
// 测试链接：https://www.luogu.com.cn/problem/P5410
//
// 输入：第一行 a，第二行 b，最长都是 2000 万
// 输出：两行，z 的结果和 e 的结果
// 样例输入：
// abaabaaab
// aabaaabac
// 样例输出：
// 10
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 20000005;
int z[N];  // e 不用存，算出一个，马上异或进答案

void zArray(const string& b) {
    int m = b.size();
    z[0] = m;  // 从 0 开始就是它自己，全部一样
    // b 的 [c, r) 这一段，和 b 的开头一样，而且是走得最远的一段
    for (int i = 1, c = 0, r = 0; i < m; i++) {
        // i 在这一段里面，就和开头的第 i - c 个一样，直接借它的答案。最多只能借到 r
        int len = i < r ? min(z[i - c], r - i) : 0;
        while (i + len < m && b[i + len] == b[len]) len++;
        if (i + len > r) {
            r = i + len;
            c = i;
        }
        z[i] = len;
    }
}

// 几乎一样，只是换成 a 和 b 比。对应的还是 b 的开头，所以借的还是 z
long long solve(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    long long ans = 0;
    for (int i = 0, c = 0, r = 0; i < n; i++) {
        int len = i < r ? min(z[i - c], r - i) : 0;
        while (i + len < n && len < m && a[i + len] == b[len]) len++;  // b 可能先到头，要多判断一个
        if (i + len > r) {
            r = i + len;
            c = i;
        }
        ans ^= (i + 1LL) * (len + 1);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    cin >> a >> b;
    zArray(b);
    long long ans = 0;
    for (int i = 0; i < (int)b.size(); i++) ans ^= (i + 1LL) * (z[i] + 1);
    cout << ans << "\n";
    cout << solve(a, b) << "\n";
    return 0;
}
