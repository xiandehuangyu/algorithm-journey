// 复制带随机指针的链表：每个节点除了 next，还有一个 random，指向任意一个节点或者空
// 对应原库：class034/Code03_CopyListWithRandomPointer.java
// 测试链接：https://leetcode.cn/problems/copy-list-with-random-pointer/
//
// 输入：第一行 n；接下来 n 行，每行两个数：节点的值，random 指向第几个节点（从 0 开始，-1 表示空）
// 输出：三段，每段 n 行，格式和输入相同：写法 1 的复制结果、写法 2 的复制结果、原链表（检查有没有被改坏）
// 样例输入：
// 3
// 7 -1
// 13 0
// 11 1
// 样例输出：
// 7 -1
// 13 0
// 11 1
// 7 -1
// 13 0
// 11 1
// 7 -1
// 13 0
// 11 1

#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *next, *random;
    Node(int v) : val(v), next(nullptr), random(nullptr) {}
};

// 写法 1：把新节点插在老节点后面，不用哈希表，额外空间 O(1)
// ===== 提交区1开始 =====
Node* copyRandomList(Node* head) {
    if (!head) return nullptr;
    // 第 1 遍：1 -> 2 -> 3 变成 1 -> 1' -> 2 -> 2' -> 3 -> 3'
    // 目的：以后知道老节点 x，就知道它的新节点是 x->next。这个位置关系代替了哈希表
    for (Node* cur = head; cur; cur = cur->next->next) {
        Node* copy = new Node(cur->val);
        copy->next = cur->next;  // 先让新节点抓住后面，再改老节点的箭头，否则后面会丢
        cur->next = copy;
    }
    // 第 2 遍：设置新节点的 random
    // cur 的 random 是 r，那么新节点的 random 就应该是 r 的新节点，也就是 r->next
    for (Node* cur = head; cur; cur = cur->next->next) {
        cur->next->random = cur->random ? cur->random->next : nullptr;
    }
    // 第 3 遍：把新老两条链表拆开。
    // 不能和第 2 遍合并：random 可能指向前面的节点，如果前面已经拆开了，r->next 就不再是 r 的新节点
    Node* ans = head->next;
    for (Node* cur = head; cur; cur = cur->next) {
        Node* copy = cur->next;
        cur->next = copy->next;  // 老链表恢复原样。力扣会检查原链表有没有被改动
        copy->next = cur->next ? cur->next->next : nullptr;
    }
    return ans;
}
// ===== 提交区1结束 =====

// 写法 2：用哈希表记录"老节点 -> 新节点"，好写，额外空间 O(n)。笔试时空间要求不严就用它
// 提交时改名为 copyRandomList
// ===== 提交区2开始 =====
Node* copyRandomList2(Node* head) {
    unordered_map<Node*, Node*> mp;
    for (Node* cur = head; cur; cur = cur->next) mp[cur] = new Node(cur->val);
    for (Node* cur = head; cur; cur = cur->next) {
        // mp[nullptr] 不存在，operator[] 会自动创建一个空指针，正好就是我们要的结果
        mp[cur]->next = mp[cur->next];
        mp[cur]->random = mp[cur->random];
    }
    return mp[head];
}
// ===== 提交区2结束 =====

void print(Node* head) {
    unordered_map<Node*, int> id;
    int i = 0;
    for (Node* p = head; p; p = p->next) id[p] = i++;
    for (Node* p = head; p; p = p->next) {
        // random 指到了这条链表外面，说明没有复制干净。用 -2 表示这种错误
        int r = !p->random ? -1 : id.count(p->random) ? id[p->random] : -2;
        cout << p->val << " " << r << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Node*> a(n);
    vector<int> r(n);
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v >> r[i];
        a[i] = new Node(v);
        if (i) a[i - 1]->next = a[i];
    }
    for (int i = 0; i < n; i++) a[i]->random = r[i] < 0 ? nullptr : a[r[i]];
    Node* head = n ? a[0] : nullptr;
    print(copyRandomList(head));
    print(copyRandomList2(head));
    print(head);
    return 0;
}
