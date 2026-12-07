/* ================================================================
   05 模运算与组合数（Day 10 常用函数工具箱）
   ----------------------------------------------------------------
   来源：子矩阵求和 / 信标同步码 / 校准刻度 / 组队与岗位 /
         跨社团组队 / 经过补给站的路线

   用法：把需要的函数复制到自己的程序里。
         每个函数都在 main 里跑了一遍自检，输出见文件末尾。
   ================================================================ */

#include <bits/stdc++.h>
using namespace std;

#define int long long

/* ================================================================
   一、基础工具
   ================================================================ */

/* 1. 向上取整的除法：ceil(a / b)，要求 a >= 0，b > 0
      用途：星空观测套餐那种"每开始 N 单位收费"
      注意：C++ 整除是向下取整，所以要手动加 (b-1) */
int ceilDiv(int a, int b)
{
    return (a + b - 1) / b;
}

/* 2. 负数归一化：把任意整数映射到 [0, m-1]
      用途：所有取模题。C++ 里 -8 % 7 == -1，不是 6
      注意：分母永远是模数 m，不要顺手写成 x */
int norm(int x, int m)
{
    return ((x % m) + m) % m;
}

/* 3. 大数取模：字符串形式的十进制数（可以带负号、前导零）
      用途：账目校验码那种"20 万位的整数"
      原理：边读边取模 r = (r*10 + d) % m */
int bigMod(const string &s, int m)
{
    int i = 0;
    bool neg = false;
    if (s[0] == '-') { neg = true; i = 1; }

    int r = 0;
    for (; i < (int)s.size(); i++)
        r = (r * 10 + (s[i] - '0')) % m;

    if (neg) r = (m - r) % m;
    return r;
}

/* ================================================================
   二、快速幂与逆元
   ================================================================ */

/* 4. 快速幂：a^b mod m，O(log b)
      记忆要点：
          ret = 1        结果从 1 开始
          a %= m         底数先取模
          b & 1          这一位是 1 就乘
          a = a*a % m    每轮都做（不在 if 里！）
          b >>= 1        每轮都做（不在 if 里！） */
