/* ================================================================
   [Day 11] 奖学金排序
   ----------------------------------------------------------------
   日期：2026-12-08
   结果：CE → 改 3 处后 AC
   错因标签：数组/容器混用 / 比较写错 / 输出格式 / 宏带来的类型问题

   【题目】
       按总分排名输出前五名（奖学金）。
       排序规则：总分降序 → 语文降序 → 学号升序。

       输入：第一行 n，接下来 n 行每行三个整数（语文、数学、英语）。
             学号按输入顺序从 1 开始。
       输出：前五名，每行两个整数——学号和总分（空格隔开）。

       数据范围：5 ≤ n ≤ 209，每科 0~100

       样例输入：
           8
           80 89 89
           88 98 78
           90 67 80
           87 66 91
           78 89 91
           88 99 77
           78 89 64
           78 89 98
       样例输出：
           8 265
           2 264
           6 264
           1 258
           5 258

   【我的错误写法】
       ① sort(a.begin(), a.end(), cmp);          // CE
       ② if(a.chi != a.chi) return a.chi > b.chi;  // 永假
       ③ cout << a[i].id << "\n" << a[i].tot << "\n";  // 两行
       ④ min(5, n)                                // CE（类型不一致）

   【错在哪】
       ① 普通数组没有 .begin() / .end()
          error: request for member 'begin' in 'a',
                 which is of non-class type 'student [309]'
          数组用「地址区间」：sort(a, a + n, cmp);
          只有 vector / string / deque 这类容器才有成员函数 begin()/end()。

       ② a.chi != a.chi —— 自己和自己比，永远为假
          应该是 a.chi != b.chi。
          后果：「总分相同按语文」这条规则完全失效，
                语文高的同学排不到前面。
          （同一周已经犯过 if(b=0)、sum[i]=... 这类"抄错一个字母"的错）

       ③ 输出格式错：题目要「每行两个数」，
          写成了学号一行、总分一行，判题直接不算对。

       ④ min(5, n) 编译失败：
          error: no matching function for call to 'min(int, long long int&)'
          因为 #define int long long 把 n 变成了 long long，
          而字面量 5 是 int，min 是模板函数，两个参数类型必须相同。

   【关于那个宏的连带坑】
       #define int long long 是"文本替换"，连强制转换都不放过：
           (int)n   →  (long long)n      ← 所以 (int)n 解决不了 min 报错！
       正确的几种写法：
           min(5LL, n)                字面量加 LL
           min<long long>(5, n)       显式模板参数
           (5 < n) ? 5 : n            三元
           for (int i = 0; i < n && i < 5; i++)     ← 这题推荐

       另外用这个宏必须写 signed main()，不能写 int main()。

   【正确写法】
   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long

struct student
{
    int id, chi, mat, eng, tot;
};

/* 总分降序 → 语文降序 → 学号升序 */
bool cmp(const student &a, const student &b)
{
    if (a.tot != b.tot) return a.tot > b.tot;      /* ① 总分降序 */
    if (a.chi != b.chi) return a.chi > b.chi;      /* ② 语文降序 */
    else                return a.id  < b.id;       /* ③ 学号升序 */
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    student a[309];                                 /* 按题目上限开，多留几个 */

    for (int i = 0; i < n; i++)
    {
        cin >> a[i].chi >> a[i].mat >> a[i].eng;
        a[i].id  = i + 1;                           /* 学号 = 输入顺序 */
        a[i].tot = a[i].chi + a[i].mat + a[i].eng;  /* 总分自己算 */
    }

    sort(a, a + n, cmp);                            /* 数组：地址区间 */

    for (int i = 0; i < n && i < 5; i++)            /* 不依赖 min，避开类型坑 */
    {
        cout << a[i].id << " " << a[i].tot << "\n"; /* 学号和总分同一行 */
    }
    return 0;
}

/* ================================================================
   【教训】
       1. 数组和容器是两套接口：
              vector  →  sort(v.begin(), v.end(), cmp)
              数组    →  sort(a, a + n, cmp)
          .begin() 是容器的成员函数，数组没有。

       2. 比较函数里每个 != 左边是 a、右边必须是 b。
          a.chi != a.chi 永远为假，规则静默失效，样例还可能通过。

       3. 输出格式要一个字一个字对：这题是「每行两个整数，空格隔开」，
          写成两行就是 WA。

       4. #define int long long 会连带改变：
              int main()   → 必须改成 signed main()
              (int)x       → 变成 (long long)x，转换失败
              min(5, n)    → 类型不一致，编译错误
          数据范围不超过 2×10^9 时，不加这个宏更省心。

       5. 排序前想清楚"三个关键字分别升降"，每个关键字单独决定 > 还是 <，
          最后一定要用学号兜底，否则相等元素的顺序不确定。
   ================================================================ */
