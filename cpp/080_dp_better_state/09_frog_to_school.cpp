// 河宽 n，中间有石头，每块石头从它起跳一次，高度就减 1，到 0 就不能再踩。要过河 2x 次，一步至少要能跳多远
// 对应原库：class127/Code02_FrogToSchool.java
// 测试链接：https://www.luogu.com.cn/problem/P8775
//
// 输入：第一行 n x；第二行 n - 1 个数，离家 1 到 n - 1 的地方，石头有多高。0 就是没有石头
// 输出：一步至少要能跳多远
// 样例输入：
// 5 1
// 1 0 1 0
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n;
long long x, h[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> x;
    for (int i = 1; i < n; i++) cin >> h[i];
    // 一步能跳 y，就要每连续 y 个地方，高度加起来都够 2x
    h[n] = 2 * x;  // 学校看成一块够高的石头
    long long sum = 0;
    int ans = 0;
    for (int l = 1, r = 1; l <= n; l++) {   // 窗口是 l 到 r - 1
        while (sum < 2 * x) sum += h[r++];  // 从 l 开始，最少要几个地方才够。到 n 一定够
        ans = max(ans, r - l);
        sum -= h[l];
    }
    cout << ans << "\n";
    return 0;
}
