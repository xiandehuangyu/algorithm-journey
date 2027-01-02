// n 个会议，一个接着一个，中间没有空。参加了一个，至少要休息 k 分钟，才能参加下一个。最多一共开多少分钟
// 对应原库：class132/Code01_MeetingRestK.java（原库没有测试链接）
//
// 输入：第一行 n k；第二行 n 个数，每个会议有几分钟。n、k 和每个数，都是 1 到 100 万
// 输出：最多一共开多少分钟
// 样例输入：
// 6 15
// 200 5 6 14 7 300
// 样例输出：
// 500

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
long long s[N], f[N];  // s[i]：第 i 个会议什么时候结束。f[i]：只看前 i 个会议，最多开多少分钟

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    int j = 0;  // 要参加第 i 个，前面的就只能从前 j 个里挑
    for (int i = 1, a; i <= n; i++) {
        cin >> a;
        s[i] = s[i - 1] + a;
        // 第 i 个从 s[i - 1] 开始。第 j + 1 个结束以后，到那时已经够 k 分钟了，j 就往右一个
        // i 越往右，开始得越晚，能接的只会更多，所以 j 不用退回来
        while (s[i - 1] - s[j + 1] >= k) j++;
        f[i] = max(f[i - 1], f[j] + a);  // 不参加，参加
    }
    cout << f[n] << "\n";
    return 0;
}
