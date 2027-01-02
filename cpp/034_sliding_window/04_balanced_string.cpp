// 只有 Q W E R 四种字符的字符串，长度 n 是 4 的倍数。选一段子串，换成任意内容（长度不变），
// 让四种字符正好各有 n / 4 个。求这一段最短多长，本来就平衡就是 0
// 对应原库：class049/Code05_ReplaceTheSubstringForBalancedString.java
// 测试链接：https://leetcode.cn/problems/replace-the-substring-for-balanced-string/
//
// 输入：一个字符串（长度 1 到 1e5）
// 输出：最短的长度
// 样例输入：
// QQQW
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int balancedString(string s) {
    int n = s.size(), cnt[128] = {};
    for (char c : s) cnt[(int)c]++;
    // 换个角度：换掉的那一段，里面可以变成任何样子。所以只要外面剩下的，每种都不超过 n / 4，
    // 里面就一定能补齐。也就是说，窗口里必须包含所有多出来的字符，这就变成了最小覆盖子串
    int debt = 0;
    for (char c : {'Q', 'W', 'E', 'R'}) {
        int more = max(0, cnt[(int)c] - n / 4);  // 这种字符多出来几个
        cnt[(int)c] = -more;                     // 和上一题一样，负数表示还欠几个
        debt += more;
    }
    if (debt == 0) return 0;
    int ans = n;
    for (int l = 0, r = 0; r < n; r++) {
        if (cnt[(int)s[r]]++ < 0) debt--;
        if (debt == 0) {
            while (cnt[(int)s[l]] > 0) cnt[(int)s[l++]]--;
            ans = min(ans, r - l + 1);
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << balancedString(s) << "\n";
    return 0;
}
