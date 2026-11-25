/*
   蓝桥题库 204  压缩字符串
   ----------------------------------------------------------------
   难度：易 LV.3      标签：新手

   【题目描述】
       实现一个算法来压缩一个字符串。压缩的要求如下：

       1. 需要判断压缩能不能节省空间，仅在压缩后字符串比原字符串长度更短时进行压缩。
       2. 压缩的格式是把连续相同的字符替换为「字符 + 数字」，
          例如 "AAABCCDDDD" 变为 "A3BC2D4"。
          （只出现一次的字符后面不跟数字）

   【输入描述】
       输入一行字符串，长度不超过 500。

   【输出描述】
       输出一行。若输入的字符串可压缩，则输出压缩后的字符串，否则输出 NO。

   【样例】
       输入：AAABCCDDDD
       输出：A3BC2D4

   【我的思路】

   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long
int cnt[256];

signed main()
{
    string s,s2;
    cin>>s;
    int n=s.size(),cnt=1;
    for(int i=0;i<n-1;i++)
    {
        if(s[i]==s[i+1])
        {
            cnt++;
        }
        else
        {
            if(cnt>1)
            {
                s2+=s[i];
                s2+=to_string(cnt);
                cnt=1;
            }
            else
            {
                s2+=s[i];
            }
        }
    }
    if(cnt>1)
    {
        s2+=s[n-1];
        s2+=to_string(cnt);
    }
    else
    {
        s2+=s[n-1];
    }
    int m=s2.size();
    if(m<n)
    {
        cout<<s2;
    }
    else
    {
        cout<<"NO";
    }
    return 0;
}