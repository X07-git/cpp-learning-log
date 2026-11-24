/*
   蓝桥题库 203  确定字符串是否是另一个的排列
   ----------------------------------------------------------------
   难度：易 LV.1      标签：新手

   【题目描述】
       实现一个算法来识别一个字符串 str2 是否是另一个字符串 str1 的排列。
       排列的解释：如果把 str1 的字符拆开、重新排列后再拼起来，能得到 str2，
       那么就说 str2 是 str1 的排列。（注意：本题不忽略大小写）

       如果 str2 是 str1 的排列，输出 YES；否则输出 NO。

   【输入描述】
       第一行为字符串 str1；
       第二行为字符串 str2；
       两个字符串长度均不超过 100。

   【输出描述】
       输出一行，如果 str2 是 str1 的排列，输出 YES；否则输出 NO。

   【样例】
       输入：acb
             bac
       输出：YES

   【我的思路】

   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long
bool ok=true;


signed main()
{
    string s1,s2;
    cin>>s1>>s2;
    sort(s1.begin(),s1.end());
    sort(s2.begin(),s2.end());
    if(s1!=s2)
    {
        ok=false;
    }
    cout<<(ok?"YES":"NO");
    return 0;
}