// n 对夫妻，还有 m 对人以前交往过。第 i 对离婚以后，这 2n 个人要是还能重新配成 n 对（只能和现在的配偶，或者
// 以前交往过的人配），第 i 对婚姻就不安全。每一对安不安全？
// 对应原库：class189/Code10_SafeMarriage1.java、class189/Code10_SafeMarriage2.java
// 测试链接：https://www.luogu.com.cn/problem/P1407
//
// 输入：第一行 n（最大 4000）；后面 n 行，每行两个名字，先女后男，是一对夫妻；接着一行 m（最大 2 万，可以是 0）；
//       后面 m 行，每行两个名字，先女后男，以前交往过。名字只有大小写字母，最长 8 个，大小写算不同，没有重名
// 输出：n 行，第 i 对安全打印 Safe，不安全打印 Unsafe
// 样例输入：
// 2
// Melanie Ashley
// Scarlett Charles
// 2
// Scarlett Ashley
// Melanie Charles
// 样例输出：
// Unsafe
// Unsafe

#include <bits/stdc++.h>
using namespace std;

const int N = 8005;  // 2n 个人

int n, m;
unordered_map<string, int> id;  // 第 i 对：女方是 i，男方是 i + n
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;

void tarjan(int u) {
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (!belong[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        cnt++;
        int v;
        do {
            v = sta[top--];
            belong[v] = cnt;
        } while (v != u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    string girl, boy;
    for (int i = 1; i <= n; i++) {
        cin >> girl >> boy;
        id[girl] = i;
        id[boy] = i + n;
        g[i].push_back(i + n);  // 女方被别人抢走了，轮到丈夫去找人
    }
    cin >> m;
    for (int i = 0; i < m; i++) {
        cin >> girl >> boy;
        g[id[boy]].push_back(id[girl]);  // 男方能去找她
    }
    for (int i = 1; i <= 2 * n; i++)
        if (!dfn[i]) tarjan(i);
    // 在同一块里，就是绕一圈能回来：每个人都换了一个，正好又配成 n 对
    for (int i = 1; i <= n; i++) cout << (belong[i] == belong[i + n] ? "Unsafe" : "Safe") << "\n";
    return 0;
}