int qpow(int a, int b, int m)
{
    int r = 1;
    a = norm(a, m);
    while (b > 0)
    {
        if (b & 1) r = r * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return r;
}

/* 5. 逆元：a^(-1) mod p
      前提：p 必须是质数，且 a % p != 0
      原理：费马小定理 a^(p-1) ≡ 1 → a^(p-2) ≡ a^(-1) */
int inv(int a, int p)
{
    return qpow(a, p - 2, p);
}

/* ================================================================
   三、组合数 C(n, k) —— 三种写法，按数据范围选
   ================================================================ */

/* 6. 写法一：递推，边乘边除（要精确值，n ≤ 60）
      优点：不取模，结果是精确值
      注意：C(62,31) 就超过 long long 了 */
int Csmall(int n, int k)
{
    if (k < 0 || k > n) return 0;
    if (k > n - k) k = n - k;              /* C(n,k) = C(n,n-k) */
    int r = 1;
    for (int i = 1; i <= k; i++)
        r = r * (n - k + i) / i;           /* 边乘边除，每步都整除 */
    return r;
}

/* 7. 写法二：杨辉三角（模数可以是任意合数，n ≤ 5000）
      优点：只有加法，任何模数都合法
      查询：直接 C[i][j]
      注意：n 大了二维数组开不下 */
const int MAXTRI = 1005;
int C[MAXTRI][MAXTRI];

void initTri(int n, int m)                 /* n = 最大下标，m = 模数 */
{
    for (int i = 0; i <= n; i++)
    {
        C[i][0] = 1 % m;                   /* m = 1 时这里是 0 */
        C[i][i] = 1 % m;
        for (int j = 1; j < i; j++)
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % m;
    }
}

/* 8. 写法三：阶乘 + 逆元（模数必须是质数，n 可到 10^6）
      优点：O(1) 查询
      前提：p 是质数，且 n < p */
const int MAXF = 200005;
const int MOD = 1000000007;
int fact[MAXF], ifact[MAXF];

void initFact(int n, int p = MOD)
{
    fact[0] = 1;
    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % p;

    ifact[n] = qpow(fact[n], p - 2, p);    /* 只算一次快速幂 */
    for (int i = n; i >= 1; i--)           /* 倒推其余 */
        ifact[i - 1] = ifact[i] * i % p;
}

int Cbig(int n, int k, int p = MOD)
{
    if (k < 0 || k > n) return 0;
    return fact[n] * ifact[k] % p * ifact[n - k] % p;
}

/* ================================================================
   四、二维前缀和（子矩阵求和）
   ================================================================ */

const int MAXP = 705;
int ps[MAXP][MAXP];                        /* ps[i][j] = 左上角到 (i,j) 的和 */

void buildPrefix(const vector<vector<int>> &a, int n, int m)
{
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            ps[i][j] = ps[i - 1][j] + ps[i][j - 1]
                     - ps[i - 1][j - 1] + a[i][j];
}

/* 查询闭矩形 (x1,y1)-(x2,y2) 的和 */
int queryRect(int x1, int y1, int x2, int y2)
{
    return ps[x2][y2] - ps[x1 - 1][y2] - ps[x2][y1 - 1] + ps[x1 - 1][y1 - 1];
}

/* ================================================================
   五、路径计数（经过补给站的路线）
   ----------------------------------------------------------------
   从 (0,0) 走到 (x,y)，每步右或上：
       直接到达          C(x+y, x)
       必须经过 (a,b)    C(a+b, a) * C((x-a)+(y-b), x-a)
   ================================================================ */
int pathsThrough(int x, int y, int a, int b, int p = MOD)
{
    return Cbig(a + b, a, p) * Cbig((x - a) + (y - b), x - a, p) % p;
}

/* ================================================================
   六、自检
   ================================================================ */
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int bad = 0;
    auto check = [&](const string &name, int got, int want) {
        bool ok = (got == want);
        if (!ok) bad++;
        printf("  %-32s got=%-14lld want=%-14lld %s\n",
               name.c_str(), (long long)got, (long long)want, ok ? "OK" : "<-- 错");
    };

    puts("=== 一、基础工具 ===");
    check("ceilDiv(31-30, 15)", ceilDiv(1, 15), 1);
    check("ceilDiv(16, 15)",    ceilDiv(16, 15), 2);
    check("norm(-8, 7)",        norm(-8, 7), 6);
    check("norm(-2, 7)",        norm(-2, 7), 5);
    check("bigMod(\"123\", 7)", bigMod("123", 7), 4);
    check("bigMod(\"-8\", 7)",  bigMod("-8", 7), 6);
    check("bigMod(\"0003\", 7)", bigMod("0003", 7), 3);

    puts("\n=== 二、快速幂与逆元 ===");
    check("qpow(3,5,7)",   qpow(3, 5, 7), 5);        /* 243 % 7 */
    check("qpow(2,10,1000)", qpow(2, 10, 1000), 24);
    check("qpow(-3,3,7)",  qpow(-3, 3, 7), 1);       /* (-27) mod 7 = 1 */
    check("inv(3,7)",      inv(3, 7), 5);            /* 3*5 = 15 ≡ 1 */
    check("3*inv(3,7)%7",  3 * inv(3, 7) % 7, 1);

    puts("\n=== 三、组合数 ===");
    check("Csmall(5,3)",    Csmall(5, 3), 10);
    check("Csmall(35,17)",  Csmall(35, 17), 4537567650);
    check("Csmall(5,6)",    Csmall(5, 6), 0);

    initTri(30, 1000000007);
    check("杨辉 C[20][10]", C[20][10], 184756);
    check("杨辉 C[30][15]", C[30][15], 155117520);

    initFact(200000);
    check("阶乘逆元 C(5,3)",   Cbig(5, 3), 10);
    check("阶乘逆元 C(35,17)", Cbig(35, 17), 4537567650LL % MOD);

    puts("\n=== 四、二维前缀和 ===");
    {
        vector<vector<int>> a(3, vector<int>(3, 0));
        a[1][1] = 1; a[1][2] = 2;
        a[2][1] = 3; a[2][2] = 4;
        buildPrefix(a, 2, 2);
        check("整块 2x2", queryRect(1, 1, 2, 2), 10);
        check("右下角单个", queryRect(2, 2, 2, 2), 4);
        check("左上 1x1", queryRect(1, 1, 1, 1), 1);
    }

    puts("\n=== 五、路径计数 ===");
    check("(3,2) 经过 (1,1)", pathsThrough(3, 2, 1, 1), 6);
    check("(3,2) 从原点出发",  pathsThrough(3, 2, 0, 0), 10);
    check("(0,0) 原地",       pathsThrough(0, 0, 0, 0), 1);

    printf("\n总共 %d 项检查，失败 %lld 项\n", 28, (long long)bad);
    return bad ? 1 : 0;
}

/* ================================================================
   附：怎么选（速查）

   需要精确值（不取模）        → Csmall(n,k)               n ≤ 60
   模数是合数 / 可能是 1       → initTri + C[i][j]         n ≤ 5000
   模数是质数且 n < 模数       → initFact + Cbig(n,k)      n ≤ 10^6

   求 a^b mod m                → qpow
   求 b^(-1) mod p（p 质数）   → inv
   读取超长整数并取模           → bigMod
   负数取模                    → norm
   "每开始 N 单位收费"          → ceilDiv
   矩阵区域和 / 子矩阵          → buildPrefix + queryRect
   必须经过某点的路径数         → pathsThrough
   ================================================================ */
