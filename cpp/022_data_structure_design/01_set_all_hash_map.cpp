// 带 setAll 功能的哈希表：put、get、setAll 都是 O(1)
// 对应原库：class035/Code01_SetAllHashMap.java
// 测试链接：https://www.nowcoder.com/practice/7c4559f138e74ceb9ba57d76fd169967
//
// 输入：第一行 n，表示操作的次数；接下来 n 行，每行一个操作：
//       1 x y：把 key = x 的值设为 y
//       2 x  ：查询 key = x 的值，不存在输出 -1
//       3 x  ：把已经加入过的所有 key 的值都改成 x
// 输出：每个操作 2 输出一行
// 样例输入：
// 6
// 1 5 10
// 1 7 20
// 3 99
// 1 7 30
// 2 5
// 2 7
// 样例输出：
// 99
// 30

#include <bits/stdc++.h>
using namespace std;

unordered_map<int, pair<int, int>> mp;  // key -> {值, 写入的时间}
int allValue;                           // 最近一次 setAll 设的值
int allTime;                            // 最近一次 setAll 的时间
int cnt;                                // 时间：每做一次修改就加 1

void put(int k, int v) { mp[k] = {v, cnt++}; }

// 不去改每一条记录，只记下"什么时候、改成了什么"，真正查询的时候再判断。所以是 O(1)
void setAll(int v) { allValue = v, allTime = cnt++; }

int get(int k) {
    // 不能直接写 mp[k]：C++ 的 [] 遇到不存在的 key 会自动插入一条，结果就变成"存在"了
    auto it = mp.find(k);
    if (it == mp.end()) return -1;
    auto [value, time] = it->second;
    // 谁更晚，就听谁的
    return time > allTime ? value : allValue;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {  // 可能有多组数据，每组开始前全部重置
        mp.clear();
        allValue = 0;
        allTime = -1;  // 还没有 setAll 过。必须比所有 put 的时间都早
        cnt = 0;
        while (n--) {
            int op, a, b;
            cin >> op >> a;
            if (op == 1) cin >> b, put(a, b);
            else if (op == 2) cout << get(a) << "\n";
            else setAll(a);
        }
    }
    return 0;
}
