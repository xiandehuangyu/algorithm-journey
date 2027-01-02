// 前缀树，用静态数组实现。竞赛推荐：不用 new 和 delete，更快，代码也更短
// 对应原库：class044/Code02_TrieTree.java
// 测试链接：https://www.nowcoder.com/practice/7f8a8553ddbf4eaab749ec988726702b
//
// 输入：第一行 m；接下来 m 行，每行 op word
//       op = 1 加入单词；2 删除一次单词；3 单词是否存在；4 有几个单词以 word 开头。可能有多组数据，读到结束
// 输出：操作 3 输出 YES 或 NO，操作 4 输出个数
// 样例输入：
// 7
// 1 apple
// 1 app
// 4 ap
// 3 app
// 2 app
// 3 app
// 4 app
// 样例输出：
// 2
// YES
// NO
// 1

#include <bits/stdc++.h>
using namespace std;

// 节点最多有 所有单词的总字符数 + 1 个（每个字符最多新建一个节点，再加上根）
// 牛客这道题没有写总字符数，原库开 150001 就能通过，这里多开一些
const int N = 500005;

int tr[N][26];  // tr[u][c]：从 u 号节点走字符 c，到几号节点。0 表示没有路
int pass_[N], end_[N];  // 加下划线，因为 end 和标准库的函数重名，using namespace std 时会冲突
int cnt;  // 用到了几号节点。根是 1 号，因为 0 号要用来表示"没有"

// 新节点第一次使用时才清空，这样多组数据时，不用每次都把整个数组清一遍
int newNode() {
    cnt++;
    memset(tr[cnt], 0, sizeof(tr[cnt]));
    pass_[cnt] = end_[cnt] = 0;
    return cnt;
}

void insert(const string& s) {
    int u = 1;
    pass_[u]++;
    for (char ch : s) {
        int c = ch - 'a';
        if (!tr[u][c]) tr[u][c] = newNode();
        u = tr[u][c];
        pass_[u]++;
    }
    end_[u]++;
}

// 沿着 s 走，返回停在几号节点，没路了返回 0。0 号节点的 pass 和 end 永远是 0，所以调用的人不用特判
int walk(const string& s) {
    int u = 1;
    for (char ch : s) {
        u = tr[u][ch - 'a'];
        if (!u) return 0;
    }
    return u;
}

void erase(const string& s) {
    if (end_[walk(s)] == 0) return;
    int u = 1;
    pass_[u]--;
    for (char ch : s) {
        int& to = tr[u][ch - 'a'];
        if (--pass_[to] == 0) {
            to = 0;  // 把路断开就行。下面的节点不会再被走到，浪费一点空间，但是不会出错
            return;
        }
        u = to;
    }
    end_[u]--;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    while (cin >> m) {
        cnt = 0;
        newNode();  // 建立根，正好是 1 号
        while (m--) {
            int op;
            string s;
            cin >> op >> s;
            if (op == 1) insert(s);
            else if (op == 2) erase(s);
            else if (op == 3) cout << (end_[walk(s)] ? "YES" : "NO") << "\n";
            else cout << pass_[walk(s)] << "\n";
        }
    }
    return 0;
}
