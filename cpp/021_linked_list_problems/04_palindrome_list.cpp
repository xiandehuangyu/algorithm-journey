// 判断链表是不是回文（正着读和倒着读一样），额外空间 O(1)
// 对应原库：class034/Code04_PalindromeLinkedList.java
// 测试链接：https://leetcode.cn/problems/palindrome-linked-list/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：第一行是回文输出 1，不是输出 0；第二行是判断之后的链表（应该和输入一样）
// 样例输入：
// 5
// 1 2 3 2 1
// 样例输出：
// 1
// 1 2 3 2 1

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
// 第 06 章的反转链表，一字未改
ListNode* reverseList(ListNode* head) {
    ListNode* pre = nullptr;
    while (head) {
        ListNode* nx = head->next;
        head->next = pre;
        pre = head;
        head = nx;
    }
    return pre;
}

bool isPalindrome(ListNode* head) {
    if (!head || !head->next) return true;
    // 1. 快慢指针找中点。奇数个时，slow 停在正中间；偶数个时，停在左边那个中点。
    //    条件写成 fast->next && fast->next->next，就是为了偶数时停在左边：
    //    这样右半段从 slow->next 开始，左右一样长（奇数时左边多一个中点，不影响比较）
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) slow = slow->next, fast = fast->next->next;

    // 2. 把右半段反转，得到一条从尾巴往中间走的链表
    ListNode* tail = reverseList(slow->next);

    // 3. 两边同时往中间走，逐个比较。右边不会比左边长，所以右边走完就行
    bool ans = true;
    for (ListNode *l = head, *r = tail; r; l = l->next, r = r->next) {
        if (l->val != r->val) {
            ans = false;
            break;  // 这里不能直接 return，还要把链表恢复原样
        }
    }

    // 4. 再反转一次，恢复原样。题目没有要求，但是别人给你的数据，用完要还原
    slow->next = reverseList(tail);
    return ans;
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
    for (int i = n - 1; i >= 0; i--) head = new ListNode(a[i], head);
    cout << isPalindrome(head) << "\n";
    for (ListNode* p = head; p; p = p->next) cout << p->val << " ";
    cout << "\n";
    return 0;
}
