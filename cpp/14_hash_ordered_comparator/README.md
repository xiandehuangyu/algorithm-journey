# 14 哈希表、有序表、比较器

> **对应原库**：`class026`
> **需要先会**：第 05 章（复杂度）、第 13 章（堆）

**学完这一章，你应该能：**

- 看到"有没有出现过"、"出现了几次"，立刻想到哈希表
- 看到"比 x 大的最近的一个"，立刻想到有序表
- 写出任意的排序规则，并且不会写反

这一章只讲**怎么用**。它们内部的实现比较复杂，会用就能做很多题了。

---

## 一、哈希表：查字典

### 要解决的问题

给 10 万个数，再问 10 万次"x 出现过吗"。

- 每次都从头找：10¹⁰ 次，超时。
- 排序 + 二分：可以，O(n log n)。
- 哈希表：**每次查询平均 O(1)**，而且可以随时加入新的数。

### 原理（了解就行）

想象一个有很多格子的柜子。放 x 的时候，用一个公式算出它该放几号格子；查的时候，用同样的公式算一次，直接去那个格子看，不用找其他的。

### 两种

```cpp
unordered_set<int> st;           // 只记录"有没有"
st.insert(5);                    // 放入，重复放没有效果
st.count(5);                     // 有就是 1，没有就是 0
st.erase(5);                     // 删除

unordered_map<string, int> mp;   // 每个 key 对应一个 value
mp["张三"] = 90;                 // 放入，或者修改
mp["张三"];                      // 取出，90
mp.count("李四");                // 0，没有
```

`map` 就像字典：key 是要查的字，value 是解释。key 不能重复。

### 最常见的用法 1：计数

```cpp
unordered_map<char, int> cnt;
for (char c : s) cnt[c]++;
```

`cnt[c]` 如果不存在，会自动创建一个 0，然后加 1。非常方便。

### 但这也是一个坑

```cpp
if (mp["李四"] == 90) ...      // 李四不存在，也会被自动创建出来！
```

只是想查一下，结果往里面加了东西，表越来越大，`size()` 也不对了。**只查不改的时候，用 `count`。**

### 最常见的用法 2：两数之和

**题目**：数组里找两个数，相加等于 target，返回它们的下标。

例：`2 7 11 15`，target = 9 → 0 和 1。

**笨办法**：两层循环，O(n²)。

**关键想法**：看到 a[i] 的时候，我需要的另一个数是 `target - a[i]`，**是确定的**。问题就变成了："这个数，前面出现过吗？在哪个位置？"这正是哈希表擅长的。

```cpp
unordered_map<int, int> pos;             // 数值 → 下标
for (int i = 0; i < n; i++) {
    auto it = pos.find(target - a[i]);   // 找需要的那个数
    if (it != pos.end()) return {it->second, i};
    pos[a[i]] = i;                       // 先查，再放入自己，避免自己和自己配对
}
```

`find` 返回一个"位置"，`it->first` 是 key，`it->second` 是 value；没找到，就返回 `end()`。

