// 一致性哈希：很多台机器一起存数据，加一台机器的时候，只要搬很少的数据
// 对应原库：class106 的讲义（原库没有这个的代码）
//
// 输入：机器的台数 n，每台机器在环上放几个点 k
// 输出：10 万个数据，每台机器分到几个；再加一台机器，要搬几个
// 样例输入：
// 3 1000
// 样例输出：
// 0 号机器：32106 个
// 1 号机器：33944 个
// 2 号机器：33950 个
// 加一台机器，要搬 25996 个，其中搬到老机器上的 0 个
// 如果用哈希值 % 台数，要搬 75109 个

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

ull hashValue(const string& s) {  // 讲解在 07_hash_function.cpp
    ull h = 14695981039346656037ULL;
    for (char c : s) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    h ^= h >> 32;
    h *= 11400714819323198485ULL;
    h ^= h >> 32;
    return h;
}

const int M = 100000;  // 一共有几个数据

struct Ring {
    map<ull, int> ring;  // 环上的位置 -> 几号机器的点
    int k;

    Ring(int k) : k(k) {}

    // 一台机器放 k 个点。名字不一样，哈希值就不一样，所以会散开
    void add(int id) {
        for (int i = 0; i < k; i++) ring[hashValue("machine" + to_string(id) + "#" + to_string(i))] = id;
    }

    // 从数据的位置往后走，碰到的第一个点是哪台机器的，就归哪台
    int find(const string& key) {
        auto it = ring.lower_bound(hashValue(key));
        if (it == ring.end()) it = ring.begin();  // 走过了最后一个点，绕回开头，所以叫环
        return it->second;
    }
};

int main() {
    int n, k;
    cin >> n >> k;
    Ring r(k);
    for (int i = 0; i < n; i++) r.add(i);
    vector<int> cnt(n), old(M);
    for (int i = 0; i < M; i++) cnt[old[i] = r.find("data" + to_string(i))]++;
    for (int i = 0; i < n; i++) cout << i << " 号机器：" << cnt[i] << " 个\n";
    r.add(n);  // 加一台机器
    int move1 = 0, move2 = 0, other = 0;
    for (int i = 0; i < M; i++) {
        int now = r.find("data" + to_string(i));
        move1 += now != old[i];
        other += now != old[i] && now != n;  // 搬到了老机器上的
        ull h = hashValue("data" + to_string(i));
        move2 += h % n != h % (n + 1);
    }
    cout << "加一台机器，要搬 " << move1 << " 个，其中搬到老机器上的 " << other << " 个\n";
    cout << "如果用哈希值 % 台数，要搬 " << move2 << " 个\n";
    return 0;
}
