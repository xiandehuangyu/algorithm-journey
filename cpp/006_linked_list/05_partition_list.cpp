// 划分链表：小于 x 的放前面，大于等于 x 的放后面，各自内部顺序不变
// 对应原库：class012/PartitionList.java
// 测试链接：https://leetcode.cn/problems/partition-list/
//
// 输入：第一行 n x；第二行 n 个整数
// 输出：划分后的链表
// 样例输入：
// 6 3
// 1 4 3 2 5 2
// 样例输出：
// 1 2 2 4 3 5

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
ListNode* partition(ListNode* head, int x) {
    // 思路就像分拣快递：准备两条空传送带，逐个看，小的放左边那条，大的放右边那条，最后首尾相接。
    // 每个节点都是接在尾巴上，所以各自内部的先后顺序自然保持不变。
    // 两条都用哨兵节点，就不用判断"这条是不是还没有头"
    ListNode small, big;
    ListNode *sTail = &small, *bTail = &big;
    for (; head; head = head->next) {
        if (head->val < x) sTail = sTail->next = head;
        else bTail = bTail->next = head;
    }
    // 必须断开！大链的最后一个节点，它原来的 next 可能还指着某个小节点，
    // 不断开的话，拼起来就成了环，遍历会死循环
    bTail->next = nullptr;
    sTail->next = big.next;  // 小链接上大链。如果没有小于 x 的，small.next 直接就是大链的头，也对
    return small.next;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    ListNode dummy, *tail = &dummy;
    for (int i = 0, v; i < n; i++) cin >> v, tail = tail->next = new ListNode(v);
    for (ListNode* p = partition(dummy.next, x); p; p = p->next) cout << p->val << " ";
    cout << "\n";
    return 0;
}
