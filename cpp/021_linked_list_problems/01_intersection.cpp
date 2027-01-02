// 两条无环链表相交的第一个节点
// 对应原库：class034/Code01_IntersectionOfTwoLinkedLists.java
// 测试链接：https://leetcode.cn/problems/intersection-of-two-linked-lists/
//
// 输入：第一行 n m k：A 独有的节点数、B 独有的节点数、两条链表公共的节点数（k = 0 表示不相交）
//       接下来三行，分别是这三段的值（某一段是 0 个，就是空行）
// 输出：两行，分别是两种写法的结果：相交节点是 A 的第几个节点（从 1 开始），不相交输出 0
// 样例输入（A 是 4 1 8 4 5，B 是 5 6 1 8 4 5，从 8 开始公共）：
// 2 3 3
// 4 1
// 5 6 1
// 8 4 5
// 样例输出：
// 3
// 3

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// 写法 1：先让长的走掉多出来的部分，再一起走
// ===== 提交区1开始 =====
ListNode* getIntersectionNode(ListNode* h1, ListNode* h2) {
    if (!h1 || !h2) return nullptr;
    // diff 最后等于 A 的长度减 B 的长度。只用一个变量：走 A 时加，走 B 时减
    int diff = 0;
    ListNode *a = h1, *b = h2;
    while (a->next) a = a->next, diff++;
    while (b->next) b = b->next, diff--;
    // 相交之后只有一条路，所以两条链表的最后一个节点一定是同一个。不是，就没有相交
    // 注意比较的是指针，也就是"是不是同一个节点"，而不是比较 val
    if (a != b) return nullptr;
    a = diff >= 0 ? h1 : h2;  // a 是长的
    b = diff >= 0 ? h2 : h1;  // b 是短的
    for (int i = abs(diff); i > 0; i--) a = a->next;
    // 现在两边离终点一样远，同时走，第一次碰面就是答案
    while (a != b) a = a->next, b = b->next;
    return a;
}
// ===== 提交区1结束 =====

// 写法 2：走完自己的，接着走对方的
// 提交时改名为 getIntersectionNode
// ===== 提交区2开始 =====
ListNode* getIntersectionNode2(ListNode* h1, ListNode* h2) {
    ListNode *a = h1, *b = h2;
    // 两个人走的总路程都是 A 的长度 + B 的长度，所以一定同时到达终点。
    // 既然同时到终点，而最后那一段公共的路又一样长，那么就会同时到达相交的位置。
    // 不相交时，两个人会同时变成空，循环也会停，返回空
    while (a != b) {
        a = a ? a->next : h2;  // 判断的是 a 而不是 a->next：必须让 a 有机会变成空，否则不相交时会死循环
        b = b ? b->next : h1;
    }
    return a;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    // 读入 cnt 个数，建成链表，最后一个节点接到 tail 上
    auto build = [](int cnt, ListNode* tail) {
        vector<int> v(cnt);
        for (int& x : v) cin >> x;
        for (int i = cnt - 1; i >= 0; i--) tail = new ListNode(v[i], tail);
        return tail;
    };
    // 公共部分最后才读到，所以先建好前两段，再把它们的末尾接过去
    ListNode *h1 = build(n, nullptr), *h2 = build(m, nullptr), *common = build(k, nullptr);
    auto link = [&](ListNode*& h) {
        ListNode** p = &h;  // p 指向"某个箭头本身"，走到最后一个空箭头，把它改成 common
        while (*p) p = &(*p)->next;
        *p = common;
    };
    link(h1), link(h2);
    auto index = [&](ListNode* t) {
        if (!t) return 0;
        int i = 1;
        for (ListNode* p = h1; p != t; p = p->next) i++;
        return i;
    };
    cout << index(getIntersectionNode(h1, h2)) << "\n";
    cout << index(getIntersectionNode2(h1, h2)) << "\n";
    return 0;
}
