// 有 n 个单词，要连成一串：前一个单词的最后一个字母，要等于后一个单词的第一个字母，中间用 . 隔开。
// 每个单词正好用一次，一样的单词给了几个，就要用几次。连得成的，打印最小的一种；连不成，打印 ***
// 对应原库：class188/Code04_WordChain1.java、class188/Code04_WordChain2.java
// 测试链接：https://www.luogu.com.cn/problem/P1127
//
// 输入：第一行 n（最大 1000）；后面 n 行，每行一个单词，1 到 20 个小写字母
// 输出：连好的一串，或者 ***
// 样例输入：
// 6
// aloha
// arachnid
// dog
// gopher
// rat
// tiger
// 样例输出：
// aloha.arachnid.dog.gopher.rat.tiger

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int n;
string w[N];
vector<int> g[26];  // 这个字母开头的单词，是第几个
int d[26];          // 这个字母，当开头几次，减去当结尾几次
int cur[26];
vector<int> path;  // 走过了哪些单词。要的是边，不是点

// 从哪个字母开始。一定连不成的，返回 -1
int findStart() {
    int start = -1, any = -1;
    for (int u = 25; u >= 0; u--) {
        if (abs(d[u]) > 1 || (d[u] == 1 && start >= 0)) return -1;
        if (d[u] == 1) start = u;
        if (!g[u].empty()) any = u;
    }
    return start >= 0 ? start : any;
}

void walk(int s) {
    vector<pair<int, int>> st = {{s, -1}};  // {走到哪个字母，是走哪个单词过来的}
    while (!st.empty()) {
        auto [u, e] = st.back();
        if (cur[u] < (int)g[u].size()) {
            int i = g[u][cur[u]++];
            st.push_back({w[i].back() - 'a', i});
        } else {
            if (e >= 0) path.push_back(e);  // 最开始的字母，不是走单词过来的
            st.pop_back();
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> w[i];
    sort(w, w + n);  // 先排好再放，每个字母下面的单词，就是从小到大的
    for (int i = 0; i < n; i++) {
        int a = w[i][0] - 'a', b = w[i].back() - 'a';
        g[a].push_back(i);
        d[a]++, d[b]--;
    }
    int s = findStart();
    if (s >= 0) walk(s);
    if ((int)path.size() != n) {
        cout << "***\n";
        return 0;
    }
    for (int i = n - 1; i >= 0; i--) cout << w[path[i]] << ".\n"[i == 0];
    return 0;
}
