// 桥长 L，青蛙一次跳 s 到 t，桥上有 m 个石子，跳到或者跳过 L 就过去了，最少踩到几个石子
// 对应原库：class127/Code06_FrogCrossRiver.java
// 测试链接：https://www.luogu.com.cn/problem/P1052
//
// 输入：第一行 L，最大 10 亿；第二行 s t m，s 和 t 最大 10，m 最大 100；第三行 m 个石子在哪里
// 输出：最少踩到几个
// 样例输入：
// 10
// 2 3 5
// 2 3 5 6 7
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int GAP = 100;  // 两个石子中间，空地比 100 长，就当成 100
int len, s, t, m, a[105];
int f[105 * GAP];       // f[i]：跳到 i，最少踩到几个
bool stone[105 * GAP];  // 压短以后，i 这里有没有石子

int main() {
    cin >> len >> s >> t >> m;
    for (int i = 1; i <= m; i++) cin >> a[i];
    sort(a + 1, a + m + 1);
    if (s == t) {  // 每次都跳 s，会踩到哪里都是定的
        cout << count_if(a + 1, a + m + 1, [](int p) { return p % s == 0; }) << "\n";
        return 0;
    }
    int last = 0;  // 压短以后，上一个石子在哪里
    for (int i = 1; i <= m; i++) {
        last += min(a[i] - a[i - 1], GAP);
        stone[last] = true;
    }
    for (int i = 1; i <= last + t; i++) {
        f[i] = 1e9;
        for (int d = s; d <= t && d <= i; d++) f[i] = min(f[i], f[i - d] + stone[i]);
    }
    // 跳过最后一个石子以后，先踩到的一定是它后面的 t 格里的一格，再往后就没有石子了
    cout << *min_element(f + last + 1, f + last + t + 1) << "\n";
    return 0;
}
