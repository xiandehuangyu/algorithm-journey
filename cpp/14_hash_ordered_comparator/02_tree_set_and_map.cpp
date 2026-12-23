// 有序表：set、map；以及堆：priority_queue
// 对应原库：class026/Code02_TreeSetAndTreeMap.java
//
// 输入：无，直接运行，对照输出和注释看
//
// Java 的 TreeSet / TreeMap → C++ 的 set / map，底层都是红黑树，操作都是 O(log n)
// Java 的 PriorityQueue     → C++ 的 priority_queue，但默认的大小顺序正好相反！

#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << boolalpha;

    cout << "===== 1. map：key 始终有序 =====\n";
    map<int, string> mp;
    for (int k : {5, 7, 1, 2, 3, 4, 8}) mp[k] = "这是" + to_string(k);
    cout << mp.count(1) << " " << mp.count(10) << "\n";
    mp[4] = "张三是4";  // 已经存在就是修改
    cout << mp[4] << "\n";
    mp.erase(4);
    cout << "删掉 4 之后还有吗：" << mp.count(4) << "\n";

    // 最小的 key 和最大的 key，对应 firstKey、lastKey
    cout << mp.begin()->first << " " << mp.rbegin()->first << "\n";

    // 下面两个是有序表最值钱的能力，哈希表做不到：
    // >= 4 且最近的 key（对应 ceilingKey）：lower_bound 直接就是
    auto it = mp.lower_bound(4);
    // 用之前要先判断是不是 end()，end() 表示没找到，直接访问会崩
    if (it != mp.end()) cout << ">= 4 最近的是 " << it->first << "\n";
    // <= 4 且最近的 key（对应 floorKey）：
    // C++ 没有现成的，但"第一个 > 4 的"往前退一个就是。如果它已经是开头，说明不存在
    it = mp.upper_bound(4);
    if (it != mp.begin()) cout << "<= 4 最近的是 " << prev(it)->first << "\n";
    // 注意：一定要用 mp.lower_bound(x)，不要用 lower_bound(mp.begin(), mp.end(), ...)，
    // 后者在 set / map 上是 O(n) 的，是有名的超时陷阱

    cout << "遍历 map，key 自动从小到大：";
    for (auto& [k, v] : mp) cout << k << " ";
    cout << "\n";

    cout << "===== 2. set：去重 + 有序 =====\n";
    set<int> st;
    for (int x : {3, 3, 4, 4}) st.insert(x);
    cout << "大小 " << st.size() << "：";  // 只有 2 个
    while (!st.empty()) {
        cout << *st.begin() << " ";  // 对应 pollFirst：先取出最小的，再删掉
        st.erase(st.begin());        // 想弹最大的，用 prev(st.end())
    }
    cout << "\n";

    cout << "===== 3. multiset：有序但不去重 =====\n";
    multiset<int> ms = {3, 3, 4, 4};
    cout << "大小 " << ms.size() << "\n";
    ms.erase(ms.find(3));  // 传迭代器：只删一个 3
    cout << "删一个 3 之后 " << ms.size() << "\n";
    ms.erase(4);           // 传数值：所有的 4 全删掉！这两种写法差别很大，非常容易写错
    cout << "erase(4) 之后 " << ms.size() << "\n";

    cout << "===== 4. 堆：不去重，只能看到最顶上那个 =====\n";
    // C++ 默认是大根堆，Java 默认是小根堆，正好相反，翻译代码时一定要当心
    priority_queue<int> big;
    for (int x : {3, 4, 3, 4}) big.push(x);
    cout << "大根堆：";
    while (!big.empty()) cout << big.top() << " ", big.pop();
    cout << "\n";

    // 小根堆的固定写法：类型、底层容器、比较器都要写全
    priority_queue<int, vector<int>, greater<int>> small;
    for (int x : {3, 4, 3, 4}) small.push(x);
    cout << "小根堆：";
    while (!small.empty()) cout << small.top() << " ", small.pop();
    cout << "\n";
    return 0;
}
