// n 座城，1 号城没有上级，别的城 i 归城 f 管（f < i）。m 个骑士，每人有一个战斗力，和第一个要打的城
// 骑士打城：战斗力 >= 这座城的防御，就打下来，然后战斗力变化，再去打它的上级，一直到打下 1 号城为止；
//           战斗力不够，骑士就在这座城牺牲。每个骑士单独算，城的防御不会变
// 打下城 i 以后战斗力怎么变，看这座城的 a 和 v：a = 0，加 v；a = 1，乘 v（保证 v > 0）
// 每座城有几个骑士牺牲？每个骑士打下了几座城？
// 对应原库：class155/Code01_CityCapture1.java、class155/Code01_CityCapture2.java
// 测试链接：https://www.luogu.com.cn/problem/P3261
//
// 输入：第一行 n、m（最大 3×10^5）。第二行 n 个防御。后面 n-1 行，是 2 号到 n 号城的 f a v。
//       再后面 m 行，每个骑士的战斗力和第一座城。战斗力在任何时候，绝对值都不超过 10^18
// 输出：先是 n 行，再是 m 行
// 样例输入：
// 5 5
// 50 20 10 10 30
// 1 1 2
// 2 0 5
// 2 0 -10
// 1 0 10
// 20 2
// 10 3
// 40 4
// 20 4
// 35 5
// 样例输出：
// 2
// 2
// 0
// 0
// 0
// 1
// 1
// 3
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
const int N = 300005;

ll wall[N], change[N];
int boss[N], type[N];
int deep[N];  // 从城 i 往上打，一共有几座城
int root[N];  // 打到城 i 的骑士，合成一堆，战斗力最小的当头
int dead[N];  // 城 i 牺牲了几个骑士

ll power[N];            // 骑士现在的战斗力
int start[N], stop[N];  // 骑士先打哪座城，在哪座城牺牲（0 表示没有牺牲）
int ls[N], rs[N], dist[N];
// 懒标记：i 自己已经改过了，它下面的所有人，还欠一次"先乘 mul，再加 add"
// 战斗力是 0 的人，乘很多次还是 0，但是 mul 会乘到超出范围。用 ull，超出以后绕回来，最后的结果还是对的
ull mul[N], add[N];

// 头是 i 的这一堆，每个人都先乘 m，再加 a
void apply(int i, ull m, ull a) {
    power[i] = power[i] * m + a;
    mul[i] *= m;
    add[i] = add[i] * m + a;  // 先欠的那次也要跟着乘
}

// 把欠着的，交给两个孩子
void down(int i) {
    apply(ls[i], mul[i], add[i]);
    apply(rs[i], mul[i], add[i]);
    mul[i] = 1, add[i] = 0;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (power[i] > power[j]) swap(i, j);
    down(i);  // 马上要动 i 的下面，欠着的要先还掉，不然新来的 j 也会被算进去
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
    for (int i = 1; i <= n; i++) cin >> wall[i];
    for (int i = 2; i <= n; i++) cin >> boss[i] >> type[i] >> change[i];
    for (int i = 1; i <= n; i++) deep[i] = deep[boss[i]] + 1;
    dist[0] = -1;
    for (int i = 1; i <= m; i++) {
        cin >> power[i] >> start[i];
        mul[i] = 1;
        root[start[i]] = merge(root[start[i]], i);
    }
    for (int i = n; i >= 1; i--) {  // 上级的编号更小，所以从大到小做
        while (root[i] && power[root[i]] < wall[i]) {
            int h = root[i];
            stop[h] = i, dead[i]++;
            down(h);  // h 要走了，它欠孩子的要先还掉
            root[i] = merge(ls[h], rs[h]);
        }
        if (type[i]) apply(root[i], change[i], 0);
        else apply(root[i], 1, change[i]);
        root[boss[i]] = merge(root[boss[i]], root[i]);
    }
    for (int i = 1; i <= n; i++) cout << dead[i] << "\n";
    for (int i = 1; i <= m; i++) cout << deep[start[i]] - deep[stop[i]] << "\n";
}
