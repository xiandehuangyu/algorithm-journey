// 全 O(1) 的数据结构：给字符串的次数加 1、减 1，返回次数最多的、次数最少的字符串，全都是 O(1)
// 对应原库：class035/Code07_AllO1.java
// 测试链接：https://leetcode.cn/problems/all-oone-data-structure/
//
// 输入：第一行 q；接下来 q 行：inc s / dec s / max / min（保证 dec 时 s 一定存在）
// 输出：每个 max、min 输出一行：次数最多、最少的字符串（有多个，返回任意一个）。没有字符串时输出空行
// 样例输入：
// 7
// inc a
// inc b
// inc b
// max
// min
// dec b
// dec a
// 样例输出：
// b
// a

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct AllOne {
    // 一个桶：次数都是 cnt 的字符串放在一起
    struct Bucket {
        int cnt;
        unordered_set<string> keys;
    };
    // 桶按次数从小到大，连成双向链表。为什么用链表：桶会在中间出现、消失，链表插入删除是 O(1)。
    // list 就是双向链表，迭代器相当于指针，next(it)、prev(it) 是后一个、前一个
    list<Bucket> lst;
    unordered_map<string, list<Bucket>::iterator> mp;  // 字符串 -> 它在哪个桶

    AllOne() {
        // 首尾各放一个哨兵桶，这样每个真正的桶前后都有桶，不用判断边界。
        // 次数 0 和无穷大，保证不会和真正的桶相同。里面放一个空字符串：
        // 没有数据时，max、min 就会拿到它，正好是题目要求的返回值
        lst.push_back({0, {""}});
        lst.push_back({INT_MAX, {""}});
    }

    // 把 key 从 from 桶搬到次数是 cnt 的桶。这个桶如果存在，一定就在 pos；不存在，就在 pos 的前面新建一个
    void move(const string& key, list<Bucket>::iterator from, list<Bucket>::iterator pos, int cnt) {
        if (pos->cnt != cnt) pos = lst.insert(pos, {cnt, {}});  // insert 返回新桶的位置
        pos->keys.insert(key);
        mp[key] = pos;
        leave(key, from);
    }

    // 把 key 从桶里拿走，桶空了就删掉这个桶。
    // 空桶必须删，否则 max、min 可能会找到一个空桶
    void leave(const string& key, list<Bucket>::iterator from) {
        from->keys.erase(key);
        if (from->keys.empty()) lst.erase(from);
    }

    void inc(string key) {
        auto it = mp.find(key);
        // 新来的字符串，看作从 0 次的哨兵桶出发。哨兵里的 "" 不会被删，所以哨兵桶永远不空，不会被误删
        auto from = it == mp.end() ? lst.begin() : it->second;
        move(key, from, next(from), from->cnt + 1);
    }

    void dec(string key) {
        auto from = mp[key];
        if (from->cnt == 1) {
            mp.erase(key);
            leave(key, from);
            return;
        }
        // 减 1 之后的桶如果存在，就是前一个；如果不存在，要新建在 from 的前面。
        // 两种情况下，传给 move 的位置不同
        auto pos = prev(from)->cnt == from->cnt - 1 ? prev(from) : from;
        move(key, from, pos, from->cnt - 1);
    }

    string getMaxKey() { return *prev(lst.end(), 2)->keys.begin(); }  // 倒数第二个桶，最后一个是哨兵
    string getMinKey() { return *next(lst.begin())->keys.begin(); }   // 第二个桶，第一个是哨兵
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    AllOne s;
    while (q--) {
        string op, x;
        cin >> op;
        if (op == "inc") cin >> x, s.inc(x);
        else if (op == "dec") cin >> x, s.dec(x);
        else cout << (op == "max" ? s.getMaxKey() : s.getMinKey()) << "\n";
    }
    return 0;
}
