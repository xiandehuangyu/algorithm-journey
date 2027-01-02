// 每 k 个节点一组翻转链表，最后不足 k 个的保持原样
// 对应原库：class034/Code02_ReverseNodesInkGroup.java
// 测试链接：https://leetcode.cn/problems/reverse-nodes-in-k-group/
//
// 输入：第一行 n k，第二行 n 个整数
// 输出：翻转后的链表
// 样例输入：
// 5 2
// 1 2 3 4 5
// 样例输出：
// 2 1 4 3 5

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
ListNode* reverseKGroup(ListNode* head, int k) {
    // 原库单独处理第一组，因为第一组翻转后，整条链表的头会变。
    // 这里放一个哨兵，第一组也有"上一组的结尾"了，所有组写法相同
    ListNode dummy;
    dummy.next = head;
    ListNode* pre = &dummy;  // 上一组的结尾
    while (true) {
        ListNode* end = pre;
        for (int i = 0; i < k && end; i++) end = end->next;
        if (!end) break;  // 不够 k 个，保持原样，结束

        ListNode* start = pre->next;  // 这一组的第一个，翻转之后会变成最后一个
        ListNode* nxt = end->next;    // 下一组的第一个。必须现在就存下来，翻转会改掉 end->next

        // 就是普通的反转链表，只有两处不同：
        // 1) last 从 nxt 开始，而不是从空开始。这样翻转完，start 自动接着下一组
        // 2) 走到 nxt 就停，而不是走到空
        ListNode *last = nxt, *cur = start;
        while (cur != nxt) {
            ListNode* nx = cur->next;
            cur->next = last;
            last = cur;
            cur = nx;
        }

        pre->next = end;  // 上一组的结尾，接上这一组的新头
        pre = start;      // start 现在是这一组的结尾
    }
    return dummy.next;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    ListNode* head = nullptr;
    for (int i = n - 1; i >= 0; i--) head = new ListNode(a[i], head);
    for (ListNode* p = reverseKGroup(head, k); p; p = p->next) cout << p->val << " ";
    cout << "\n";
    return 0;
}
