// 把 s1 重复 n1 遍，从里面删掉一些字符，剩下的能不能是 s2 重复很多遍。最多有几个"s2 重复 n2 遍"
// 对应原库：class129/Code03_CountRepetitions.java
// 测试链接：https://leetcode.cn/problems/count-the-repetitions/
//
// 输入：一行四个，s1 n1 s2 n2。s1 和 s2 最长 100，n1 和 n2 最大 100 万
// 输出：最多有几个
// 样例输入：
// bac 5 ab 2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int getMaxRepetitions(string s1, int n1, string s2, int n2) {
    const int P = 27;  // s1 全都拼起来，最长 1 亿，所以 s2 最多 1 亿个，小于 2^27
    int n = s1.size();
    // nxt[i][c]：从 s1 的第 i 个字符开始，要走几个字符，才能走到一个 c。s1 走完了，就从头再来
    vector<vector<int>> nxt(n, vector<int>(26));
    vector<int> pos(26, -1);  // 最近的 c 在哪里
    for (int i = 2 * n - 1; i >= 0; i--) {
        pos[s1[i % n] - 'a'] = i;
        if (i < n)
            for (int c = 0; c < 26; c++) nxt[i][c] = pos[c] - i + 1;
    }
    for (char c : s2)
        if (pos[c - 'a'] == -1) return 0;  // s1 里没有这个字符，一个都拼不出来
    // len[p][i]：从 s1 的第 i 个字符开始，拼出 2^p 个 s2，要走几个字符
    vector<vector<long long>> len(P, vector<long long>(n));
    for (int i = 0; i < n; i++)
        for (char c : s2) len[0][i] += nxt[(i + len[0][i]) % n][c - 'a'];
    for (int p = 1; p < P; p++)
        for (int i = 0; i < n; i++) {
            long long x = len[p - 1][i];
            len[p][i] = x + len[p - 1][(i + x) % n];  // 先拼一半，从停下来的地方，再拼一半
        }
    long long at = 0, total = (long long)n * n1;
    int cnt = 0;
    for (int p = P - 1; p >= 0; p--) {  // 从大到小试，走得下就走
        long long x = len[p][at % n];
        if (at + x <= total) at += x, cnt += 1 << p;
    }
    return cnt / n2;
}
// ===== 提交区结束 =====

int main() {
    string s1, s2;
    int n1, n2;
    cin >> s1 >> n1 >> s2 >> n2;
    cout << getMaxRepetitions(s1, n1, s2, n2) << "\n";
    return 0;
}
