// n 个人围成一圈，一共 n - 1 轮，第 i 轮报到 a[i] 的人出去，下一个人再从 1 开始报，换成第 i + 1 轮。最后剩下的是几号？
// 对应原库：class146/Code04_JosephFollowUp.java
// 测试链接：无
//
// 输入：第一行 n（最大 10^6）；第二行 n - 1 个数，每一轮报到几（最大 10^6）
// 输出：最后剩下几号
// 样例输入：
// 5
// 2 4 1 3
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) cin >> a[i];
    int x = 0;
    // 和每轮都一样的时候，只差一个地方：还有 c 个人的时候，已经出去了 n - c 个，现在是第 n - c + 1 轮
    for (int c = 2; c <= n; c++) x = (x + a[n - c + 1]) % c;
    cout << x + 1 << "\n";
    return 0;
}
