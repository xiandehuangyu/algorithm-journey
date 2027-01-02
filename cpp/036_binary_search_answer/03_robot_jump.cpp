// 机器人从左往右依次经过 n 座建筑。现在的能量是 e，下一座的高度是 h：
// h > e 就失去 h - e 的能量，否则得到 e - h 的能量。能量不能变成负数。
// 一开始至少要有多少能量，才能走完
// 对应原库：class051/Code03_RobotPassThroughBuilding.java
// 测试链接：https://www.nowcoder.com/practice/7037a3d57bbd4336856b8e16a9cafd71
//
// 输入：第一行 n；第二行 n 个整数，每座建筑的高度（1 <= n, 高度 <= 1e5）
// 输出：最少的初始能量
// 样例输入：
// 5
// 3 4 3 2 4
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, mx, h[N];

// 一开始有 e 的能量，能不能走完
bool ok(int e) {
    for (int i = 1; i <= n; i++) {
        // 两种情况是同一个式子：失去时 e - (h - e)，得到时 e + (e - h)，都是 2e - h
        e = 2 * e - h[i];
        if (e < 0) return false;
        // 能量达到最高的建筑之后，2e - h >= e，以后只增不减，一定能走完。
        // 必须在这里提前结束：能量每次大约翻一倍，不结束的话，几十次之后就溢出了，变成负数，答案就错了
        if (e >= mx) return true;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n) {
        mx = 0;
        for (int i = 1; i <= n; i++) cin >> h[i], mx = max(mx, h[i]);
        // 能量等于最高的建筑时，一定能走完，所以上界是 mx
        int l = 0, r = mx, ans = mx;
        while (l <= r) {
            int m = l + (r - l) / 2;
            if (ok(m)) ans = m, r = m - 1;
            else l = m + 1;
        }
        cout << ans << "\n";
    }
    return 0;
}
