// 比较器：自己决定"谁排在前面"
// 对应原库：class026/Code03_Comparator.java
//
// 输入：无，直接运行，对照输出和注释看
//
// Java 的比较器返回负数 / 0 / 正数；C++ 的比较器只回答一个问题：
//   "a 是否应该严格排在 b 的前面？" 是就返回 true，否则返回 false

#include <bits/stdc++.h>
using namespace std;

struct Employee {
    int id, company, age;  // id 是独一无二的编号，后面用来解决去重的问题
};

// 写成结构体的比较器，set / map / priority_queue 的类型参数里需要用这种形式
struct ByAge {
    bool operator()(const Employee& a, const Employee& b) const { return a.age < b.age; }
};

void print(const string& name, const vector<Employee>& v) {
    cout << name << "：";
    for (auto& e : v) cout << "(" << e.company << "," << e.age << ") ";
    cout << "\n";
}

int main() {
    vector<Employee> v = {{1, 2, 27}, {2, 1, 60}, {3, 4, 19}, {4, 3, 23}, {5, 1, 35}, {6, 3, 55}};

    cout << "===== 1. 排序，输出格式是 (公司编号,年龄) =====\n";
    sort(v.begin(), v.end(), ByAge());  // 注意有括号：这里要传一个对象
    print("年龄从小到大", v);

    // 用 lambda 更常见。想从大到小，把 < 换成 > 就行
    sort(v.begin(), v.end(), [](const Employee& a, const Employee& b) { return a.age > b.age; });
    print("年龄从大到小", v);

    // 多个条件：先比第一个，不同就直接定胜负；相同才比第二个
    sort(v.begin(), v.end(), [](const Employee& a, const Employee& b) {
        if (a.company != b.company) return a.company < b.company;
        return a.age < b.age;
    });
    print("先公司后年龄", v);
    // 千万不要写成 <= ！
    // sort 要求：a 和 b 相等时，"a 在 b 前"和"b 在 a 前"都必须是 false。
    // 写成 <= 两个都是 true，自相矛盾，数据一多程序可能直接崩溃（下标越界）

    cout << "===== 2. 有序表去不去重，由比较器决定 =====\n";
    // set 判断"相同"的方式：a 不在 b 前，b 也不在 a 前，那就是相同。
    // 这里只比较年龄，所以年龄一样就被认为是同一个，加不进去
    set<Employee, ByAge> s1(v.begin(), v.end());
    cout << "加入前 " << s1.size();
    s1.insert({7, 2, 27});
    cout << "，加入 (2,27) 之后 " << s1.size() << "，被去重了\n";

    // 不想去重：把所有条件都比完，最后再比一个独一无二的 id
    auto cmp = [](const Employee& a, const Employee& b) {
        if (a.company != b.company) return a.company < b.company;
        if (a.age != b.age) return a.age < b.age;
        return a.id < b.id;
    };
    set<Employee, decltype(cmp)> s2(v.begin(), v.end(), cmp);
    cout << "加入前 " << s2.size();
    s2.insert({7, 2, 27});
    cout << "，加入 (2,27) 之后 " << s2.size() << "，没有去重\n";

    cout << "===== 3. 堆的比较器是反着的 =====\n";
    // priority_queue 把"排在最后面的"放在堆顶。
    // 所以用"年龄小的排前面"这个比较器，堆顶反而是年龄最大的！
    priority_queue<Employee, vector<Employee>, ByAge> pq(v.begin(), v.end());
    cout << "用 ByAge 的堆，堆顶年龄是 " << pq.top().age << "\n";
    // 记法：想要堆顶最小，就写 >；想要堆顶最大，就写 <，和 sort 正好相反

    cout << "===== 4. 字典序 =====\n";
    // 从第一个字符开始逐个比，第一个不同的位置定胜负，和长度无关；
    // 前面都相同时，短的更小。就像查字典
    string a = "abcde", b = "ks";
    cout << boolalpha << (a < b) << " " << (string("ab") < string("abc")) << "\n";
    // 特别注意："10" < "9" 是 true，因为 '1' < '9'。数字字符串不能这样比大小
    cout << (string("10") < string("9")) << "\n";
    return 0;
}
