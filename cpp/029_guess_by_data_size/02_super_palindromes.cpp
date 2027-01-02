// 超级回文数：自己是回文数，而且是某个回文数的平方，比如 484 = 22 * 22。求 [left, right] 里有几个
// 对应原库：class043/Code02_SuperPalindromes.java、Code02_SuperPalindromesCPP1.java、Code02_SuperPalindromesCPP2.java
// 测试链接：https://leetcode.cn/problems/super-palindromes/
//
// 输入：两个整数 left right（1 <= left <= right < 1e18）
// 输出：超级回文数的个数
// 样例输入：
// 4 1000
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// 写法 1：1e18 个数没法一个一个试。它的平方根只有 1e9；平方根也是回文数，由前一半决定，只有 1e5
// ===== 提交区1开始 =====
typedef long long ll;

// 用 seed 当前一半，拼出一个回文数。odd 是 true 时，中间那一位只出现一次
// 123 -> 123321（偶数长度），或者 12321（奇数长度）
ll build(ll seed, bool odd) {
    ll ans = seed;
    for (ll x = odd ? seed / 10 : seed; x; x /= 10) ans = ans * 10 + x % 10;
    return ans;
}

bool isPalindrome(ll x) {
    string s = to_string(x);
    return equal(s.begin(), s.end(), s.rbegin());  // 从前往后读，和从后往前读，一样
}

int superpalindromesInRange(string left, string right) {
    ll l = stoll(left), r = stoll(right);
    int ans = 0;
    for (ll seed = 1;; seed++) {
        // 同一个 seed，奇数长度的更短、更小。如果它的平方都超过 r 了，后面的只会更大，可以结束了
        ll a = build(seed, true), b = build(seed, false);
        if (a > 1000000000 || a * a > r) break;
        if (a * a >= l && isPalindrome(a * a)) ans++;
        // b 最大约 1e10，平方约 1e20，long long 装不下。Java 溢出后会得到一个错误的数，碰巧没有影响；
        // C++ 里有符号数溢出是未定义行为，所以必须先判断 b 的大小，再算平方
        if (b <= 1000000000 && b * b >= l && b * b <= r && isPalindrome(b * b)) ans++;
    }
    return ans;
}
// ===== 提交区1结束 =====

// 写法 2：打表。用写法 1 先在自己电脑上把答案全部跑出来，一共只有 70 个，直接贴进代码
// 提交时改名为 superpalindromesInRange
// ===== 提交区2开始 =====
const vector<long long> table = {
    1, 4, 9, 121, 484, 10201, 12321, 14641, 40804, 44944, 1002001, 1234321, 4008004, 100020001, 102030201,
    104060401, 121242121, 123454321, 125686521, 400080004, 404090404, 10000200001, 10221412201, 12102420121,
    12345654321, 40000800004, 1000002000001, 1002003002001, 1004006004001, 1020304030201, 1022325232201,
    1024348434201, 1210024200121, 1212225222121, 1214428244121, 1232346432321, 1234567654321, 4000008000004,
    4004009004004, 100000020000001, 100220141022001, 102012040210201, 102234363432201, 121000242000121,
    121242363242121, 123212464212321, 123456787654321, 400000080000004, 10000000200000001, 10002000300020001,
    10004000600040001, 10020210401202001, 10022212521222001, 10024214841242001, 10201020402010201,
    10203040504030201, 10205060806050201, 10221432623412201, 10223454745432201, 12100002420000121,
    12102202520220121, 12104402820440121, 12122232623222121, 12124434743442121, 12321024642012321,
    12323244744232321, 12343456865434321, 12345678987654321, 40000000800000004, 40004000900040004,
};

int superpalindromesInRange2(string left, string right) {
    long long l = stoll(left), r = stoll(right);
    // <= r 的个数，减去 < l 的个数（第 04 章）
    return upper_bound(table.begin(), table.end(), r) - lower_bound(table.begin(), table.end(), l);
}
// ===== 提交区2结束 =====

int main() {
    string l, r;
    cin >> l >> r;
    int ans = superpalindromesInRange(l, r);
    cout << ans << "\n";
    if (superpalindromesInRange2(l, r) != ans) cout << "两种写法结果不同，出错了\n";
    return 0;
}
