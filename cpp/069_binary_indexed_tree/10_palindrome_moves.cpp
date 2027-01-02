// 每次交换两个挨着的字符，最少几次，能把字符串变成回文？保证一定能变成
// 对应原库：class109/Code05_MinimumNumberOfMovesToMakePalindrome.java
// 测试链接：https://leetcode.cn/problems/minimum-number-of-moves-to-make-palindrome/
//
// 输入：一个只有小写字母的字符串，最长 2000
// 输出：最少几次
// 样例输入：
// aabcb
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minMovesToMakePalindrome(string s) {
    int n = s.size();
    vector<vector<int>> pos(26);  // 每种字母，还没有配对的位置，从左到右
    for (int i = 0; i < n; i++) pos[s[i] - 'a'].push_back(i);
    // to[i]：第 i 个字符，最后要去第几个位置，从 1 开始数，0 是还没有决定
    vector<int> to(n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (to[i]) continue;  // 它已经和左边的一个配好对了
        auto& p = pos[s[i] - 'a'];
        int j = p.back();  // 最靠右的一个同样的字母，和它配成一对
        p.pop_back();
        if (i == j) {
            to[i] = n / 2 + 1;  // 只剩它自己了，去正中间
        } else {
            k++;  // 第 k 对，一个放在左边第 k 个，一个放在右边第 k 个
            to[i] = k;
            to[j] = n + 1 - k;
        }
    }
    // 每个字符要去哪里都知道了。交换挨着的两个，最少的次数就是逆序对的个数
    vector<int> t(n + 1);
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        for (int x = to[i] - 1; x > 0; x -= x & -x) ans += t[x];  // 右边有几个比它小的
        for (int x = to[i]; x <= n; x += x & -x) t[x]++;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string s;
    cin >> s;
    cout << minMovesToMakePalindrome(s) << "\n";
    return 0;
}
