// n 个忍者，每个人有一个上级、一份薪水、一个领导力（1 号没有上级，别人的上级编号都比自己小）
// 先选一个人当管理者，再从这个人和这个人管着的所有人里面，挑一些人派出去，薪水加起来不能超过 M
// 满意度 = 派出去的人数 × 管理者的领导力。最大是多少？（管理者自己可以去，也可以不去）
// 对应原库：class154/Code04_Dispatch1.java、class154/Code04_Dispatch2.java
// 测试链接：https://www.luogu.com.cn/problem/P1552
//
// 输入：第一行 n、M（n 最大 10^5，M 最大 10^9）。后面 n 行，每行三个数：上级（没有就是 0）、薪水、领导力
// 输出：一个数
// 样例输入：
// 5 4
// 0 3 3
// 1 3 5
// 2 2 2
// 1 2 4
// 2 3 1
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;

int boss[N], cost[N], lead[N];
int ls[N], rs[N], dist[N];
int root[N];  // i 管着的人（包括 i 自己）里，留下来的那些，合成一堆，头是谁
int cnt[N];   // 这一堆有几个人
ll sum[N];    // 这一堆的薪水加起来是多少

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (cost[i] < cost[j]) swap(i, j);  // 超了预算，先不要薪水最高的，所以大的当头
    rs[i] = merge(rs[i], j);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    return i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> boss[i] >> cost[i] >> lead[i];
        root[i] = i, cnt[i] = 1, sum[i] = cost[i];
    }
    dist[0] = -1;
    ll ans = 0;
    // 上级的编号比自己小，所以从大到小做，轮到 i 的时候，i 管着的人都已经做完，并进来了
    for (int i = n; i >= 1; i--) {
        while (sum[i] > m) {
            int h = root[i];
            sum[i] -= cost[h], cnt[i]--;
            root[i] = merge(ls[h], rs[h]);  // 不要了，以后也不会再要，不用清空它
        }
        ans = max(ans, (ll)cnt[i] * lead[i]);
        int b = boss[i];
        root[b] = merge(root[b], root[i]);
        cnt[b] += cnt[i], sum[b] += sum[i];
    }
    cout << ans << "\n";
}
