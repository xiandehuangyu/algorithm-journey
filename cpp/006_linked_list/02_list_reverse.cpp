// 反转链表：单链表、双链表，以及竞赛常用的"数组模拟链表"
// 对应原库：class009/ListReverse.java
// 测试链接：https://leetcode.cn/problems/reverse-linked-list/
//
// 输入：第一行 n，第二行 n 个整数（链表从头到尾）
// 输出：
//   第 1 行：单链表反转后
//   第 2 行：双链表反转后，顺着 next 走
//   第 3 行：双链表反转后，从尾巴顺着 last 走回来（应当等于原顺序）
//   第 4 行：数组模拟的链表反转后
// 样例输入：
// 5
// 1 2 3 4 5
// 样例输出：
// 5 4 3 2 1
// 5 4 3 2 1
// 1 2 3 4 5
// 5 4 3 2 1

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
ListNode* reverseList(ListNode* head) {
    ListNode* pre = nullptr;  // 已经反转好的那一段的头
    while (head) {
        // 四步的顺序不能乱：
        ListNode* nx = head->next;  // 1. 先记住下一个。不记的话，第 2 步一改，后面整条链就找不到了
        head->next = pre;           // 2. 箭头掉头，指向前一个
        pre = head;                 // 3. 前一个的位置往前挪
        head = nx;                  // 4. 处理下一个
    }
    // 循环结束时 head 是空，pre 停在原来的最后一个节点，它就是新的头
    return pre;
}
// ===== 提交区结束 =====

struct DNode {
    int val;
    DNode *last = nullptr, *next = nullptr;
    DNode(int v) : val(v) {}
};

// 双链表：每个节点两个箭头，反转就是把这两个箭头互换
DNode* reverseDouble(DNode* head) {
    DNode* pre = nullptr;
    while (head) {
        DNode* nx = head->next;
        head->next = pre;
        head->last = nx;  // 比单链表只多这一句
        pre = head;
        head = nx;
    }
    return pre;
}

// 数组模拟链表：节点就是编号，val[i] 是 i 号节点的值，nxt[i] 是下一个节点的编号，0 表示空。
// 竞赛里为什么爱用它？不用 new（快），不会有野指针（崩了难查），调试时能直接打印整个数组。
const int N = 100005;
int val[N], nxt[N];

int reverseArrayList(int head) {
    int pre = 0;
    while (head) {
        int nx = nxt[head];  // 和指针版一模一样的四步，只是把 head->next 换成 nxt[head]
        nxt[head] = pre;
        pre = head;
        head = nx;
    }
    return pre;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    // 从后往前建链表最省事：每次新建节点，让它指向当前的头
    ListNode* h1 = nullptr;
    for (int i = n - 1; i >= 0; i--) h1 = new ListNode(a[i], h1);
    for (ListNode* p = reverseList(h1); p; p = p->next) cout << p->val << " ";
    cout << "\n";

    DNode* h2 = nullptr;
    for (int i = n - 1; i >= 0; i--) {
        DNode* cur = new DNode(a[i]);
        cur->next = h2;
        if (h2) h2->last = cur;
        h2 = cur;
    }
    DNode *p = reverseDouble(h2), *tail = nullptr;
    for (; p; p = p->next) cout << p->val << " ", tail = p;
    cout << "\n";
    for (; tail; tail = tail->last) cout << tail->val << " ";
    cout << "\n";

    for (int i = 1; i <= n; i++) val[i] = a[i - 1], nxt[i] = i < n ? i + 1 : 0;
    for (int i = reverseArrayList(n ? 1 : 0); i; i = nxt[i]) cout << val[i] << " ";
    cout << "\n";
    // 竞赛和刷题里 new 出来的节点一般不 delete，程序结束系统会统一回收
    return 0;
}
