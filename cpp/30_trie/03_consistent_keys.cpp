// 密匙是一个数组。b 和 a 一致：b 不比 a 长，而且 b 的每一对相邻数字的差，和 a 对应位置的差都相等。
// 给很多个 b 和很多个 a，对每个 b，求有几个 a 和它一致
// 对应原库：class045/Code01_CountConsistentKeys.java
// 测试链接：https://www.nowcoder.com/practice/c552d3b4dfda49ccb883a6371d9a6932
//
// 输入：第一行 m n；接下来 m 行是 b，n 行是 a，每行先是长度，再是数字（所有 a 的数字一共不超过 1e5 个，b 也是）
// 输出：一行 m 个数
// 样例输入：
// 2 3
// 3 1 2 3
// 2 5 9
// 4 11 12 13 20
// 2 7 8
// 3 0 4 1
// 样例输出：
// 1 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// a 的数字最多 1e5 个，每个差最多 12 个字符（负号、10 位数字、分隔符），最多 120 万个节点
// 加 static inline，是为了能整段粘贴进 class Solution：普通的成员数组这么大，对象放在栈上会爆栈；
// static 的数组不属于某个对象，放在全局的空间里
static const int N = 1200005;
static inline int tr[N][12], pass_[N];
int cnt;

// 12 种字符：0~9，# 是 10，负号是 11
int id(char c) { return c == '#' ? 10 : c == '-' ? 11 : c - '0'; }

// 把数组变成"差"的字符串，每个差后面跟一个 #。比如 [3, 6, 50, 10] -> "3#44#-40#"
string toStr(const vector<int>& a) {
    string s;
    for (int i = 1; i < (int)a.size(); i++) {
        // 先变成 long long 再减：10 亿减去负 10 亿是 20 亿，虽然还没超过 int，但是数据再大一点就会溢出
        s += to_string((long long)a[i] - a[i - 1]);
        // 必须有分隔符，不然 [1, 23] 和 [12, 3] 都会变成 "123"。
        // 必须放在每个差的后面，不然查 "4" 时，"44" 也会被算进去
        s += '#';
    }
    return s;
}

int newNode() {
    cnt++;
    memset(tr[cnt], 0, sizeof(tr[cnt]));
    pass_[cnt] = 0;
    return cnt;
}

vector<int> countConsistentKeys(vector<vector<int>>& b, vector<vector<int>>& a) {
    cnt = 0;
    newNode();
    for (auto& v : a) {
        int u = 1;
        pass_[u]++;  // 根也要加。b 只有一个数时，没有差，字符串是空的，查询会停在根上，和所有的 a 都一致
        for (char ch : toStr(v)) {
            int& to = tr[u][id(ch)];
            if (!to) to = newNode();
            u = to;
            pass_[u]++;
        }
    }
    vector<int> ans;
    for (auto& v : b) {
        int u = 1;
        for (char ch : toStr(v)) u = tr[u][id(ch)];  // 没路时 u 变成 0，之后 tr[0][...] 都是 0，会一直停在 0，不用特判
        ans.push_back(pass_[u]);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    vector<vector<int>> b(m), a(n);
    for (auto* g : {&b, &a}) {
        for (auto& v : *g) {
            int k;
            cin >> k;
            v.resize(k);
            for (int& x : v) cin >> x;
        }
    }
    for (int x : countConsistentKeys(b, a)) cout << x << " ";
    cout << "\n";
    return 0;
}
