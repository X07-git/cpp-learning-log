# sort、cmp、unique、erase 答疑整理

> 来源：Day 11 排序去重作业 + 第十一课自学过程中提出的 13 个问题。
> 每条都是"我当时的疑惑 + 一句话答案 + 实测证据"，代码都跑过。

---

## 一、cmp 到底在干什么

**疑惑：`return a > b;` 只返回 0/1，怎么实现排序？**

**答案：cmp 不排序，它只回答一个问题——"a 该不该排在 b 前面"。sort 反复问它很多次，把这些答案拼成完整顺序。**

实测（3 个元素 `3 1 2`），`sort` 一共问了 4 次：

```
第 1 问: 1 该在 3 前面吗? → 是
第 2 问: 2 该在 1 前面吗? → 否
第 3 问: 2 该在 3 前面吗? → 是
第 4 问: 2 该在 1 前面吗? → 否
结果: 1 2 3
```

4 个元素 `4 2 3 1` 只问了 5 次。

**为什么 0/1 够用**：3 个元素有 6 种排列，每问一次排除一半，问 log₂(6) ≈ 3 次就能定位唯一顺序。这就是比较排序下界 `O(n log n)` 的由来。

**关键：cmp 不修改任何数据。**

```
x.total=90  y.total=85
cmp(x, y) 返回 true
调用之后 x.total=90  y.total=85   ← 完全没变
连调 10 次，数据还是 90 / 85
```

**搬元素的是 sort，cmp 只提供规则。**

---

## 二、cmp 的语义（一句话记死）

```cpp
bool cmp(甲, 乙)
{
    return true;     // 甲 排在 乙 前面
    return false;    // 甲 不排在乙前面
}
```

| 想排成 | 写法 |
|---|---|
| 升序（小的在前） | `return a < b;` |
| 降序（大的在前） | `return a > b;` |
| 字典序降序 | `return a.name > b.name;` |

**永远不要写 `<=` 或 `>=`**：相等时两边都会返回 true，答案自相矛盾，sort 可能错乱甚至崩溃。

---

## 三、结构体 cmp 怎么写

**疑惑：比较 `total` 就判断了整个 a 和 b 吗？**

**答案：对。cmp 只按关键字比较，但 sort 搬动的是整个结构体。**

实测：

```
排序前              排序后
学号3 丙 85     →   学号1 甲 92
学号1 甲 92         学号3 丙 85
学号2 乙 78         学号2 乙 78
```

学号和姓名都跟着总分一起走，没有错位。

### 单关键字

```cpp
struct Student { int id; int total; };

bool cmp(const Student &a, const Student &b)
{
    return a.total > b.total;        /* 总分降序，一行搞定 */
}
```

### 多关键字（最常用，背这段）

```cpp
bool cmp(const Student &a, const Student &b)
{
    if (a.total   != b.total)   return a.total   > b.total;    /* ① 总分降序 */
    if (a.chinese != b.chinese) return a.chinese > b.chinese;  /* ② 语文降序 */
    return a.id < b.id;                                        /* ③ 学号升序兜底 */
}
```

**逐行含义**：

```
总分不同  → 总分高的在前
总分相同  → 看语文，语文高的在前
语文也相同 → 学号小的在前
```

**为什么最后一行不写 if**：走到那里说明前面全相等，直接按学号定序。**它的作用是兜底，保证结果唯一**（sort 不稳定，不加兜底时相等元素顺序不确定）。

实测（5 个学生）：

```
输入                输出
3 90 80             5 95 60    ← 总分最高
1 90 95             1 90 95    ← 90 里语文最高
2 85 99             3 90 80    ← 90/80，学号小的在前
4 90 80             4 90 80
5 95 60             2 85 99    ← 语文 99 但总分最低，最后
```

**注意"丙语文 99 却排最后"——因为总分是第一关键字。**

### 通用模板

```cpp
bool cmp(const 结构体名 &a, const 结构体名 &b)
{
    if (a.第一关键字 != b.第一关键字) return a.第一关键字 > b.第一关键字;  /* 降序 */
    if (a.第二关键字 != b.第二关键字) return a.第二关键字 < b.第二关键字;  /* 升序 */
    return a.第三关键字 < b.第三关键字;                                    /* 兜底 */
}
```

**每个关键字自己选方向：降序 `>`，升序 `<`。**

### lambda 写法（等价，不用写全局函数）

```cpp
sort(s.begin(), s.end(), [](const Student &a, const Student &b) {
    if (a.total   != b.total)   return a.total   > b.total;
    if (a.chinese != b.chinese) return a.chinese > b.chinese;
    return a.id < b.id;
});
```

---

## 四、`const` 和 `&` 是什么意思

**疑惑：`const Rec &a` 里的 const 和 & 分别管什么？**

| 写法 | 复制吗 | 能改原数据吗 | 什么时候用 |
|---|---|---|---|
| `Rec a` | ✅ 复制 | ❌ 改副本 | 几乎不用 |
| `Rec &a` | ❌ 不复制 | ✅ 能改 | 函数需要修改参数 |
| `const Rec &a` | ❌ 不复制 | ❌ 只读 | **只读的大对象（最常用）** |

### 实测：`&` 决定能不能改到原数据

```
byValue(x) 之后  x = 5      ← 没变，改的是副本
byRef(x) 之后    x = 999    ← 变了，改的是原变量

modifyByValue(v) 后  v[0] = 1      ← 没变（整个 vector 被复制）
modifyByRef(v) 后    v[0] = 999    ← 变了
```

### 实测：`&` 决定快不快

排 20 万个结构体（每个约 1 KB）：

```
cmp(Big a, Big b)            356 ms     ← 每次比较复制两份
cmp(const Big &a, ...)        74 ms     ← 不复制，快 4.8 倍
```

