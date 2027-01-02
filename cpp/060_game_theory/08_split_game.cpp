// n 个瓶子排成一排，里面有一些豆子。每次选 i < j <= k，从 i 号瓶拿走一颗，往 j 号和 k 号各放一颗（j = k 就是放两颗）
// 不能走的人输。先手第一步怎么走能赢，有几种
// 对应原库：class096/Code06_SplitGame.java
// 测试链接：https://www.luogu.com.cn/problem/P3185 （整个文件直接提交）
//
// 输入：第一行 t，表示有几组；每组第一行 n，第二行 n 个数，是每个瓶子有几颗
// 输出：每组两行。第一行是字典序最小的 i、j、k（不能赢就是三个 -1），第二行是有几种
// 样例输入：
// 2
// 4
// 1 0 1 5000
// 3
// 0 0 1
// 样例输出：
// 0 2 3
// 1
// -1 -1 -1
// 0

#include <bits/stdc++.h>
using namespace std;

int sg[21];  // sg[d]：一颗豆子，离最后一个瓶子还有 d 个位置时的 SG 值

void build() {
    for (int d = 1; d < 21; d++) {
        bool seen[64] = {};  // 21 个瓶子，两个 SG 值异或起来不会超过 63
        // 走一步，一颗豆子变成两颗，离最后还有 x 和 y 个位置
        // 这两颗豆子互相不影响，又是两个小游戏，所以异或起来
        for (int x = 0; x < d; x++)
            for (int y = 0; y <= x; y++) seen[sg[x] ^ sg[y]] = true;
        while (seen[sg[d]]) sg[d]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    build();
    int t;
    cin >> t;
    while (t--) {
        int n, sum = 0;
        cin >> n;
        vector<int> p(n), v(n);
        for (int i = 0; i < n; i++) {
            cin >> p[i];
            v[i] = sg[n - 1 - i];
            if (p[i] % 2) sum ^= v[i];  // 同一个瓶子里的豆子，SG 值都一样，两颗两颗地抵消
        }
        // 瓶子很少，第一步一共才 1540 种，全都试一遍。走完以后异或起来是 0，就是能赢的走法
        // 从小到大试，第一个找到的，就是字典序最小的
        int cnt = 0, a = -1, b = -1, c = -1;
        for (int i = 0; i < n; i++) {
            if (p[i] == 0) continue;
            for (int j = i + 1; j < n; j++)
                for (int k = j; k < n; k++)
                    if ((sum ^ v[i] ^ v[j] ^ v[k]) == 0) {
                        cnt++;
                        if (cnt == 1) a = i, b = j, c = k;
                    }
        }
        cout << a << " " << b << " " << c << "\n" << cnt << "\n";
    }
    return 0;
}
