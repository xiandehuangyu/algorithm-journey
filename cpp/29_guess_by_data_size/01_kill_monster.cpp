// 怪物有 m 点血，你有 n 个技能，每个最多用一次。i 号技能的伤害是 x；如果使用时怪物的血量 <= y，伤害翻倍。
// 最少用几个技能能打死怪物（血量 <= 0），打不死输出 -1
// 对应原库：class043/Code01_KillMonsterEverySkillUseOnce.java
// 测试链接：https://www.nowcoder.com/practice/d88ef50f8dab4850be8cd4b95514bbbd
//
// 输入：第一行是数据组数 t；每组第一行 n m，接下来 n 行，每行 x y（n <= 10，其他的数 <= 1e6）
// 输出：每组一行答案
// 样例输入：
// 3
// 3 100
// 10 20
// 45 89
// 5 40
// 3 100
// 10 20
// 45 90
// 5 40
// 3 100
// 10 20
// 45 84
// 5 40
// 样例输出：
// 3
// 2
// -1

#include <bits/stdc++.h>
using namespace std;

// n 最大才 10，就是在暗示：把所有的使用顺序都试一遍，10! 约 363 万，来得及

int n, m, best;
int x[15], y[15];

// 已经用了 i 个技能（放在 0..i-1），怪物还剩 hp 点血
void f(int i, int hp) {
    if (hp <= 0) {
        best = min(best, i);
        return;
    }
    // 剪枝：血还没打完，至少还要再用 1 个。如果这样也不会比 best 更好，就不用往下试了
    // i == n（技能用完了，还没打死）也包括在里面，因为 best 最大是 n + 1
    if (i + 1 >= best) return;
    for (int j = i; j < n; j++) {
        // 全排列的写法 1（第 24 章）：让 j 号技能来到 i 位置。伤害和血量限制是一对，要一起换
        swap(x[i], x[j]), swap(y[i], y[j]);
        f(i + 1, hp - (hp <= y[i] ? x[i] * 2 : x[i]));
        swap(x[i], x[j]), swap(y[i], y[j]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    while (cin >> t) {
        while (t--) {
            cin >> n >> m;
            for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
            best = n + 1;  // 最多用 n 个，所以 n + 1 就表示"还没找到"
            f(0, m);
            cout << (best > n ? -1 : best) << "\n";
        }
    }
    return 0;
}
