// 插入、删除、等概率随机返回一个元素，都是 O(1)。没有重复元素
// 对应原库：class035/Code03_InsertDeleteRandom.java
// 测试链接：https://leetcode.cn/problems/insert-delete-getrandom-o1/
//
// 输入：第一行 q；接下来 q 行：insert x / remove x / getRandom（保证 getRandom 时至少有一个元素）
// 输出：每个操作的返回值占一行。insert、remove 成功是 1，失败是 0
// 样例输入：
// 6
// insert 1
// insert 2
// insert 2
// remove 1
// remove 3
// getRandom
// 样例输出：
// 1
// 1
// 0
// 1
// 0
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct RandomizedSet {
    vector<int> arr;            // 所有的数，紧紧挨着，中间没有空洞。这样才能随机一个下标就拿到一个数
    unordered_map<int, int> mp;  // 数 -> 它在 arr 里的下标
    // 不用 rand()：Windows 上 rand() 最大只有 32767，元素多了，后面的永远取不到
    mt19937 rng{random_device{}()};

    bool insert(int val) {
        if (mp.count(val)) return false;
        mp[val] = arr.size();  // 先记下标，再放进去。反过来写，下标就要减 1
        arr.push_back(val);
        return true;
    }

    bool remove(int val) {
        auto it = mp.find(val);
        if (it == mp.end()) return false;
        // 数组中间删一个数，后面的都要往前挪，太慢。
        // 但是这里不关心顺序，所以拿最后一个数来填坑，再删掉最后一个，O(1)
        int i = it->second, last = arr.back();
        arr[i] = last;
        mp[last] = i;
        // 下面两句必须在后面：如果 val 本身就是最后一个数（last == val），
        // 上面的 mp[last] = i 又把它写了一遍，最后再删，才能保证删干净
        mp.erase(val);
        arr.pop_back();
        return true;
    }

    int getRandom() { return arr[rng() % arr.size()]; }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    RandomizedSet s;
    while (q--) {
        string op;
        int x;
        cin >> op;
        if (op == "getRandom") cout << s.getRandom() << "\n";
        else {
            cin >> x;
            cout << (op == "insert" ? s.insert(x) : s.remove(x)) << "\n";
        }
    }
    return 0;
}
