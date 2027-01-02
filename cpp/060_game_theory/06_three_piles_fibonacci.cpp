// 三堆石子，两个人轮流拿，每次选一堆，拿的数量必须是斐波那契数（1、2、3、5、8、13……）
// 拿到最后一颗的人赢。谁赢
// 对应原库：class096/Code04_ThreeStonesPickFibonacci.java
// 测试链接：无
//
// 输入：一行，三堆各有几颗（每堆最多 10 万）
// 输出：先手赢输出 First，后手赢输出 Second
// 样例输入：
// 7 9 4
// 样例输出：
// First

#include <bits/stdc++.h>
using namespace std;

const int N = 100001;
int sg[N];  // 一堆石子，还剩 i 颗时的 SG 值

void build() {
    vector<int> f = {1, 2};
    while (f.back() < N) f.push_back(f[f.size() - 1] + f[f.size() - 2]);
    for (int i = 1; i < N; i++) {
        bool seen[30] = {};  // 10 万以内的斐波那契数只有 24 个，最多 24 种走法，SG 值不会超过 24
        for (int x : f) {
            if (x > i) break;
            seen[sg[i - x]] = true;
        }
        while (seen[sg[i]]) sg[i]++;
    }
}

int main() {
    // 三堆放在一起有 10 万的三次方种，算不完。分开看，一堆只要算 10 万个 SG 值
    build();
    int a, b, c;
    cin >> a >> b >> c;
    cout << ((sg[a] ^ sg[b] ^ sg[c]) ? "First" : "Second") << "\n";
    return 0;
}