**现在去写**：[力扣 1 两数之和](https://leetcode.cn/problems/two-sum/)。这个思路（把"找一对"变成"找一个"）以后会反复用到。

### 范围小就用数组

key 是 0 ~ 10⁶ 的整数，直接 `int cnt[1000005]`，用下标当 key，比哈希表快很多倍。实测给 100 万个数计数：数组 0.006 秒，哈希表 0.34 秒。

哈希表虽然是 O(1)，但是这个"1"包括计算公式、处理冲突，比访问数组慢得多。

**现在去看**：[01_hash_set_and_map.cpp](01_hash_set_and_map.cpp)，运行一遍，对照输出。

---

## 二、有序表：始终排好序的字典

`set` 和 `map` 的用法，跟 `unordered_` 的几乎一样，但是里面的 key **始终从小到大**。

| | 哈希表 `unordered_map` | 有序表 `map` |
|---|---|---|
| 增删查 | 平均 O(1) | O(log n) |
| 遍历的顺序 | 乱的 | 从小到大 |
| 最小、最大的 key | 不行 | 可以 |
| **离 x 最近的 key** | 不行 | **可以** |

最后一行，是有序表最有价值的能力：

```cpp
auto it = mp.lower_bound(x);    // 第一个 >= x 的
if (it != mp.end()) ... it->first ...
```

和第 04 章的二分是同一回事，但是数据可以随时增加和删除，数组就做不到了。

### 常用操作

```cpp
st.begin();                     // 指向最小的
*st.begin();                    // 最小的值
*st.rbegin();                   // 最大的值
st.lower_bound(x);              // 第一个 >= x
st.upper_bound(x);              // 第一个 > x
```

**找 ≤ x 的最大的**，没有现成的函数。办法是：找到第一个 > x 的，再**往前退一个**。

```cpp
auto it = st.upper_bound(x);
if (it != st.begin()) {         // 前面还有，才能退
    --it;
    cout << *it;
}
```

### 可以重复的 multiset

`set` 会自动去重。想保留重复的，用 `multiset`。删除时要注意：

```cpp
ms.erase(3);              // 把所有的 3 全删掉！
ms.erase(ms.find(3));     // 只删一个 3
```

**现在去看**：[02_tree_set_and_map.cpp](02_tree_set_and_map.cpp)。

---

## 三、比较器：自己规定谁在前面

### 从问题开始

学生有年龄和成绩，要按成绩从高到低排，成绩相同的，年龄小的在前。电脑不知道该怎么比较两个学生，需要告诉它规则。

### 规则就是一个函数

它只回答一个问题：

> **a 应该排在 b 的前面吗？** 是就返回 true，不是就返回 false。

```cpp
sort(v.begin(), v.end(), [](const Stu& a, const Stu& b) {
    if (a.score != b.score) return a.score > b.score;   // 成绩高的在前
    return a.age < b.age;                               // 成绩相同，年龄小的在前
});
```

**怎么记方向？** 直接读出来："a 在前面的条件是 a.score > b.score"，所以大的在前，从大到小。

**多个条件的模板**：先比第一个，不一样就直接返回；一样了，再比下一个。

### 绝对不能写 `<=`

相等的时候必须返回 false。如果写成 `<=`，那么 a 和 b 相等时，"a 应该在 b 前面"和"b 应该在 a 前面"都成立，自相矛盾。数据一多，`sort` 内部就会越界，程序崩溃，而且很难看出原因。

### 堆的比较器是反的

```cpp
sort(a, a + n, less<int>());                          // 从小到大，最小的在最前面
priority_queue<int, vector<int>, less<int>> q;        // 堆顶是最大的
```

同样是"小的在前"，`sort` 把最小的放最前面，而堆把**排在最后面的**放在堆顶，所以堆顶是最大的。

记法：**想让堆顶最小，就写 `>`；想让堆顶最大，就写 `<`。** 和直觉相反，记住就好。

### 结构体放进 set 或 map

比较器要写成结构体的形式：

```cpp
struct ByAge {
    bool operator()(const Stu& a, const Stu& b) const { return a.age < b.age; }
};
set<Stu, ByAge> s;
```

**注意去重**：`set` 认为"谁都不在谁前面"就是相同。只比较年龄的话，两个年龄一样的人会被当成同一个，只留一个。不想这样，就在最后再比较一个独一无二的东西，比如学号。

### 字典序

字符串比较大小，从第一个字符开始，第一个不同的位置定胜负，和长度没有关系；前面全都相同，短的更小。

- `"abcde" < "ks"`，因为 `a < k`
- `"ab" < "abc"`
- `"10" < "9"`，因为 `'1' < '9'`。**数字存成字符串时，不能直接比较大小。**

C++ 的 `string` 可以直接用 `<` 和 `==` 比较。

（有一个例外：直接写两个双引号字符串 `"10" < "9"`，比较的是内存地址，结果没有意义。至少有一边要是 `string` 变量。）

**现在去看**：[03_comparator.cpp](03_comparator.cpp)。

---

## 四、怎么选

| 需求 | 用什么 |
|---|---|
| 有没有出现过，出现了几次 | 哈希表；key 是小范围整数就用数组 |
| 一边增删，一边找最接近 x 的 | `set`、`map` |
| 一边增加，一边取最大（最小）的 | `priority_queue` |
| 数据不变，只排一次序 | `sort`，最快 |

---

## 五、出错了怎么查

| 现象 | 原因 |
|---|---|
| `map` 的 size 越来越大 | 用 `mp[key]` 查询，自动创建了 |
| `sort` 时崩溃 | 比较器里写了 `<=` 或 `>=` |
| `set` 里少了一些元素 | 比较器认为它们相同，去重了 |
| `multiset` 删一个，结果全没了 | `erase(值)` 会删除所有相同的，要 `erase(find(值))` |
| 使用 `*st.begin()` 时崩溃 | 集合是空的 |
| 超时，用了 `lower_bound(st.begin(), st.end(), x)` | 在 set 上这样写是 O(n)，要写 `st.lower_bound(x)` |
| Codeforces 上 `unordered_map` 超时 | 有人专门构造数据让它变慢，换成 `map` |

---

## 六、练习路线

**必做**

| 题目 | 练什么 |
|---|---|
| [力扣 1 两数之和](https://leetcode.cn/problems/two-sum/) | 哈希表 |
| [力扣 242 有效的字母异位词](https://leetcode.cn/problems/valid-anagram/) | 计数 |
| [洛谷 P1093 奖学金](https://www.luogu.com.cn/problem/P1093) | 多个条件的排序 |

**巩固**

| 题目 | 练什么 |
|---|---|
| [力扣 49 字母异位词分组](https://leetcode.cn/problems/group-anagrams/) | 设计 key |
| [力扣 128 最长连续序列](https://leetcode.cn/problems/longest-consecutive-sequence/) | 哈希表的巧妙用法 |
| [洛谷 P5250 木材仓库](https://www.luogu.com.cn/problem/P5250) | set 找最接近的 |
| [力扣 56 合并区间](https://leetcode.cn/problems/merge-intervals/) | 先排序，再处理 |

**挑战**

| 题目 | 练什么 |
|---|---|
| [力扣 179 最大数](https://leetcode.cn/problems/largest-number/) | 设计比较规则 |

<details>
<summary>49 的提示</summary>

互为异位词的单词，把字母排序之后是一样的。用排序后的字符串当 key，value 是这一组的单词。

</details>

<details>
<summary>128 的提示</summary>

全部放进哈希表。只从"序列的开头"开始往后数：如果 `x - 1` 不存在，x 才是开头。这样每个数最多被数一次，O(n)。

</details>

<details>
<summary>179 的提示</summary>

两个数 a、b 谁放前面？比较拼起来的结果：`a + b > b + a`（字符串拼接），a 就在前面。注意全是 0 的时候，应该输出一个 0。

</details>

---

## 七、自测

<details>
<summary>1. <code>unordered_map</code> 比 <code>map</code> 快，为什么还要用 <code>map</code>？</summary>

需要顺序的时候：遍历时从小到大，找最小最大，找最接近的。这些哈希表做不到。

</details>

<details>
<summary>2. 想要一个堆，堆顶是成绩最低的学生，比较器怎么写？</summary>

`return a.score > b.score;`。想让堆顶最小，就写大于号。

</details>

<details>
<summary>3. 两数之和里，如果先放入自己，再查找，会有什么问题？</summary>

例如 `3 5`，target = 6。先放入 3，再找 6 - 3 = 3，找到了自己，错误地返回了同一个位置两次。

</details>
