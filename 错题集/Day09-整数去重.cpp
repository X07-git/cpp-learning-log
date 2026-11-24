/* ================================================================
   [Day 09] 整数去重
   ----------------------------------------------------------------
   日期：2026-11-21
   结果：CE → WA
   错因标签：容器用法 / 逻辑

   【题目】
       输入 n 个整数，输出去重后的个数（第一行）和升序序列（第二行）。
       数据范围：0 ≤ n ≤ 2×10^5，-10^9 ≤ a[i] ≤ 10^9

   【我的错误写法】
       set<int> a(n);                                  // ① 报错
       for (set<int>::iterator it = a.begin(); it != a.end(); ++it)
       {                                               // ② 边遍历边插入
           cin >> x;
           a.insert(x);
       }
       for (set<int>::iterator it = a.begin(); it != a.end(); ++it)
           cout << *it << " ";                         // ③ 忘了第一行输出个数

   【错在哪】
       ① set 没有 "开 n 个" 的构造，编译直接失败：
          no matching function for call to 'std::set<long long>::set(long long&)'
          只有 vector / string 这种"数组式"容器才有 (n) 构造。
       ② 循环条件用 a.begin()/a.end()，而循环体又在 a.insert()，
          正在遍历的容器被修改，迭代器失效，还可能死循环。
       ③ 题目要求两行输出，第一行是个数，漏了。

   【正确写法】
   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main()
{
    int n;
    cin >> n;

    set<int> a;                        /* 空的 set，不能写 a(n) */
    for (int i = 0; i < n; i++)        /* 读入和插入分开做 */
    {
        int x;
        cin >> x;
        a.insert(x);                   /* 重复的自动忽略 */
    }

    cout << a.size() << "\n";          /* 第一行：不同整数的个数 */

    for (set<int>::iterator it = a.begin(); it != a.end(); ++it)
        cout << *it << " ";            /* 第二行：升序（set 自动排好） */
    cout << "\n";

    return 0;
}

/* ================================================================
   【教训】
       set / map / stack / queue 都是"插入式"容器，没有 (n) 构造；
       只有 vector / string 能预先开 n 个。
       遍历容器时不要修改它——插入和遍历必须分成两个循环。
   ================================================================ */