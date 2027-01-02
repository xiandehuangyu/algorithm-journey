// 数组里选两个数（可以是同一个），异或的结果最大是多少
// 对应原库：class045/Code02_TwoNumbersMaximumXor.java
// 测试链接：https://leetcode.cn/problems/maximum-xor-of-two-numbers-in-an-array/
//
// 输入：第一行 n，第二行 n 个整数（1 <= n <= 2e5，0 <= 每个数 < 2^31）
// 输出：最大的异或结果
// 样例输入：
// 6
// 3 10 5 25 2 8
// 样例输出：
// 28

#include <bits/stdc++.h>
using namespace std;

// 写法 1：前缀树。把每个数看成长度 31 的 01 字符串，从高位到低位放进去
// ===== 提交区1开始 =====
// 每个数新建 31 个节点的话要 620 万，但是上面几层是公用的：第 d 层最多 2^d 个节点，也最多 n 个。
// 加起来最多 3062143 个。原库开的是 3000001，极端数据下会差一点点
// 加 static inline，是为了能整段粘贴进 class Solution：普通的成员数组这么大，对象放在栈上会爆栈；
// static 的数组不属于某个对象，放在全局的空间里
static const int N = 3062150;
static inline int tr[N][2];
int cnt;

int newNode() {
    cnt++;
    tr[cnt][0] = tr[cnt][1] = 0;
    return cnt;
}

int findMaximumXOR(vector<int>& nums) {
    cnt = 0;
    newNode();
    for (int x : nums) {
        int u = 1;
        // 从高位开始：高位的一个 1，比后面所有低位加起来还大，所以要优先满足高位
        for (int i = 30; i >= 0; i--) {
            int c = x >> i & 1;
            if (!tr[u][c]) tr[u][c] = newNode();
            u = tr[u][c];
        }
    }
    int ans = 0;
    for (int x : nums) {
        int u = 1, cur = 0;
        for (int i = 30; i >= 0; i--) {
            int c = x >> i & 1;
            // 想让这一位的结果是 1，就要找一个相反的。有就走过去，没有只能走相同的
            // 两条路不会都没有：每个数都正好是 31 位，走到这里的数，下一位不是 0 就是 1
            if (tr[u][c ^ 1]) cur |= 1 << i, u = tr[u][c ^ 1];
            else u = tr[u][c];
        }
        ans = max(ans, cur);
    }
    return ans;
}
// ===== 提交区1结束 =====

// 写法 2：哈希表。从高位到低位，一位一位地确定答案
// 提交时改名为 findMaximumXOR
// ===== 提交区2开始 =====
int findMaximumXOR2(vector<int>& nums) {
    int ans = 0;
    for (int i = 30; i >= 0; i--) {
        int want = ans | 1 << i;  // 前面的位已经定了，希望这一位也是 1
        unordered_set<int> st;
        for (int x : nums) {
            int p = x >> i << i;  // 只看第 i 位以及更高的，低位全部变成 0
            // 需要的另一个数是 want ^ p（第 17 章：a ^ b = c，那么 b = a ^ c）
            if (st.count(want ^ p)) {
                ans = want;
                break;
            }
            st.insert(p);
        }
    }
    return ans;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int ans = findMaximumXOR(a);
    cout << ans << "\n";
    if (findMaximumXOR2(a) != ans) cout << "两种写法结果不同，出错了\n";
    return 0;
}
