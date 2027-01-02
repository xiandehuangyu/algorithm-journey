// 两个字符串，如果相等，或者交换其中一个的两个字母之后相等，就叫相似。
// 相似的分在同一组，A 和 B 相似、B 和 C 相似，那么 A、B、C 都在一组。一共有几组（所有字符串的字母组成都相同）
// 对应原库：class056/Code04_SimilarStringGroups.java
// 测试链接：https://leetcode.cn/problems/similar-string-groups/
//
// 输入：第一行 n；接下来 n 行，每行一个字符串（1 <= n <= 300，长度 1 到 300，长度都相同）
// 输出：几组
// 样例输入：
// 4
// tars
// rats
// arts
// star
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[305];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int numSimilarGroups(vector<string>& strs) {
    int n = strs.size(), sets = n;
    for (int i = 0; i < n; i++) fa[i] = i;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            int x = find(i), y = find(j);
            if (x == y) continue;  // 已经在一组了，不用再比较字符串，能省不少时间
            int diff = 0;
            for (int k = 0; k < (int)strs[i].size() && diff <= 2; k++) diff += strs[i][k] != strs[j][k];
            // 字母组成相同，所以不可能正好 1 个位置不同。2 个位置不同，一定是互相交换了
            if (diff <= 2) fa[x] = y, sets--;
        }
    return sets;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<string> a(n);
    for (string& s : a) cin >> s;
    cout << numSimilarGroups(a) << "\n";
    return 0;
}
