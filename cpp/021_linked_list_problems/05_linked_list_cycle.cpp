// 返回链表的第一个入环节点，没有环返回空，额外空间 O(1)
// 对应原库：class034/Code05_LinkedListCycleII.java
// 测试链接：https://leetcode.cn/problems/linked-list-cycle-ii/
//
// 输入：第一行 n pos：节点个数，最后一个节点的 next 指向第几个节点（从 0 开始，-1 表示没有环）
//       第二行 n 个整数
// 输出：入环节点是第几个（从 0 开始），没有环输出 -1
// 样例输入：
// 4 1
// 3 2 0 -4
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
ListNode* detectCycle(ListNode* head) {
    ListNode *slow = head, *fast = head;
    // 没有环，快的会先走到空，循环结束
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        // 必须先走再比较：一开始两个都在 head，先比较的话会马上"相遇"
        if (slow == fast) {
            // 相遇之后，一个回到起点，两个都改成每次走 1 步，再次相遇的地方就是入环节点。
            // 证明见讲解：起点到入环点的距离 = 相遇点继续往前走到入环点的距离（可能多绕几圈）
            fast = head;
            while (slow != fast) slow = slow->next, fast = fast->next;
            return slow;
        }
    }
    return nullptr;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, pos;
    cin >> n >> pos;
    vector<ListNode*> a(n);
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        a[i] = new ListNode(v);
        if (i) a[i - 1]->next = a[i];
    }
    if (n && pos >= 0) a[n - 1]->next = a[pos];
    ListNode* p = detectCycle(n ? a[0] : nullptr);
    // 用"是不是同一个节点"来找编号，不能用值，因为值可能重复
    int ans = p ? find(a.begin(), a.end(), p) - a.begin() : -1;
    cout << ans << "\n";
    return 0;
}
