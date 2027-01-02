// 写一个文本编辑器。一开始是空的，光标在最前面。一共 6 种操作：
// Move k：光标移到第 k 个字符的后面
// Insert n s：在光标后面插入长度 n 的字符串 s，光标不动
// Delete n：删掉光标后面的 n 个字符，光标不动
// Get n：打印光标后面的 n 个字符，光标不动
// Prev：光标往前移一个
// Next：光标往后移一个
// 对应原库：class152/Code03_TextEditor1.java、class152/Code03_TextEditor2.java、class152/Code03_TextEditor3.java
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

const int N = 2100005;

char key[N];
int ls[N], rs[N], sz[N];
unsigned pri[N];
int root, tot;
string out;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) { sz[i] = sz[ls[i]] + sz[rs[i]] + 1; }

// 前 k 个归 l，剩下的归 r。不看字符是什么，只看排在第几个
void split(int i, int k, int& l, int& r) {
    if (!i) {
        l = r = 0;
        return;
    }
    if (sz[ls[i]] + 1 <= k) {
        l = i;  // 自己和左边的，都在前 k 个里
        split(rs[i], k - sz[ls[i]] - 1, rs[i], r);
    } else {
        r = i;
        split(ls[i], k, l, ls[i]);
    }
    up(i);
}

int merge(int l, int r) {
    if (!l || !r) return l + r;
    if (pri[l] > pri[r]) {
        rs[l] = merge(rs[l], r);
        up(l);
        return l;
    }
    ls[r] = merge(l, ls[r]);
    up(r);
    return r;
}

// 左、自己、右，走出来就是从前到后
void print(int i) {
    if (!i) return;
    print(ls[i]);
    out += key[i];
    print(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t, pos = 0;  // pos：光标在第几个字符的后面
    cin >> t;
    while (t--) {
        string op;
        int n, l, m, r;
        cin >> op;
        if (op == "Move") {
            cin >> pos;
        } else if (op == "Prev") {
            pos--;
        } else if (op == "Next") {
            pos++;
        } else if (op == "Insert") {
            cin >> n;
            split(root, pos, l, r);
            while (n) {
                int c = cin.get();
                if (c < 32) continue;  // 换行，跳过
                int i = ++tot;
                key[i] = c;
                sz[i] = 1;
                pri[i] = rng();
                l = merge(l, i);
                n--;
            }
            root = merge(l, r);
        } else {
            cin >> n;
            split(root, pos + n, l, r);
            split(l, pos, l, m);  // m：光标后面的 n 个
            if (op == "Get") {
                print(m);
                out += '\n';
                l = merge(l, m);
            }
            root = merge(l, r);  // Delete 就不把 m 接回去
        }
    }
    cout << out;
    return 0;
}
