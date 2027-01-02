// 自己写一个哈希表。put(key, value)：放进去，已经有了就换成新的；get(key)：没有就返回 -1；remove(key)：删掉
// 对应原库：class106 的讲义（原库没有这个的代码）
// 测试链接：https://leetcode.cn/problems/design-hashmap/
//
// 输入：第一行操作次数；下面每行一个操作：put key value，或者 get key，或者 remove key
// 输出：每次 get 的结果，一行一个
// 样例输入：
// 7
// put 1 10
// put 5 50
// get 5
// put 1 11
// get 1
// remove 5
// get 5
// 样例输出：
// 50
// 11
// -1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
class MyHashMap {
    vector<vector<pair<int, int>>> b;  // 很多个桶，每个桶里放着几对 (key, value)
    int cnt = 0;                       // 一共放了几对

    // key 该放在几号桶
    int pos(int key) {
        // 不能直接 key % 桶数。桶数是 2 的次方，如果 key 都是 1024 的倍数，会全部挤在 0 号桶。
        // 先乘一个很大的奇数，再把高位的变化带到低位，这样就搅乱了
        unsigned x = key * 2654435769u;
        x ^= x >> 16;
        return x % b.size();
    }

    // 太挤了，换两倍的桶。桶数变了，每个 key 该放的位置也变了，所以要全部重新放一遍
    void grow() {
        vector<vector<pair<int, int>>> old(b.size() * 2);
        swap(old, b);
        for (auto& v : old)
            for (auto& x : v) b[pos(x.first)].push_back(x);
    }

public:
    MyHashMap() : b(4) {}

    void put(int key, int value) {
        auto& v = b[pos(key)];
        for (auto& x : v)
            if (x.first == key) {
                x.second = value;
                return;
            }
        v.push_back({key, value});
        cnt++;
        if (cnt > (int)b.size()) grow();  // 平均每个桶不超过 1 对，所以找起来很快
    }

    int get(int key) {
        for (auto& x : b[pos(key)])  // 只看一个桶，别的桶里不可能有
            if (x.first == key) return x.second;
        return -1;
    }

    void remove(int key) {
        auto& v = b[pos(key)];
        for (auto& x : v)
            if (x.first == key) {
                x = v.back();  // 桶里谁先谁后没有关系，拿最后一个来填空，后面的就不用搬了
                v.pop_back();
                cnt--;
                return;
            }
    }
};
// ===== 提交区结束 =====

// 平时直接用 unordered_map 就行。但是它对整数不搅乱，直接拿 key 对桶数取余，比赛里有人会专门准备数据，
// 让所有的 key 都挤在一个桶里。给它换一个自己的哈希函数，再加上一个随机数，就不怕了
struct MyHash {
    size_t operator()(unsigned long long x) const {
        static const unsigned long long R = chrono::steady_clock::now().time_since_epoch().count();
        x ^= R;
        x ^= x >> 32;
        x *= 11400714819323198485ULL;
        x ^= x >> 32;
        return x;
    }
};
unordered_map<int, int, MyHash> check;  // 拿来和自己写的对一对

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    MyHashMap mp;
    while (q--) {
        string op;
        int key, value;
        cin >> op >> key;
        if (op == "put") {
            cin >> value;
            mp.put(key, value);
            check[key] = value;
        } else if (op == "get") {
            int x = mp.get(key);
            assert(x == (check.count(key) ? check[key] : -1));
            cout << x << "\n";
        } else {
            mp.remove(key);
            check.erase(key);
        }
    }
    return 0;
}
