// 一个小实验：1000 个点连成一条链，把最下面的点提到最上面，看看还有几层
// 链有两种。一字型：每个点都只有右孩子。之字型：右、左、右、左，这样拐
// 再比一比：不管什么形状，都只升自己，会怎么样
// 对应原库：class153/ShowDetail.java
//
// 输入：无
// 输出：四行。用的是哪种链，怎么提，提以前有几层，提以后有几层
// 样例输出：
// 一字型，提：1000 -> 502
// 一字型，只升自己：1000 -> 1000
// 之字型，提：1000 -> 501
// 之字型，只升自己：1000 -> 501

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int ch[N][2], fa[N];  // 只看形状，所以不用放数，也不用 sz
int root;

int side(int i) { return ch[fa[i]][1] == i; }

void attach(int f, int k, int x) {
    ch[f][k] = x;
    if (x) fa[x] = f;
}

void rotate(int i) {
    int f = fa[i], g = fa[f], k = side(i), kf = side(f);
    attach(f, k, ch[i][!k]);
    attach(i, !k, f);
    attach(g, kf, i);
}

// 真正的提：一次升两层。一条直线，父亲先升；拐了弯，自己先升
void splay(int i) {
    while (fa[i]) {
        int f = fa[i];
        if (fa[f]) rotate(side(i) == side(f) ? f : i);
        rotate(i);
    }
    root = i;
}

// 用来比的：只升自己
void onlyMe(int i) {
    while (fa[i]) rotate(i);
    root = i;
}

// 第 1 个点在最上面，第 n 个点在最下面
void build(int n, bool zigzag) {
    for (int i = 1; i <= n; i++) {
        ch[i][0] = ch[i][1] = 0;
        attach(i - 1, zigzag ? i % 2 : 1, i);
    }
    root = 1;
}

int height(int i) { return i ? max(height(ch[i][0]), height(ch[i][1])) + 1 : 0; }

int main() {
    int n = 1000;
    for (bool zigzag : {false, true}) {
        for (bool good : {true, false}) {
            build(n, zigzag);
            cout << (zigzag ? "之字型" : "一字型") << (good ? "，提" : "，只升自己") << "：" << height(root);
            if (good) splay(n);
            else onlyMe(n);
            cout << " -> " << height(root) << "\n";
        }
    }
    return 0;
}
