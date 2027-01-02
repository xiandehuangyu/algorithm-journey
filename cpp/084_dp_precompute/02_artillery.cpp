// 炮兵阵地：每个炮兵，能打到上、下、左、右各两格。最多放几个，谁都打不到谁
// 对应原库：class132/Code02_SoldierPosition1.java、class132/Code02_SoldierPosition2.java
// 测试链接：https://www.luogu.com.cn/problem/P2704
//
// 输入：第一行 n m；接着 n 行，每行 m 个字符，P 是平地，能放，H 是山，不能放
// 输出：最多放几个
// 样例输入：
// 5 4
// PHPP
// PPHH
// PPPP
// PHPP
// PHHP
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

int n, m, hill[105];  // hill[i]：第 i 行哪些格子是山，第 j 位是第 j 列
int f[105][60][60];   // f[i][a][b]：第 i 行是第 a 种摆法，上一行是第 b 种，前 i 行最多放几个

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < m; j++) {
            char c;
            cin >> c;
            if (c == 'H') hill[i] |= 1 << j;
        }
    // 先把一行能用的摆法都找好：右边一格、右边两格，都不能有人。10 列有 1024 种，只剩 60 种
    vector<int> st;
    for (int s = 0; s < 1 << m; s++)
        if (!(s & s << 1) && !(s & s << 2)) st.push_back(s);
    int k = st.size(), ans = 0;
    memset(f, -0x3f, sizeof f);  // 很小的负数，就是不可能
    f[0][0][0] = 0;              // 第 1 行的上面，当作什么都没放。第 0 种摆法就是空的
    for (int i = 1; i <= n; i++)
        for (int a = 0; a < k; a++) {
            if (st[a] & hill[i]) continue;  // 放在山上了
            int c = __builtin_popcount(st[a]);
            for (int b = 0; b < k; b++) {
                if (st[a] & st[b]) continue;  // 能打到上一行的
                for (int d = 0; d < k; d++)   // 上面第二行是第 d 种
                    if (!(st[a] & st[d])) f[i][a][b] = max(f[i][a][b], f[i - 1][b][d] + c);
                ans = max(ans, f[i][a][b]);
            }
        }
    cout << ans << "\n";
    return 0;
}
