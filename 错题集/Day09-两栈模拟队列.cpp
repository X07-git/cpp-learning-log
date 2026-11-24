/* ================================================================
   [Day 09] 用两个栈模拟队列
   ----------------------------------------------------------------
   日期：2026-11-24
   结果：能 AC，但没按题目要求实现
   错因标签：考点偏离（用错数据结构）

   【题目】
       支持 enqueue x 与 dequeue；空队列出队时输出 EMPTY。
       题目明确要求：**用两个栈模拟队列**。
       1 ≤ q ≤ 2×10^5

   【我的写法】
       queue<int> qu;                 // 直接用了队列
       ...
       qu.push(x);
       qu.front(); qu.pop();

   【错在哪】
       输出完全正确，判题也会 AC，但这道题的考点是——
       **用两个后进先出的栈拼出先进先出的队列**。
       直接调用 queue，等于把考点跳过了，练不到东西。

   【正确写法】
       in  栈：只负责入队
       out 栈：只负责出队（栈顶就是队头）
       out 为空时，把 in 全部倒进 out；out 不空时绝不能再倒。
   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main()
{
    int q;
    cin >> q;

    stack<int> in;      /* 入队 */
    stack<int> out;     /* 出队 */

    for (int i = 0; i < q; i++)
    {
        string s;
        cin >> s;

        if (s == "enqueue")
        {
            int x;
            cin >> x;
            in.push(x);                  /* 入队 = 压进 in */
        }
        else                              /* dequeue */
        {
            if (out.empty())              /* out 空才把 in 倒过来 */
            {
                while (!in.empty())
                {
                    out.push(in.top());
                    in.pop();
                }
            }

            if (out.empty()) cout << "EMPTY\n";
            else
            {
                cout << out.top() << "\n";    /* 队头 = out 的栈顶 */
                out.pop();
            }
        }
    }
    return 0;
}

/* ================================================================
   【验证】
       sample: 1 / dequeue            -> EMPTY
       基本:   enqueue 1 / enqueue 2 / dequeue / dequeue   -> 1 / 2
       交错:   enqueue 1 / dequeue / enqueue 2 / dequeue / dequeue
                                       -> 1 / 2 / EMPTY
       随机对拍 300 组（与 std::queue 比）：0 组不一致

   【教训】
       ① 题目写了"用两个栈模拟"，就别用 queue —— 考点优先于 AC。
       ② 只在 out 为空时倒栈；out 不空时倒一次就会打乱顺序。
       ③ 每个元素最多被搬一次，总复杂度 O(q)，均摊 O(1)。
   ================================================================ */