### 实测：`const &` 能接临时值，`&` 不能

```cpp
void g(const int &x);
g(5);        // ✅ 字面量可以
g(a + 1);    // ✅ 表达式可以

void f(int &x);
f(5);        // ❌ cannot bind non-const lvalue reference to an rvalue
```

**这就是为什么标准库的函数签名基本都是 `const T &`。**

### 决策口诀

```
要不要改这个参数？
├─ 要改  →  T &
└─ 不改
   ├─ ≤ 8 字节（int/double/char/bool/指针）  →  T
   └─ > 8 字节（string/vector/结构体/map）    →  const T &
```

---

## 五、unique 的返回值到底是什么

**疑惑：数组 `1 2 3 3 3 4 5 5`，unique 返回的是"第一个 5"的位置吗？**

**答案：不是。返回的是"有效区和垃圾区的分界线"，等于 `begin + 去重后的个数`。**

实测：

```
原数组:        1 2 3 3 3 4 5 5    size=8

调 unique 后:  1 2 3 4 5 4 5 5    size=8（没变！）
              ↑ ↑ ↑ ↑ ↑ ↑ ↑ ↑
下标:          0 1 2 3 4 5 6 7
                        ↑
                   返回这里（下标 5），值是残留的 4
```

**关键理解**：

```
有效区: [begin, 返回值)      ← 去重结果
垃圾区: [返回值, end)        ← 残留的旧数据，内容由实现决定，不要依赖
去重后个数 = 返回值 - begin
```

**唯一性**：如果数组本来没有重复元素，返回值直接等于 `end()`，此时**绝对不能解引用**。

**为什么 `erase(unique(...), end())` 是标准写法**：就是把垃圾区删掉。

---

## 六、erase 怎么用

### 两种形态

```cpp
v.erase(pos)              // 删一个位置
v.erase(first, last)      // 删区间【左闭右开】
```

实测：

```
原数组              10 20 30 40 50   size=5
删下标 2（30）      10 20 40 50      size=4
删 [1,3)（20,30）   10 40 50         size=3
删全部              (空)             size=0
去重惯用法          1 2 3 4 5        size=5
```

### 四个常用场景

```cpp
v.erase(v.begin() + 2);                        /* 删一个 */
v.erase(v.begin() + 1, v.begin() + 3);         /* 删一段 */
v.erase(v.begin(), v.end());                   /* 清空（或 v.clear()） */
v.erase(unique(v.begin(), v.end()), v.end());  /* 去重 */
```

### 删掉所有等于 x 的元素

```cpp
v.erase(remove(v.begin(), v.end(), x), v.end());
```

```
原数组 1 2 3 2 4 2  →  删掉所有 2  →  1 3 4
```

### 边遍历边删（正确写法）

```cpp
for (auto it = v.begin(); it != v.end(); )
{
    if (*it % 2 == 0) it = v.erase(it);    /* 用返回值继续 */
    else ++it;
}
```

```
1 2 3 4 5 6  →  删掉偶数  →  1 3 5
```

**错误写法**：`for (...; ++it) if (...) v.erase(it);` —— 迭代器失效 + 跳过元素。

### string 的参数不一样

```cpp
string s = "hello world";
s.erase(0, 5);             // 从下标 0 删 5 个字符  →  " world"
s.erase(s.begin() + 5);    // 用迭代器删一个字符    →  "helloworld"
```

**`string::erase(pos, len)` 的第二个参数是「个数」，不是「结束下标」。**

### set / map 可以按键删

```cpp
set<int> st = {1,2,3,4};
st.erase(2);               // ✅ 按键值删 → 1 3 4

map<string,int> mp;
mp.erase("a");             // ✅ 按 key 删

v.erase(2);                // ❌ vector 不支持，2 不是迭代器
```

### 三个坑

1. **时间复杂度 O(n)**：删中间要把后面的元素整体前移，循环里删 n 次就是 O(n²)
2. **迭代器失效**：erase 后指向被删位置及之后的迭代器全部失效
3. **区间右开**：`v.erase(v.begin(), v.begin()+3)` 删的是 0、1、2 三个

---

## 七、常见错误清单

### cmp

- [ ] 用了 `<=` / `>=`（相等时自相矛盾，可能崩溃）
- [ ] 没用 `const &`（大结构体每比较一次复制两份）
- [ ] 多关键字漏了兜底行（相等元素顺序不确定）
- [ ] 主关键字没放第一个 `if`（顺序错了规则就失效）
- [ ] 结构体初始化顺序和字段声明不一致（编译错误或值错位）

### sort

- [ ] 区间写成 `sort(a, a+n-1)`（右端是 `a+n`，不包含）
- [ ] 想排 `a[1..n]` 写成 `sort(a, a+n)`（应该是 `sort(a+1, a+n+1)`）
- [ ] 传 cmp 时多写了 `()`：`sort(..., cmp())` ❌，`sort(..., cmp)` ✅

### unique

- [ ] 忘记先 `sort`（unique 只合并相邻重复）
- [ ] vector 版忘记配 `erase`（size 不变，尾部是垃圾）
- [ ] 把返回值当长度直接用（要 `- begin`）

### erase

- [ ] vector 版传了值而不是迭代器
- [ ] string 版把「个数」当成「结束下标」
- [ ] 循环遍历时直接 `erase(it)`（要用 `it = v.erase(it)`）

---

## 八、三句话总结

1. **cmp 回答"谁在前"，sort 负责搬元素**——cmp 不排序、不改数据。
2. **降序用 `>`，升序用 `<`，永远不用 `<=` / `>=`**。
3. **unique 返回"去重后的个数（加 begin）"，erase 用来删掉后面的垃圾区。**
