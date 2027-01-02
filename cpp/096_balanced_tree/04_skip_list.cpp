// 题目和 01 一样：维护一堆数，一共 6 种操作
// 1 x：加一个 x
// 2 x：删一个 x（有好几个，只删一个）
// 3 x：比 x 小的有几个，再加 1，叫 x 的排名
// 4 x：从小到大排好，第 x 个是谁
// 5 x：比 x 小的数里，最大的是谁（没有就打印 -2147483648）
// 6 x：比 x 大的数里，最小的是谁（没有就打印 2147483647）
// 这个文件用跳表来做：从小到大连成一条链，再在上面修几层快车道
// 对应原库：class149/SkipList1.java、class149/SkipList2.java
// 测试链接：https://www.luogu.com.cn/problem/P3369
//
// 输入：第一行 n（最大 10^5）。后面 n 行，每行两个数 op x（|x| 最大 10^7）
// 输出：每个 3、4、5、6 操作，打印一行答案
// 样例输入：
// 10
// 1 106465
// 4 1
// 1 317721
// 1 460929
// 1 644985
// 1 84185
// 1 89851
// 6 81968
// 1 492737
// 5 493598
// 样例输出：
// 106465
// 84185
// 492737

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const int H = 17;  // 最多 17 层。每上一层，人数大约少一半，2^17 比 10 万大，够了

int key[N], cnt[N];  // key[i]：第 i 个点放的数；cnt[i]：这个数有几个
int lv[N];           // 第 i 个点有几层：第 0 层到第 lv[i] - 1 层
int nxt[N][H];       // nxt[i][j]：在第 j 层，i 的右边是谁，0 表示没有了
int len[N][H];       // len[i][j]：从 i 走这一步，会走过几个数（算上走到的那个点的，不算 i 的）
int tot, total;      // tot：用到第几个点了；total：一共有几个数

// 第 0 个点是排头，不放数，每一层都从它出发。没有人会指着排头，所以 0 也可以用来表示"没有了"
int last[H], pos[H];  // 去找 x 的路上，第 j 层最后停在 last[j]，到这里一共走过了 pos[j] 个数
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// 每一层都走到"再走一步，就不比 x 小了"为止，把停的地方记下来
void find(int x) {
    int i = 0, c = 0;
    for (int j = H - 1; j >= 0; j--) {
        while (nxt[i][j] && key[nxt[i][j]] < x) {
            c += len[i][j];
            i = nxt[i][j];
        }
        last[j] = i;
        pos[j] = c;
    }
}

void insert(int x) {
    find(x);
    total++;
    for (int j = 0; j < H; j++) len[last[j]][j]++;  // 每一层停下来的下一步，都会走过新来的 x
    int i = nxt[last[0]][0];                        // 第一个不比 x 小的
    if (i && key[i] == x) {
        cnt[i]++;
        return;
    }
    i = ++tot;
    key[i] = x;
    cnt[i] = 1;
    lv[i] = 1;
    while (lv[i] < H && rng() % 2) lv[i]++;  // 扔硬币，正面就再高一层，反面就停
    for (int j = 0; j < lv[i]; j++) {
        int p = last[j], walk = pos[0] - pos[j] + 1;  // walk：从 p 走到 i，走过几个数
        nxt[i][j] = nxt[p][j];
        nxt[p][j] = i;
        len[i][j] = len[p][j] - walk;  // 原来的一步，断成两步
        len[p][j] = walk;
    }
}

void erase(int x) {
    find(x);
    int i = nxt[last[0]][0];
    if (!i || key[i] != x) return;  // 没有 x，不用删
    total--;
    for (int j = 0; j < H; j++) len[last[j]][j]--;
    if (--cnt[i]) return;
    for (int j = 0; j < lv[i]; j++) {  // 一个都不剩了：每一层都跨过它，两步并成一步
        int p = last[j];
        nxt[p][j] = nxt[i][j];
        len[p][j] += len[i][j];
    }
}

// 从小到大第 k 个是谁
int getKth(int k) {
    int i = 0;
    for (int j = H - 1; j >= 0; j--)
        while (nxt[i][j] && len[i][j] < k) {  // 走这一步，还不到第 k 个，就可以走
            k -= len[i][j];
            i = nxt[i][j];
        }
    return key[nxt[i][0]];  // 停在第 k 个的前面，再走一步就是
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        int op, x;
        cin >> op >> x;
        if (op == 1) {
            insert(x);
        } else if (op == 2) {
            erase(x);
        } else if (op == 3) {
            find(x);
            cout << pos[0] + 1 << "\n";  // 走到最底下，走过的全是比 x 小的
        } else if (op == 4) {
            cout << getKth(x) << "\n";
        } else if (op == 5) {
            find(x);
            cout << (last[0] ? key[last[0]] : INT_MIN) << "\n";  // 停下来的点，就是比 x 小的里最大的
        } else {
            find(x + 1);
            int i = nxt[last[0]][0];
            cout << (i ? key[i] : INT_MAX) << "\n";  // 第一个不比 x + 1 小的，就是第一个比 x 大的
        }
    }
    return 0;
}
