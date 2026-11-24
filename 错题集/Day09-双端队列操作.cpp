/* ================================================================
   [Day 09] 双端队列操作
   ----------------------------------------------------------------
   日期：2026-11-24
   结果：样例过，实则漏输出（提交会 WA）
   错因标签：输出遗漏 / 样例未覆盖

   【题目】
       支持 push_front x / push_back x / pop_front / pop_back / front / back / size；
       每次"删除、查看或 size"输出一行结果，空队列删除或查看输出 EMPTY。
       1 ≤ q ≤ 2×10^5

   【我的错误写法】
       else if (s == "pop_front")
       {
           if (dq.empty()) cout << "EMPTY\n";
           else dq.pop_front();          // 删了就完事，没输出
       }
       else if (s == "pop_back")
       {
           ...
           else dq.pop_back();
       }

   【错在哪】
       题目说"每次执行删除、查看或 size 操作时输出一行结果"——
       删除也要输出**被删掉的那个值**（同期"栈操作模拟"那题写得更明确：
       "pop 成功时输出并删除栈顶元素"）。

       样例里一次成功的 pop 都没有，所以样例照样过：

           pop_front   ← 空队列，走 EMPTY
           front       ← 空队列，EMPTY
           push_back 5
           push_front 2
           front       ← 2
           back        ← 5

       实测（自造用例）：
           4 / push_back 5 / pop_back / size
              我的输出: 0        正确: 5 0

   【正确写法】
   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main()
{
    int q;
    cin >> q;

    deque<int> dq;

    for (int i = 0; i < q; i++)
    {
        string op;
        cin >> op;

        if (op == "push_front")
        {
            int x;
            cin >> x;
            dq.push_front(x);
        }
        else if (op == "push_back")
        {
            int x;
            cin >> x;
            dq.push_back(x);
        }
        else if (op == "pop_front")
        {
            if (dq.empty()) cout << "EMPTY\n";
            else
            {
                cout << dq.front() << "\n";    /* 先输出被删的值 */
                dq.pop_front();
            }
        }
        else if (op == "pop_back")
        {
            if (dq.empty()) cout << "EMPTY\n";
            else
            {
                cout << dq.back() << "\n";
                dq.pop_back();
            }
        }
        else if (op == "front")
        {
            if (dq.empty()) cout << "EMPTY\n";
            else cout << dq.front() << "\n";
        }
        else if (op == "back")
        {
            if (dq.empty()) cout << "EMPTY\n";
            else cout << dq.back() << "\n";
        }
        else if (op == "size")
        {
            cout << dq.size() << "\n";
        }
    }
    return 0;
}

/* ================================================================
   【验证】
       样例         EMPTY / EMPTY / 2 / 5
       成功 pop     push_back 5 / pop_back / size  ->  5 / 0
       两端 pop     1 / 2 / 0

   【教训】
       ① 删除类操作先问一句：要不要输出被删掉的值？
          "输出一行结果"通常就是指那个值。
       ② 样例没覆盖的地方最危险——自己补一组"成功的 pop"就能发现。
       ③ 分支用 else if (op == "size") 明确写出来，别用 else 兜底。
   ================================================================ */