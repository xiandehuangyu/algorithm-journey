// 哈希表：unordered_set、unordered_map
// 对应原库：class026/Code01_HashSetAndHashMap.java
//
// 输入：无，直接运行，对照输出和注释看
//
// Java 的 HashSet → C++ 的 unordered_set（只有 key）
// Java 的 HashMap → C++ 的 unordered_map（key + 伴随数据 value）
// 增、删、改、查平均都是 O(1)，但这个"1"的常数不小

#include <bits/stdc++.h>
using namespace std;

struct Student {
    int age;
    string name;
    // 想让自己写的结构体当哈希表的 key，要提供两样东西：
    // 1) 怎么判断相等
    bool operator==(const Student& o) const { return age == o.age && name == o.name; }
};

struct StudentHash {
    // 2) 怎么算哈希值。要求：相等的两个对象，哈希值必须相同
    size_t operator()(const Student& s) const {
        return hash<string>()(s.name) * 31 + s.age;
    }
};

int main() {
    cout << boolalpha;  // 让 bool 输出 true / false，而不是 1 / 0

    cout << "===== 1. 字符串比较 =====\n";
    string s1 = "Hello", s2 = "Hello";
    // Java 里 == 比较的是内存地址，要用 equals 比内容。
    // C++ 的 string 直接用 == 就是比内容，没有这个坑
    cout << (s1 == s2) << "\n";

    cout << "===== 2. unordered_set =====\n";
    unordered_set<string> st;
    st.insert(s1);
    cout << st.count("Hello") << " " << st.count(s2) << "\n";  // count：在就是 1，不在就是 0
    st.insert(s2);            // 内容相同，不会重复放
    cout << st.size() << "\n";  // 还是 1
    st.erase(s1);
    cout << st.empty() << "\n";

    cout << "===== 3. unordered_map =====\n";
    unordered_map<string, string> mp;
    mp["Hello"] = "World";
    cout << mp.count("Hello") << " " << mp[s2] << "\n";
    // 大坑：mp[key] 在 key 不存在时，会"顺手新建"一个默认值！
    cout << "查询前大小：" << mp.size() << "\n";
    if (mp["你好"] == "") cout << "没找到，但是……\n";
    cout << "用 [] 查询后大小：" << mp.size() << "\n";  // 变成 2 了
    // 只想查在不在，要用 count 或 find，它们不会新建
    cout << mp.count("不存在的key") << " " << mp.size() << "\n";

    // 不过这个特性用来计数特别方便：不存在时自动从 0 开始
    unordered_map<char, int> cnt;
    for (char c : string("abracadabra")) cnt[c]++;
    cout << "a 出现了 " << cnt['a'] << " 次\n";

    cout << "===== 4. key 范围小的时候，用数组代替哈希表 =====\n";
    // key 都在 0~99 之间，直接用下标当 key，比哈希表快很多倍
    int arr[100] = {};
    arr[56] = 7285;
    arr[34] = 3671263;
    cout << arr[56] << " " << arr[34] << "\n";

    cout << "===== 5. 自己的结构体当 key =====\n";
    Student a{17, "张三"}, b{17, "张三"};
    // 按内容当 key：a 和 b 内容一样，算同一个
    unordered_map<Student, string, StudentHash> byValue;
    byValue[a] = "这是张三";
    byValue[b] = "这是另一个张三";  // 覆盖了上面那个
    cout << "按内容：" << byValue.size() << " 个，" << byValue[a] << "\n";
    // 按地址当 key：用指针，a 和 b 是两个不同的对象。原库 Java 的 Student 就是这种效果
    unordered_map<Student*, string> byAddr;
    byAddr[&a] = "这是张三";
    byAddr[&b] = "这是另一个张三";
    cout << "按地址：" << byAddr.size() << " 个，" << byAddr[&a] << "，" << byAddr[&b] << "\n";
    return 0;
}
