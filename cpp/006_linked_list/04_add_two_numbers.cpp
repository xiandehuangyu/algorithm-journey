// 两数相加（链表逆序存储每一位）
// 对应原库：class011/AddTwoNumbers.java
// 测试链接：https://leetcode.cn/problems/add-two-numbers/
//
// 输入：第一行 n m；第二行 n 个数字；第三行 m 个数字（都是低位在前）
// 输出：和，同样低位在前
// 样例输入（表示 342 + 465 = 807）：
// 3 3
// 2 4 3
// 5 6 4
// 样例输出：
// 7 0 8

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
ListNode* addTwoNumbers(ListNode* h1, ListNode* h2) {
    // 数字逆序存反而方便：列竖式本来就从个位开始加，链表头正好就是个位
    ListNode dummy;
    ListNode* tail = &dummy;
    int carry = 0;  // 进位
    // 三个条件用"或"连起来：任何一个数还有位没加，或者还剩进位，就继续。
    // 把 carry 也写进条件，最后多出来的那一位（比如 5+5=10）就不用在循环外单独补了
    while (h1 || h2 || carry) {
        int sum = carry;
        // 短的那个数用完了，就当它高位是 0，也就是不加
        if (h1) sum += h1->val, h1 = h1->next;
        if (h2) sum += h2->val, h2 = h2->next;
        tail = tail->next = new ListNode(sum % 10);  // 这一位留下个位
        carry = sum / 10;                            // 十位进上去
    }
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
    ListNode* h1 = build(n);
    ListNode* h2 = build(m);
    for (ListNode* p = addTwoNumbers(h1, h2); p; p = p->next) cout << p->val << " ";
    cout << "\n";
    return 0;
}
