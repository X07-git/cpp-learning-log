/* ================================================================
   [Day 11] 成绩排序
   ----------------------------------------------------------------
   日期：2026-12-10
   结果：AC（但 cmp 少了兜底 return，属于"能跑但危险"）
   错因标签：比较函数不完整 / 值传递 / 结构体排序写法

   【题目】
       按成绩从高到低排列学生名单；成绩相同则姓名字典序小者在前。

       输入：第一行 n
             接下来 n 行，每行一个只含英文的姓名和一个成绩
       输出：按规定顺序，每行一个姓名和成绩

       数据范围：1 ≤ n ≤ 19；姓名长度 1~20；成绩 0~100

       样例输入：
           4
           Alice 90
           Bob 90
           Carol 85
           David 100
       样例输出：
           David 100
           Alice 90
           Bob 90
           Carol 85

   【我的写法】
       struct student
       {
           int score;
           string name;
       };
       student a[20];

       bool cmp(student a, student b)
       {
           if(a.score != b.score) return a.score > b.score;
           if(a.name  != b.name)  return a.name  < b.name;
       }                                  // ← 少了兜底 return

       signed main()
       {
           ...
           cin >> a[i].name >> a[i].score;
           sort(a, a + n, cmp);
           ...
       }

   【问题在哪】
       ① cmp 末尾没有 return（编译器已警告）
          warning: control reaches end of non-void function
          当两个元素分数、姓名都相同时，函数走到末尾，返回值是未定义的。
          排序算法依赖 cmp 的返回值，拿到垃圾值可能排错甚至崩溃。
          修法：最后一行写 return a.name < b.name;（分数相同直接比姓名）。

       ② 参数用了值传递：bool cmp(student a, student b)
          每次比较都完整复制两个 student（里面有 string，复制要分配内存）。
          n 小时看不出问题，n 大了会明显变慢。
          修法：bool cmp(const student &a, const student &b)

       ③ sort 的区间写法是对的：sort(a, a + n, cmp)
          数组没有 .begin()，用"首地址 + 元素个数"。
          注意 a + n 是"跳过 n 个元素"的地址，不是最后一个元素的地址
          （区间左闭右开），它只当终点用，不能解引用。

   【关于结构体大小】
       sort 的区间永远按"元素个数"写，和元素里塞了多少东西无关：
           int       4 字节    sort(a, a + n)
           结构体   440 字节    sort(a, a + n, cmp)
       a + n 由编译器自动折算成字节地址：起点 + n × sizeof(元素)

   【正确写法】
   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long

struct student
{
    int score;
    string name;
};

student a[25];                       /* n ≤ 19，多留几个 */

/* 成绩降序 → 姓名升序 */
bool cmp(const student &a, const student &b)
{
    if (a.score != b.score) return a.score > b.score;   /* ① 成绩高的在前 */
    return a.name < b.name;                            /* ② 同分按姓名字典序 */
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> a[i].name >> a[i].score;                /* 先姓名后成绩 */

    sort(a, a + n, cmp);

    for (int i = 0; i < n; i++)
        cout << a[i].name << " " << a[i].score << "\n";

    return 0;
}

/* ================================================================
   【教训】
       1. 返回 bool 的比较函数，最后一行一定要有兜底 return。
          写成
              if (关键字1不同) return ...;
              if (关键字2不同) return ...;
              return 关键字3 < ...;        ← 这行不能省
          少了它，所有关键字都相等时函数走到末尾，返回值未定义。

       2. cmp 的参数永远写 const &：
              bool cmp(const 结构体 &a, const 结构体 &b)
          结构体里只要有一个 string / vector，值传递就会复制内存。

       3. 结构体排序的 sort 区间和普通数组一样：sort(a, a + n, cmp)。
          元素多大都不影响写法，a + n 由编译器折算成字节地址。

       4. 读入顺序要照题目来：这题是"姓名 成绩"，写反了整张表就错位
          （而且排序结果看起来还挺正常，很难发现）。
   ================================================================ */
