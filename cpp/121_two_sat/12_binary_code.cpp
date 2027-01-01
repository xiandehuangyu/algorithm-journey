// 有 n 个 01 串，每个串里最多有一个问号，要填成 0 或者 1。填完以后，谁都不能是别人的前缀（一样的也不行）。能不能做到
// 对应原库：class197/Code03_BinaryCode1.java、class197/Code03_BinaryCode2.java
// 测试链接：https://www.luogu.com.cn/problem/P6965
//
// 输入：第一行 n；后面 n 行，每行一个串。所有串加起来，最长 50 万
// 输出：做不到，打印 NO；做得到，第一行打印 YES，后面 n 行打印填好的串，随便哪一种都行
// 样例输入：
// 4
// 00?
// 0?00
// ?1
// 1?0
// 样例输出：
// YES
// 000
// 0100
// 11
// 100

#include <bits/stdc++.h>
using namespace std;

const int L = 500005, N = L * 10;

int n, tot, node;
string str[L];
int son[L * 2][2];             // 前缀树。一个串有两种填法，所以节点最多是总长的 2 倍
int head[L * 2], tail[L * 2];  // 前缀树的每个节点，都有一排格子，这是第一格和最后一格
vector<int> g[N];              // 第 i 个串填 0，是点 2i；填 1，是点 2i + 1
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;

// 选了 a，就一定要选 b。反过来，没选 b，就一定没选 a。这两条边，总是一起加
void add(int a, int b) {
    g[a].push_back(b);
    g[b ^ 1].push_back(a ^ 1);
}

// 和第 117 章一样，求强连通分量，自己开一个栈。走得到的先分好，belong 小
void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

// 选了 x，第 i 个串就填成了现在的 str[i]。沿着前缀树走到底，在最后的那个节点上加一格
void insert(int i, int x) {
    int u = 0;
    for (char ch : str[i]) {
        int& v = son[u][ch - '0'];
        if (!v) {
            v = ++node;
            head[v] = tail[v] = tot++;
        }
        u = v;
    }
    int c = tot++;  // 每一格：从根走到这里，路上选过没有。选过，是点 2c；没选过，是点 2c + 1
    add(x, 2 * c);
    add(2 * tail[u], 2 * c);
    add(2 * tail[u], x ^ 1);
    tail[u] = c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    tot = n;
    head[0] = tail[0] = tot++;
    vector<int> pos(n);  // 问号在哪里，没有就是 -1
    for (int i = 0; i < n; i++) {
        cin >> str[i];
        pos[i] = str[i].find('?');
        if (pos[i] == -1) {
            insert(i, 2 * i);
            add(2 * i + 1, 2 * i);  // 没有问号，就只有一种填法，一定要选 2i
            continue;
        }
        for (int x = 0; x < 2; x++) {
            str[i][pos[i]] = '0' + x;
            insert(i, 2 * i + x);
        }
    }
    for (int u = 0; u <= node; u++)
        for (int v : son[u])
            if (v) add(2 * tail[u], 2 * head[v]);  // 走到这里就选过了，再往下走也是选过
    for (int u = 0; u < 2 * tot; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 0; u < 2 * tot; u += 2)
        if (belong[u] == belong[u + 1]) {
            cout << "NO\n";
            return 0;
        }
    cout << "YES\n";
    for (int i = 0; i < n; i++) {
        if (pos[i] != -1) str[i][pos[i]] = belong[2 * i + 1] < belong[2 * i] ? '1' : '0';
        cout << str[i] << "\n";
    }
    return 0;
}
