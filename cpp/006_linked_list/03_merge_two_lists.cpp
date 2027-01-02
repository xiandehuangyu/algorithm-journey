// 合并两个有序链表
// 对应原库：class010/MergeTwoLists.java
// 测试链接：https://leetcode.cn/problems/merge-two-sorted-lists/
//
// 输入：第一行 n m；第二行 n 个升序整数；第三行 m 个升序整数（长度可以是 0，对应的行留空）
// 输出：合并后的升序链表
// 样例输入：
// 3 3
// 1 2 4
// 1 3 4
// 样例输出：
// 1 1 2 3 4 4

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
ListNode* mergeTwoLists(ListNode* h1, ListNode* h2) {
    // 哨兵节点（假头）：真正的答案从 dummy.next 开始。
    // 为什么要它？如果没有它，第一个节点没有"前一个"可以接，就得像原库那样先单独挑出头节点；
    // 有了它，每个节点都有前一个，第一个节点和后面的节点写法完全相同，空链表也不用特判。
    ListNode dummy;
    ListNode* pre = &dummy;  // pre 永远指向"已合并部分的最后一个节点"
    while (h1 && h2) {
        // 谁小接谁。相等时接 h1，保持先后顺序（稳定）
        if (h1->val <= h2->val) pre->next = h1, h1 = h1->next;
        else pre->next = h2, h2 = h2->next;
        pre = pre->next;
    }
    // 一条走完了，另一条剩下的本来就有序，而且都不比前面小，一次接上即可，不用逐个搬
    pre->next = h1 ? h1 : h2;
    return dummy.next;
}
// ===== 提交区结束 =====

ListNode* build(int n) {
    ListNode dummy, *tail = &dummy;
    for (int i = 0, x; i < n; i++) cin >> x, tail = tail->next = new ListNode(x);
    return dummy.next;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    // 分两句写，不能写成 mergeTwoLists(build(n), build(m))：
    // C++ 不规定函数参数谁先算，有可能先读了第二行
    ListNode* h1 = build(n);
    ListNode* h2 = build(m);
    for (ListNode* p = mergeTwoLists(h1, h2); p; p = p->next) cout << p->val << " ";
    cout << "\n";
    return 0;
}
