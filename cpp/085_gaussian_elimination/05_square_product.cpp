// n 个数，每个数的质因数都不超过 2000。最少选一个，乘起来是平方数，有几种选法？取余 1000000007
// 对应原库：class134/Code01_GaussEor.java、class134/ShowDetails.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=5833
//
// 输入：第一行有几组；每组第一行 n，第二行 n 个数。n 最大 300，每个数最大 10^18
// 输出：每组两行，第一行 Case #1: 这样，第二行是答案
// 样例输入：
// 2
// 3
// 3 3 4
// 3
// 2 2 2
// 样例输出：
// Case #1:
// 3
// Case #2:
// 3

#include <iostream>
#include <bitset>
#include <algorithm>
using namespace std;

const int MOD = 1000000007;
int pr[305], m;      // 2000 以内的质数，一共 303 个
bitset<305> a[305];  // a[i][j]：第 j 个数里，第 i 个质数是不是有奇数个。这就是第 i 个方程

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    for (int x = 2; x <= 2000; x++) {
        bool ok = true;
        for (int i = 1; i <= m && pr[i] * pr[i] <= x; i++)
            if (x % pr[i] == 0) ok = false;
        if (ok) pr[++m] = x;
    }
    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
        int n;
        cin >> n;
        for (int i = 1; i <= m; i++) a[i].reset();
        for (int j = 1; j <= n; j++) {
            long long x;
            cin >> x;
            for (int i = 1; i <= m; i++)
                while (x % pr[i] == 0) {
                    x /= pr[i];
                    a[i].flip(j);
                }
        }
        // 每个方程的右边都是 0：每个质数，加起来都要有偶数个。右边一直是 0，不用存
        int r = 0;
        for (int c = 1; c <= n; c++) {
            int p = r + 1;
            while (p <= m && !a[p][c]) p++;
            if (p > m) continue;
            r++;
            swap(a[p], a[r]);
            for (int i = r + 1; i <= m; i++)  // 只要数一共用掉几行，上面的不用消
                if (a[i][c]) a[i] ^= a[r];
        }
        // 用掉了 r 行，有 r 个数选不选，是别的数决定的。剩下的 n - r 个，每个都能选或者不选
        long long ans = 1;
        for (int i = 1; i <= n - r; i++) ans = ans * 2 % MOD;
        // 去掉一个都不选的那一种
        cout << "Case #" << t << ":\n" << ans - 1 << "\n";
    }
    return 0;
}
