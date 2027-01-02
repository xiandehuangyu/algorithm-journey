// 给 n 个词和一篇文章，每个词在文章里出现了几次
// 对应原库：class102/Code01_ACAM.java
// 测试链接：https://www.luogu.com.cn/problem/P5357
//
// 输入：第一行 n；接下来 n 行，每行一个词；最后一行是文章。都是小写字母，词可能有一样的
//       所有的词加起来不超过 200000 个字符，文章不超过 2000000 个
// 输出：n 行，每个词出现了几次
// 样例输入：
// 5
// a
// bb
// aa
// abaa
// abaaa
// abaaabaa
// 样例输出：
// 6
// 0
// 3
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;  // 每个字符最多新建一个节点，再加上根

// 前缀树。根是 0 号，和第 30 章不一样：没有路的格子本来就是 0，正好就是"回到根"
int tr[N][26], cnt;
int fail[N];    // fail[u]：u 代表的那一段，去掉前面几个字符，剩下的还在树里的，最长的是几号节点
int q[N];       // 队列，最后里面是除了根以外的所有节点，从浅到深
int node[N];    // node[i]：第 i 个词的结尾，在几号节点
int hit[N];     // hit[u]：走到 u 几次

void insert(int i, const string& s) {
    int u = 0;
    for (char ch : s) {
        int c = ch - 'a';
        if (!tr[u][c]) tr[u][c] = ++cnt;
        u = tr[u][c];
    }
    node[i] = u;
}

// 算出所有的 fail，再把没有的路补上
void build() {
    int l = 0, r = 0;
    for (int c = 0; c < 26; c++)
        if (tr[0][c]) q[r++] = tr[0][c];  // 只有一个字符的，去掉就空了，fail 是根，就是 0，不用写
    while (l < r) {
        int u = q[l++];
        for (int c = 0; c < 26; c++) {
            // go：从 fail[u] 走 c，到哪里。fail[u] 比 u 浅，它的 26 条路早就补好了，直接拿来用
            int go = tr[fail[u]][c];
            if (tr[u][c]) {
                fail[tr[u][c]] = go;
                q[r++] = tr[u][c];
            } else {
                tr[u][c] = go;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> s;
        insert(i, s);
    }
    build();
    cin >> s;
    int u = 0;
    for (char ch : s) {
        u = tr[u][ch - 'a'];  // 路都补上了，不会走不下去
        hit[u]++;             // 只记这一个。fail 上的那些，最后再一起算
    }
    // u 出现一次，fail[u] 就跟着出现一次，因为它是 u 的结尾。
    // 从深到浅加：轮到 u 的时候，要加给它的（都比它深）已经加完了
    for (int i = cnt - 1; i >= 0; i--) hit[fail[q[i]]] += hit[q[i]];
    for (int i = 0; i < n; i++) cout << hit[node[i]] << "\n";
    return 0;
}
