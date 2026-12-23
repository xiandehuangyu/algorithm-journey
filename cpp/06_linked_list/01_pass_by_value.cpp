// 按值传递、传指针、传引用：为什么有时改了没用，有时改了有用？
// 对应原库：class009/ListReverse.java 的 main 部分
//
// 输入：无，直接运行，先自己猜输出，再对答案
//
// 学链表之前一定要弄懂这个，否则会一直困惑"我明明改了 head，外面怎么没变"。

#include <bits/stdc++.h>
using namespace std;

struct Number {
    int val;
};

// 1. 按值传递：形参是一份复印件，改复印件不影响原件
void byValue(int a) { a = 0; }

// 2. 传引用（多一个 &）：形参是原件的别名，改它就是改原件。Java 没有这种写法
void byRef(int& a) { a = 0; }

// 3. 传指针：指针本身也是按值传的，也就是"地址"的复印件
//    把复印件改成 nullptr，外面那个指针不受影响
void changePointer(Number* b) { b = nullptr; }

// 4. 但是顺着地址找过去，改的是同一个对象，外面能看到
void changeContent(Number* b) { b->val = 6; }

// 5. 指针的引用：连"外面那个指针指向谁"都能改
void changePointerByRef(Number*& b) { b = nullptr; }

// 6. 数组作为参数时，传过去的其实是首元素地址，所以效果和传指针一样
void changeArray(int c[]) { c[0] = 100; }

// 7. vector 不是数组！不加 & 就会把整个 vector 复制一份，
//    既改不到外面，又白白花 O(n) 的时间，这是竞赛里常见的超时原因
void vecByValue(vector<int> v) { v[0] = 100; }
void vecByRef(vector<int>& v) { v[0] = 100; }

int main() {
    int a = 10;
    byValue(a);
    cout << "按值传 int：" << a << "\n";  // 10，没变
    byRef(a);
    cout << "传引用 int：" << a << "\n";  // 0，变了

    Number obj{5};
    Number* b = &obj;
    changePointer(b);
    cout << "改指针的复印件：" << b->val << "\n";  // 5，b 还指着原来的对象
    changeContent(b);
    cout << "顺着指针改内容：" << b->val << "\n";  // 6，变了
    changePointerByRef(b);
    cout << "通过引用改指针：" << (b == nullptr ? "b 变成空了" : "b 没变") << "\n";

    int c[] = {1, 2, 3, 4};
    changeArray(c);
    cout << "传数组：" << c[0] << "\n";  // 100，变了

    vector<int> v = {1, 2, 3, 4};
    vecByValue(v);
    cout << "按值传 vector：" << v[0] << "\n";  // 1，没变
    vecByRef(v);
    cout << "传引用 vector：" << v[0] << "\n";  // 100，变了
    return 0;
}
