// 机器不停地吐出 1 号球、2 号球、3 号球……袋子只能装 k 个。每来一个球，要么放进袋子，要么永远扔掉。
// 不管在什么时候停下来，吐出来过的每个球，在袋子里的机会都要一样大
// 对应原库：class107/Code01_ReservoirSampling.java
// 测试链接：https://leetcode.cn/problems/linked-list-random-node/ （袋子只装 1 个）
//
// 输入：一共吐出几个球 n，袋子能装几个 k，做几次实验
// 输出：每个球，有几次实验最后在袋子里。每个都应该接近 实验次数 * k / n
// 样例输入：
// 8 3 80000
// 样例输出：
// 1 号球：29955 次
// 2 号球：30081 次
// 3 号球：30289 次
// 4 号球：29819 次
// 5 号球：29958 次
// 6 号球：29943 次
// 7 号球：30031 次
// 8 号球：29924 次

#include <bits/stdc++.h>
using namespace std;

mt19937 rng(1);  // 做实验，用固定的种子，每次运行结果都一样。平时用的时候要换成时间

struct Pool {
    int k, n = 0;     // 袋子能装几个，一共来过几个
    vector<int> bag;  // 袋子

    Pool(int k) : k(k) {}

    void enter(int x) {
        n++;
        if (n <= k) {
            bag.push_back(x);  // 还没装满，直接放进去
            return;
        }
        int i = rng() % n;      // 0 到 n - 1，一共 n 种，机会一样大
        if (i < k) bag[i] = x;  // 小于 k 的有 k 种，所以留下来的机会是 k / n。扔掉第 i 个，正好也是随机的
    }
};

struct ListNode {
    int val;
    ListNode* next;
};

// ===== 提交区开始 =====
// 链表不知道有多长，每次随机返回一个，每个的机会都一样
class Solution {
    ListNode* head;
    mt19937 rng{random_device{}()};

public:
    Solution(ListNode* head) : head(head) {}

    int getRandom() {
        int ans = 0, n = 0;
        for (ListNode* p = head; p; p = p->next) {
            n++;
            if (rng() % n == 0) ans = p->val;  // 袋子只装 1 个，第 n 个留下来的机会是 1 / n
        }
        return ans;
    }
};
// ===== 提交区结束 =====

int main() {
    int n, k, times;
    cin >> n >> k >> times;
    vector<int> cnt(n + 1);
    for (int t = 0; t < times; t++) {
        Pool p(k);
        for (int x = 1; x <= n; x++) p.enter(x);
        for (int x : p.bag) cnt[x]++;
    }
    for (int x = 1; x <= n; x++) cout << x << " 号球：" << cnt[x] << " 次\n";
    return 0;
}
