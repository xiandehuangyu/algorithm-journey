// 地上有 n 块磁铁，每一块有位置 (x, y)、重量 m、磁力 p、半径 r。站着不动，手里先有一块磁铁。
// 用手里的一块，可以吸来：离人不超过它的 r，而且重量不超过它的 p 的。吸来的也能拿来用。最多能吸来几块？
// 对应原库：class173/Code03_Magnet1.java、class173/Code03_Magnet2.java
// 测试链接：https://www.luogu.com.cn/problem/P10590
//
// 输入：第一行五个数 x0 y0 p r n：人站的位置，手里那一块的磁力和半径，地上有几块（最多 25 万）；
//       后面 n 行，每行五个数 x y m p r。位置在 -10^9 到 10^9 之间，m、p、r 在 1 到 10^9 之间
// 输出：一行，最多吸来几块（手里一开始的那块不算）
// 样例输入：
// 0 0 5 10 5
// 5 4 7 11 5
// -7 1 4 7 8
// 0 2 13 5 6
// 2 -3 9 3 4
// 13 5 1 9 9
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 250005, B = 500;

int n;
struct Magnet {
    long long d, r;  // d：离人多远；r：半径。都是平方，不开根号，就没有误差
    int m, p;
} a[N];
int first[N / B + 1];  // 第 k 块里，前面的都拿走了，从第 first[k] 个开始，还可能有
int heavy[N / B + 1];  // 第 k 块里，最重的有多重
bool got[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long x0, y0, x, y;
    cin >> x0 >> y0 >> a[N - 1].p >> a[N - 1].r >> n;  // 手里的那块，放在最后一格
    for (int i = 0; i < n; i++) {
        cin >> x >> y >> a[i].m >> a[i].p >> a[i].r;
        a[i].d = (x - x0) * (x - x0) + (y - y0) * (y - y0);
    }
    // 先按重量排，分成块：越后面的块越重。每一块里面，再按远近排
    sort(a, a + n, [](const Magnet& u, const Magnet& v) { return u.m < v.m; });
    for (int k = 0; k * B < n; k++) {
        int l = k * B, r = min(n, l + B);
        first[k] = l;
        heavy[k] = a[r - 1].m;  // 要在按远近排之前记下来
        sort(a + l, a + r, [](const Magnet& u, const Magnet& v) { return u.d < v.d; });
    }
    vector<int> q = {N - 1};  // 手里的磁铁，一块一块拿来用
    for (int i = 0; i < (int)q.size(); i++) {
        int p = a[q[i]].p;
        long long r = a[q[i]].r * a[q[i]].r;
        for (int k = 0; k * B < n; k++) {
            int e = min(n, k * B + B);
            if (heavy[k] <= p) {  // 整块都吸得动，只看远近。从近的开始拿，拿走的以后不用再看
                for (int& j = first[k]; j < e && a[j].d <= r; j++)
                    if (!got[j]) got[j] = true, q.push_back(j);
            } else {  // 第一个有太重的块：两个条件都要看，一个一个来
                for (int j = first[k]; j < e && a[j].d <= r; j++)
                    if (!got[j] && a[j].m <= p) got[j] = true, q.push_back(j);
                break;  // 再后面的块，全都太重了
            }
        }
    }
    cout << q.size() - 1 << "\n";
    return 0;
}
