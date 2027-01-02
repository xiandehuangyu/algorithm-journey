// 插入、删除、随机返回一个元素，都是 O(1)。允许有重复元素，出现次数越多，被返回的概率越大
// 对应原库：class035/Code04_InsertDeleteRandomDuplicatesAllowed.java
// 测试链接：https://leetcode.cn/problems/insert-delete-getrandom-o1-duplicates-allowed/
//
// 输入：第一行 q；接下来 q 行：insert x / remove x / getRandom（保证 getRandom 时至少有一个元素）
// 输出：每个操作的返回值占一行。
//       insert：放进去之前没有 x，返回 1，否则返回 0（都会放进去）；remove：有 x 就删掉一个，返回 1，否则返回 0
// 样例输入：
// 7
// insert 1
// insert 1
// insert 2
// remove 1
// remove 1
// remove 1
// getRandom
// 样例输出：
// 1
// 0
// 1
// 1
// 1
// 0
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct RandomizedCollection {
    vector<int> arr;                            // 重复的数就放多份，这样概率自然和次数成正比
    unordered_map<int, unordered_set<int>> mp;  // 数 -> 它在 arr 里的所有下标
    mt19937 rng{random_device{}()};

    bool insert(int val) {
        arr.push_back(val);
        mp[val].insert(arr.size() - 1);
        return mp[val].size() == 1;
    }

    bool remove(int val) {
        auto it = mp.find(val);
        if (it == mp.end()) return false;
        int i = *it->second.begin();  // 随便拿一个下标，删哪个都一样
        int end = arr.size() - 1, last = arr[end];
        // 和上一题一样，用最后一个数填坑。只是现在要维护的是下标集合：
        // val 少了下标 i；last 从下标 end 搬到了下标 i，所以多了 i、少了 end
        arr[i] = last;
        it->second.erase(i);
        mp[last].insert(i);
        mp[last].erase(end);
        // 顺序很重要。想想特殊情况能不能通过：
        // i == end（删的就是最后一个位置）：删掉 i、加上 i、再删掉 end，最后还是删掉了，对
        // last == val 但是 i != end：删掉 i、加上 i、删掉 end，相当于只删掉了 end，对
        // 所以不需要像原库那样，单独讨论 val 和 last 相等的情况
        arr.pop_back();
        if (it->second.empty()) mp.erase(it);  // 空集合要删掉，否则下次 find 会以为还有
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
    RandomizedCollection s;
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
