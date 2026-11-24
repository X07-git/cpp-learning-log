/*
   蓝桥题库 202  确定字符串是否包含唯一字符
   ----------------------------------------------------------------
   难度：易 LV.1      标签：新手

   【题目描述】
       实现一个算法来识别一个字符串的字符是否是唯一的（忽略字母大小写）。
       若唯一，则输出 YES，否则输出 NO。

   【输入描述】
       输入一行字符串，长度不超过 100。

   【输出描述】
       输出一行，若字符串的字符是唯一的，则输出 YES，否则输出 NO。

   【样例】
       输入：abd25+
       输出：YES

   【运行限制】
       最大运行时间 1s，最大运行内存 256M

   【我的思路】

   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long
int cnt[256];
bool ok=true;
signed main()
{
    string s;
    cin>>s;
    int n=s.size();
    for(int i=0;i<n;i++)
    {
        s[i]=tolower(s[i]);
        cnt[s[i]]++;
        if(cnt[s[i]]>1)
        {
            ok=false;
            break;
        }
    }
    cout<<(ok?"YES":"NO");

    return 0;
}