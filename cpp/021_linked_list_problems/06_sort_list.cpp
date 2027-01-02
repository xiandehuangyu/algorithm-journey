// 链表排序：时间 O(n log n)，额外空间 O(1)，而且稳定
// 对应原库：class034/Code06_SortList.java
// 测试链接：https://leetcode.cn/problems/sort-list/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：第一行是排好序的链表；第二行是每个节点原来排第几（从 1 开始），用来看稳定性：值相同的，编号应该从小到大
// 样例输入：
// 6
// 4 2 1 3 2 1
// 样例输出：
// 1 1 2 2 3 4
// 3 6 2 5 4 1

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
// 从 s 开始保留 k 个节点，断开后面的，返回后面那一段的头。
// s 是空、或者不够 k 个，都返回空，调用的地方就不用特判了
ListNode* cut(ListNode* s, int k) {
    while (s && --k) s = s->next;
    if (!s) return nullptr;
    ListNode* rest = s->next;
    s->next = nullptr;  // 必须断开，否则合并时不知道这一段到哪里结束
    return rest;
}

// 合并 a、b 两条有序链表，接到 pre 后面，返回合并之后的最后一个节点（下一组要接在它后面）
ListNode* merge(ListNode* pre, ListNode* a, ListNode* b) {
    while (a && b) {
        // 相等时先取 a（原来就在前面的），这样才稳定
        if (a->val <= b->val) pre->next = a, a = a->next;
        else pre->next = b, b = b->next;
        pre = pre->next;
    }
    pre->next = a ? a : b;
    while (pre->next) pre = pre->next;  // 走到最后。每个节点最多多走一次，不影响复杂度
    return pre;
}

// 归并排序的非递归写法（第 11 章）：先 1 个 1 个地合并，再 2 个 2 个，再 4 个 4 个……
// 为什么不用递归：递归要用 O(log n) 的系统栈，不满足额外空间 O(1)
// 为什么数组做不到 O(1)：数组合并时需要辅助数组，而链表合并只改箭头
ListNode* sortList(ListNode* head) {
    int n = 0;
    for (ListNode* p = head; p; p = p->next) n++;
    ListNode dummy;
    dummy.next = head;
    for (int step = 1; step < n; step *= 2) {
        ListNode *pre = &dummy, *cur = dummy.next;  // 不能写 cur = head，上一轮之后 head 可能不在最前面了
        while (cur) {
            ListNode* a = cur;
            ListNode* b = cut(a, step);
            cur = cut(b, step);  // 先记住下一组从哪开始，再合并
            pre = merge(pre, a, b);
        }
    }
    return dummy.next;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    ListNode* head = nullptr;
    unordered_map<ListNode*, int> id;
    for (int i = n - 1; i >= 0; i--) head = new ListNode(a[i], head), id[head] = i + 1;
    head = sortList(head);
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << "\n";
    for (ListNode* p = head; p; p = p->next) cout << id[p] << " ";
    cout << "\n";
    return 0;
}
