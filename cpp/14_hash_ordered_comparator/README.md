# 14 哈希表、有序表、比较器

> 对应原库：`class026`

这一章是工具说明书：这些结构内部怎么实现，以后再讲，现在先学会用。

## 文件

| 文件 | 内容 |
|---|---|
| [01_hash_set_and_map.cpp](01_hash_set_and_map.cpp) | `unordered_set`、`unordered_map` |
| [02_tree_set_and_map.cpp](02_tree_set_and_map.cpp) | `set`、`map`、`multiset`、`priority_queue` |
| [03_comparator.cpp](03_comparator.cpp) | 自定义排序规则 |

三个文件都是直接运行，对照输出看注释。

## 一、怎么选

| 需求 | 用什么 | 单次操作 |
|---|---|---|
| 只想知道在不在、出现几次 | `unordered_set` / `unordered_map` | 平均 O(1) |
| key 是小范围的整数 | **数组** | O(1)，而且常数极小 |
| 要按顺序，或者找"最接近 x 的" | `set` / `map` | O(log n) |
| 只关心最大或最小的那个 | `priority_queue` | O(log n) |

能用数组就用数组，它比哈希表快很多倍。比如统计 26 个小写字母，`int cnt[26]` 就够了。

`set` 和 `map` 的区别：`set` 只有 key，`map` 每个 key 还带着一个 value。其他完全一样。

## 二、哈希表

**原理一句话**：用一个函数，把 key 变成数组的下标，直接去那个位置找。就像图书馆根据书名算出书架号，不用一排一排找。

### 最大的坑：`mp[key]` 会偷偷新建

```cpp
if (mp["你好"] == "") ...   // 只是想查一下，结果 mp 里多了一个 "你好"
```

只想判断在不在，用 `mp.count(key)` 或 `mp.find(key)`。

不过，这个特性用来计数很方便：`cnt[x]++`，不存在时自动从 0 开始。

### 比赛中的隐患：被卡成 O(n²)

`unordered_map` 对整数的哈希函数是公开的，在 Codeforces 这种可以针对别人代码造数据的比赛里，会有人故意制造大量冲突，让它变得极慢。两种应对方法：

1. 改用 `map`，O(log n)，稳定，数据量不大时首选。
2. 自定义一个带随机数的哈希函数：

```cpp
struct Hash {
    size_t operator()(unsigned long long x) const {
        static const unsigned long long R = chrono::steady_clock::now().time_since_epoch().count();
        x += R + 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
};
unordered_map<long long, int, Hash> mp;
```

当模板用就行，不需要背原理。

### 自己的结构体当 key

`unordered_map` 需要提供 `==` 和哈希函数，比较麻烦。竞赛里的偷懒办法：改用 `map`，只需要提供 `<`；或者直接用 `pair`、`tuple`，它们自带 `<`。

## 三、有序表

比哈希表慢一点，但有哈希表做不到的能力：**找离 x 最近的数**。

```cpp
auto it = s.lower_bound(x);            // >= x 的最小的
if (it != s.end()) cout << *it;

it = s.upper_bound(x);                 // > x 的最小的，往前退一个就是 <= x 的最大的
if (it != s.begin()) cout << *prev(it);
```

**使用迭代器之前，一定要判断边界**，对 `end()` 取值、对 `begin()` 往前退，都会崩溃。

### 三个高频错误

1. `lower_bound(s.begin(), s.end(), x)` 用在 `set` 上是 **O(n)** 的，会超时。要写 `s.lower_bound(x)`。
2. `multiset` 的 `erase(x)` 会删掉**所有**等于 x 的。只删一个要写 `erase(ms.find(x))`，并且要先确认它存在。
3. `set` 里的元素不能直接修改，要先删掉再插入新的。

## 四、比较器

C++ 的比较器只回答一个问题：**a 是不是应该严格排在 b 前面？**

```cpp
sort(v.begin(), v.end(), [](const Employee& a, const Employee& b) {
    if (a.company != b.company) return a.company < b.company;   // 先比公司
    return a.age < b.age;                                       // 公司相同，再比年龄
});
```

多个条件就一层一层往下写：不同就定胜负，相同就比下一个。

### 铁律：只能用 `<` 或 `>`，不能用 `<=` 或 `>=`

如果写了 `<=`，a 和 b 相等时，"a 在 b 前"是对的，"b 在 a 前"也是对的，自相矛盾。`sort` 内部会因此越界，**程序可能直接崩溃**，而且只在有大量重复数据时才出现，很难查。

### 不要用减法

Java 里常见 `(a, b) -> a - b`，数值很大时会溢出，得到相反的结果。C++ 用 `<` 就没有这个问题。

### `priority_queue` 是反着的

| | 比较器写 `a < b` | 比较器写 `a > b` |
|---|---|---|
| `sort` / `set` | 从小到大 | 从大到小 |
| `priority_queue` | 堆顶**最大** | 堆顶**最小** |

原因是它把"排在最后面的"放在堆顶。记不住没关系，写完打印一下堆顶，看看对不对。

### `set` 去不去重，由比较器决定

`set` 认为"谁也不排在谁前面"就是相同。如果比较器只比较年龄，两个同龄的人就会被当成同一个，第二个加不进去。不想去重，就在最后再比较一个独一无二的编号。

## 五、字典序

像查字典一样，从第一个字符开始比，第一个不同的地方定胜负；前面都一样，短的更小。

- `"abcde" < "ks"`，因为 `a < k`，和长度没有关系。
- `"10" < "9"`，因为 `1 < 9`。**数字字符串不能直接比大小。**

`string`、`vector`、`pair` 都自带字典序比较，可以直接 `sort`。

上面的例子说的是 `string` 变量。如果在代码里直接写 `"10" < "9"`，两边都是字面量，C++ 比较的是内存地址，没有意义，要写成 `string("10") < string("9")`。

## 自测

1. 统计一个数组里每个数出现了几次，数值范围是 0 ~ 1000，用什么最好？（数组）
2. 想让 `priority_queue` 按距离从小到大弹出，比较器写 `<` 还是 `>`？（`>`）
