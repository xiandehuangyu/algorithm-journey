// 三种操作混着来：一段都加上 v；一段都改成 v；求一段的和
// 对应原库：class110/Code05_SegmentTreeUpdateAddQuerySum.java
// 没有测试链接。这个文件也是一个例子：线段树写完以后，怎么用对数器自己检查自己
//
// 输入：无，main 里是对数器，直接运行
// 输出：检查的结果
// 样例输出：
// 检查了 2000 组，每组 200 次操作，和笨办法全部一样

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n;
ll a[N], sum[N << 2];
ll tag[N << 2], to[N << 2];  // 欠两笔账。约定好先后：先改成 to，再加上 tag
bool has[N << 2];

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void lazyAdd(int i, int len, ll v) {
    sum[i] += v * len;
    tag[i] += v;  // 不管有没有欠着"改成"，都是在它后面再加，正好符合约定
}

void lazySet(int i, int len, ll v) {
    sum[i] = v * len;
    to[i] = v;
    has[i] = true;
    tag[i] = 0;  // 以前要加的，现在全部被盖掉，不用还了
}

// 先还"改成"，再还"加上"。反过来的话，加上去的会被盖掉
void down(int i, int l, int r) {
    int mid = (l + r) >> 1;
    if (has[i]) {
        lazySet(i << 1, mid - l + 1, to[i]);
        lazySet(i << 1 | 1, r - mid, to[i]);
        has[i] = false;
    }
    if (tag[i]) {
        lazyAdd(i << 1, mid - l + 1, tag[i]);
        lazyAdd(i << 1 | 1, r - mid, tag[i]);
        tag[i] = 0;
    }
}

void build(int i, int l, int r) {
    tag[i] = 0, has[i] = false;  // 要用很多组，上一组欠的账要清掉
    if (l == r) {
        sum[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

// 两种修改，走法一样，只有停下来的时候不同，所以写在一起：op = 1 是加上，op = 2 是改成
void update(int i, int l, int r, int x, int y, int op, ll v) {
    if (x <= l && r <= y) {
        if (op == 1) lazyAdd(i, r - l + 1, v);
        else lazySet(i, r - l + 1, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) update(i << 1, l, mid, x, y, op, v);
    if (y > mid) update(i << 1 | 1, mid + 1, r, x, y, op, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) >> 1;
    down(i, l, r);
    ll ans = 0;
    if (x <= mid) ans += query(i << 1, l, mid, x, y);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    mt19937 rnd(1);  // 种子固定，出错了还能再来一遍，方便找原因
    auto r = [&](int lo, int hi) { return (int)(rnd() % (hi - lo + 1)) + lo; };
    int groups = 2000, times = 200;
    for (int g = 1; g <= groups; g++) {
        n = r(1, 20);  // 数组要小。大的不容易看出错在哪里，小的反而更容易碰到边上的情况
        for (int i = 1; i <= n; i++) a[i] = r(-9, 9);
        build(1, 1, n);
        for (int t = 1; t <= times; t++) {
            int op = r(1, 3), x = r(1, n), y = r(1, n), v = r(-9, 9);
            if (x > y) swap(x, y);
            if (op < 3) {
                update(1, 1, n, x, y, op, v);
                for (int i = x; i <= y; i++) a[i] = op == 1 ? a[i] + v : v;  // 笨办法：真的一个一个改
            } else {
                ll s = 0;
                for (int i = x; i <= y; i++) s += a[i];
                if (query(1, 1, n, x, y) != s) {
                    cout << "第 " << g << " 组，第 " << t << " 次操作出错了\n";
                    return 0;
                }
            }
        }
    }
    cout << "检查了 " << groups << " 组，每组 " << times << " 次操作，和笨办法全部一样\n";
    return 0;
}
