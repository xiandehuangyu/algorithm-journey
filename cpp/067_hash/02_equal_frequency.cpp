// 一串数字。有几个不同的子串，里面出现过的每一种数字，出现的次数都一样多？
// 对应原库：class105/Code02_NumberOfUniqueString.java
// 测试链接：https://leetcode.cn/problems/unique-substrings-with-equal-digit-frequency/ （会员题）
//
// 输入：一个只有数字的字符串，最长 1000
// 输出：个数，内容一样的只算一次
// 样例输入：
// 1212
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
typedef unsigned long long ull;
static const ull P = (1ULL << 61) - 1;  // 一个很大的质数
// 进制，每次运行都随机选。这样没有人能提前准备好数据，让它出错
ull B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;

// a * b 对 P 取余，a 和 b 都要小于 P
ull mul(ull a, ull b) {
    __int128 x = (__int128)a * b;
    // 2^61 除以 P 余 1，所以"高位 * 2^61 + 低位"的余数，就是"高位 + 低位"。比 % 快很多
    ull r = (ull)(x >> 61) + (ull)(x & P);
    return r >= P ? r - P : r;
}

int equalDigitFrequency(string s) {
    int n = s.size();
    unordered_set<ull> st;  // 只存哈希值，不存子串，不然放不下
    for (int i = 0; i < n; i++) {
        vector<int> cnt(10);
        ull h = 0;
        int mx = 0, kinds = 0;  // 出现最多的有几次，一共出现过几种
        for (int j = i; j < n; j++) {
            // 后面多一个字符，哈希值只要再算一步，不用从头来
            h = (mul(h, B) + s[j]) % P;
            int& c = cnt[s[j] - '0'];
            if (c == 0) kinds++;
            mx = max(mx, ++c);
            // 每一种都不超过 mx 次。总个数正好是 mx * kinds，就说明每一种都是 mx 次
            if (mx * kinds == j - i + 1) st.insert(h);
        }
    }
    return st.size();
}
// ===== 提交区结束 =====

int main() {
    string s;
    cin >> s;
    cout << equalDigitFrequency(s) << "\n";
    return 0;
}
