// 【热身】用代码做社会实验：随机给钱，财富会平均吗？
// 对应原库：class002/Experiment.java
//
// 100 个人，每人 100 元。每一轮，每个有钱的人都随机给"另外一个人" 1 元；
// 这一轮开始时没钱的人可以不给，但可以收。很多轮之后，财富分布均匀吗？
//
// 直觉往往说"完全随机，那应该差不多平均"，跑一遍就知道直觉错了。
// 这就是写代码的乐趣：想不清楚的事情，先模拟一遍看结果。
//
// 输入：无，直接运行（1 秒左右）
// 输出：每个人的财富（从穷到富）以及基尼系数

#include <bits/stdc++.h>
using namespace std;

const int N = 100;      // 人数
const int T = 1000000;  // 轮数

int wealth[N];
bool hasMoney[N];

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// 基尼系数 = 所有人两两之间财富差的绝对值之和 / (2 * 人数 * 总财富)
// 0 表示人人一样，越接近 1 表示越集中在少数人手里，一般认为到 0.5 就非常不均了
double gini() {
    double diff = 0, sum = 0;
    for (int i = 0; i < N; i++) {
        sum += wealth[i];
        for (int j = 0; j < N; j++) diff += abs(wealth[i] - wealth[j]);
    }
    return diff / (2 * N * sum);
}

int main() {
    fill(wealth, wealth + N, 100);
    for (int t = 0; t < T; t++) {
        // 为什么要先单独扫一遍，记下谁有钱？
        // 因为规则说的是"这一轮开始时"有没有钱。如果边给边判断，
        // 排在后面的穷人可能刚收到 1 元就被要求给出去，和规则不符。
        for (int i = 0; i < N; i++) hasMoney[i] = wealth[i] > 0;
        for (int i = 0; i < N; i++) {
            if (!hasMoney[i]) continue;
            int other;
            // 随机到自己就重来，直到抽到别人。这样抽到其他每个人的概率相等
            do other = rng() % N; while (other == i);
            wealth[i]--;
            wealth[other]++;
        }
    }
    sort(wealth, wealth + N);
    cout << "每个人的财富（从穷到富）：\n";
    for (int i = 0; i < N; i++) cout << wealth[i] << " \n"[i % 10 == 9];
    cout << "基尼系数：" << gini() << "\n";
    return 0;
}
