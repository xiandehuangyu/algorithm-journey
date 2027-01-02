// 合并 K 个有序链表
// 对应原库：class027/Code01_MergeKSortedLists.java
// 测试链接：https://www.nowcoder.com/practice/65cfde9e5b9b4cf2b6bafa5f3ef33fa6
//
// 输入：第一行 k；接下来 k 行，每行先是长度 len，然后是 len 个升序整数
// 输出：合并后的升序链表
// 样例输入：
// 3
// 3 1 4 5
// 3 1 3 4
// 2 2 6
// 样例输出：
// 1 1 2 3 4 4 5 6

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

// ===== 提交区开始 =====
struct Cmp {
    // 想要堆顶最小，就写 >（priority_queue 的比较器是反着的，见第 14 章）。
    // 不能省略比较器：默认比较的是指针，也就是内存地址，和节点的值毫无关系
    bool operator()(const ListNode* a, const ListNode* b) const { return a->val > b->val; }
};

ListNode* mergeKLists(vector<ListNode*>& lists) {
    // 像 k 条排好队的队伍合成一队：每次只需要看各队的第一个人，挑最矮的出来，他后面的人补上。
    // 堆的作用就是快速知道"k 个队头里谁最小"，堆里永远最多 k 个节点。
    // 总共 n 个节点，每个进出堆一次，时间 O(n log k)，额外空间 O(k)
    priority_queue<ListNode*, vector<ListNode*>, Cmp> heap;
    for (ListNode* h : lists)
        if (h) heap.push(h);  // 空链表不能进堆，否则比较时访问空指针会崩
    ListNode dummy;
    ListNode* tail = &dummy;
    while (!heap.empty()) {
        ListNode* cur = heap.top();
        heap.pop();
        tail = tail->next = cur;
        if (cur->next) heap.push(cur->next);  // 它所在的链表，下一个节点成为新的队头
    }
    // 最后不用手动断开：最后出堆的节点一定没有 next，否则堆里还会有东西
    return dummy.next;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    vector<ListNode*> lists(k);
    for (auto& h : lists) {
        int len;
        cin >> len;
        ListNode dummy, *tail = &dummy;
        for (int i = 0, x; i < len; i++) cin >> x, tail = tail->next = new ListNode(x);
        h = dummy.next;
    }
    for (ListNode* p = mergeKLists(lists); p; p = p->next) cout << p->val << " ";
    cout << "\n";
    return 0;
}
