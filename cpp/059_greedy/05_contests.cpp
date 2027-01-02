// 和上一题一样的会议，问最多能参加几个。有 100 万个，时间也不超过 100 万，所以不用排序
// 对应原库：class090/Code03_MeetingMonopoly2.java
// 测试链接：https://www.luogu.com.cn/problem/P1803 （整个文件直接提交）
//
// 输入：第一行 n，接下来 n 行，每行是开始和结束的时间
// 输出：最多参加几个
// 样例输入：
// 3
// 0 2
// 2 4
// 1 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// latest[e]：正好在 e 结束的比赛里，开始得最晚的那个，几点开始。-1 表示没有。
// 结束的时间一样，开始得越晚，越容易参加，所以只用记最晚的
int latest[1000005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    memset(latest, -1, sizeof latest);
    int n, a, b;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a >> b;
        latest[b] = max(latest[b], a);
    }
    int ans = 0, now = 0;  // now：最后参加的那个，几点结束
    for (int e = 0; e <= 1000000; e++)  // 结束的时间从小到大看，就相当于排好了序
        if (latest[e] >= now) {
            ans++;
            now = e;
        }
    cout << ans << "\n";
    return 0;
}
