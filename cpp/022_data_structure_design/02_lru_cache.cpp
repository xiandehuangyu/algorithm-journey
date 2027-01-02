// LRU 缓存：容量有限，满了就淘汰最久没有用过的。get、put 都是 O(1)
// 对应原库：class035/Code02_LRU.java
// 测试链接：https://leetcode.cn/problems/lru-cache/
//
// 输入：第一行 cap q：容量、操作次数；接下来 q 行：put k v / get k
// 输出：每个 get 输出一行，不存在输出 -1
// 样例输入：
// 2 9
// put 1 1
// put 2 2
// get 1
// put 3 3
// get 2
// put 4 4
// get 1
// get 3
// get 4
// 样例输出：
// 1
// -1
// -1
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

// 写法 1：手写双向链表。面试时一般要求这样写
// ===== 提交区1开始 =====
struct LRUCache {
    struct Node {
        int key, val;  // key 也要存：淘汰节点时，要靠它去哈希表里删掉对应的记录
        Node *last, *next;
        Node(int k, int v) : key(k), val(v), last(nullptr), next(nullptr) {}
    };

    unordered_map<int, Node*> mp;  // key -> 节点。用来 O(1) 找到节点在哪
    // 链表按使用时间排：靠近 head 的最久没用，靠近 tail 的最近用过。
    // head、tail 都是哨兵，不存数据。有了它们，每个真正的节点前后都一定有人，插入删除不用判断空
    Node *head, *tail;
    int cap;

    LRUCache(int capacity) : cap(capacity) {
        head = new Node(0, 0), tail = new Node(0, 0);
        head->next = tail, tail->last = head;
    }

    // 把 x 从链表里摘下来。必须是双向链表：要改 x 前一个节点的箭头，单链表找不到前一个
    void remove(Node* x) {
        x->last->next = x->next;
        x->next->last = x->last;
    }

    // 把 x 放到最后，也就是标记为"刚刚用过"
    void addLast(Node* x) {
        x->last = tail->last, x->next = tail;  // 先把 x 自己的两个箭头设好
        tail->last->next = x, tail->last = x;  // 再改别人的。这两句不能交换：tail->last 改早了，就找不到原来的最后一个
    }

    int get(int key) {
        auto it = mp.find(key);
        if (it == mp.end()) return -1;
        remove(it->second), addLast(it->second);  // 查询也算用过
        return it->second->val;
    }

    void put(int key, int value) {
        auto it = mp.find(key);
        if (it != mp.end()) {  // 已经有了，改值，不占新的位置，所以不用淘汰
            it->second->val = value;
            remove(it->second), addLast(it->second);
            return;
        }
        if ((int)mp.size() == cap) {  // 满了，先淘汰最久没用的，再放新的
            Node* old = head->next;
            remove(old);
            mp.erase(old->key);  // 链表和哈希表要一起删，漏掉一个就会出错
            delete old;
        }
        addLast(mp[key] = new Node(key, value));
    }
};
// ===== 提交区1结束 =====

// 写法 2：用 C++ 自带的双向链表 list。写得快，逻辑和上面完全一样
// 提交时把 LRUCache2 改名为 LRUCache（两处）
// ===== 提交区2开始 =====
struct LRUCache2 {
    list<pair<int, int>> lst;  // {key, val}，前面最久没用，后面最近用过
    unordered_map<int, list<pair<int, int>>::iterator> mp;  // 迭代器就相当于上面的 Node*
    int cap;

    LRUCache2(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = mp.find(key);
        if (it == mp.end()) return -1;
        // splice：把一个节点挪到指定位置，只改箭头，O(1)，而且迭代器不会失效
        lst.splice(lst.end(), lst, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        if (get(key) != -1) {  // 题目保证 value >= 0，所以 -1 一定表示不存在。get 还顺便把它挪到了最后
            mp[key]->second = value;
            return;
        }
        if ((int)mp.size() == cap) mp.erase(lst.front().first), lst.pop_front();
        lst.push_back({key, value});
        mp[key] = prev(lst.end());
    }
};
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cap, q;
    cin >> cap >> q;
    LRUCache a(cap);
    LRUCache2 b(cap);
    while (q--) {
        string op;
        int k, v;
        cin >> op >> k;
        if (op == "put") cin >> v, a.put(k, v), b.put(k, v);
        else {
            int x = a.get(k), y = b.get(k);
            cout << x << "\n";
            if (x != y) cout << "两种写法结果不同，出错了\n";
        }
    }
    return 0;
}
