// 写一个文本编辑器。一开始是空的，光标在最前面。一共 6 种操作：
// Move k：光标移到第 k 个字符的后面
// Insert n s：在光标后面插入长度 n 的字符串 s，光标不动
// Delete n：删掉光标后面的 n 个字符，光标不动
// Get n：打印光标后面的 n 个字符，光标不动
// Prev：光标往前移一个
// Next：光标往后移一个
// 对应原库：class172/Code06_TextEditor1.java、class172/Code06_TextEditor2.java
// 测试链接：https://www.luogu.com.cn/problem/P4008
//
// 输入：第一行 t，有几个操作。后面是 t 个操作。Insert 的字符串里可能夹着换行，不算在 n 个里面，要跳过
//       Move 最多 5 万个，Insert 和 Delete 一共最多 4000 个，Prev 和 Next 一共最多 20 万个，
//       插入的字符一共最多 2 × 1024 × 1024 个
// 输出：每个 Get，打印一行
// 样例输入：
// 15
// Insert 26
// abcdefghijklmnop
// qrstuv wxy
// Move 15
// Delete 11
// Move 5
// Insert 1
// ^
// Next
// Insert 1
// _
// Next
// Next
// Insert 4
// .\/.
// Get 4
// Prev
// Insert 1
// ^
// Move 0
// Get 22
// 样例输出：
// .\/.
// abcde^_^f.\/.ghijklmno

#include <bits/stdc++.h>
using namespace std;

const int B = 3000;  // 一块最多几个字

list<string> t;  // 整篇文章：一块一块的字，前后连起来
typedef list<string>::iterator it;

// 在第 p 个字的后面切一刀，返回后面那一半的第一块
it cut(int p) {
    it i = t.begin();
    while (i != t.end() && p >= (int)i->size()) {  // 一块一块地跳
        p -= i->size();
        i++;
    }
    if (p) {  // 停在了一块的中间：后面的字搬出去，成为新的一块
        t.insert(next(i), i->substr(p));
        i->resize(p);
        i++;
    }
    return i;
}

// 切来切去，短的块会越来越多，走起来就慢了。挨着的两块，加起来放得下的，就合成一块
void tidy() {
    for (it i = t.begin(); i != t.end();) {
        it j = next(i);
        if (j != t.end() && i->size() + j->size() <= B) {
            *i += *j;
            t.erase(j);
        } else {
            i++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, pos = 0;  // pos：光标在第几个字的后面
    cin >> m;
    while (m--) {
        string op, s;
        int n;
        cin >> op;
        if (op == "Move") {
            cin >> pos;
        } else if (op == "Prev") {
            pos--;
        } else if (op == "Next") {
            pos++;
        } else if (op == "Insert") {
            cin >> n;
            while ((int)s.size() < n) {
                char c = cin.get();
                if (c >= 32) s += c;  // 换行不要
            }
            it i = cut(pos);
            for (int j = 0; j < n; j += B) t.insert(i, s.substr(j, B));  // 每块 B 个字，依次放在 i 的前面
            tidy();
        } else if (op == "Delete") {
            cin >> n;
            it i = cut(pos), j = cut(pos + n);  // 切两刀，中间的整块扔掉
            t.erase(i, j);
            tidy();
        } else {
            cin >> n;
            it i = t.begin();
            int p = pos;
            for (; p >= (int)i->size(); i++) p -= i->size();
            for (; n; i++) {  // 只是看，不用切
                s = i->substr(p, n);
                cout << s;
                n -= s.size();
                p = 0;  // 后面的块，都从头开始看
            }
            cout << "\n";
        }
    }
    return 0;
}
