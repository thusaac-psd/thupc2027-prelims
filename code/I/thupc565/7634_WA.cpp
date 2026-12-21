//蒟蒻一枚 RP++
#include <bits/stdc++.h>
#define Mem(a,b) memset((a),(b),sizeof((a)))
#define eb emplace_back
#define pb push_back
using namespace std;
using i64 = long long;
using uint = unsigned int;
using ui64 = unsigned long long;
using i128 = __int128;
constexpr int N = 2e5 + 15, mod = 998244353;
constexpr i64 inf = 1e18;
constexpr double eps = 1e-6, PI = 3.14159265358979323846264;


bool MS;

inline int get2(i64 a, i64 b, i64 c) {
    a = (a % 2 + 2) % 2;
    b = (b % 2 + 2) % 2;
    c = (c % 2 + 2) % 2;
    if (a == 0 && b == 0 && c == 0) return 0;
    if (a == 1 && b == 1 && c == 1) return 1;
    return 2;
}

inline int get3(i64 a, i64 b, i64 c) {
    a = (a % 3 + 3) % 3;
    b = (b % 3 + 3) % 3;
    c = (c % 3 + 3) % 3;
    if (a == b && b == c) return a;
    if (a != b && b != c && a != c) return 3;
    return 4;
}

bool check3(i64 a, i64 b, i64 c, i64 A, i64 B, i64 C) {
    i64 a3 = (a % 3 + 3) % 3;
    i64 b3 = (b % 3 + 3) % 3;
    i64 c3 = (c % 3 + 3) % 3;
    i64 A3 = (A % 3 + 3) % 3;
    i64 B3 = (B % 3 + 3) % 3;
    i64 C3 = (C % 3 + 3) % 3;
    
    if (get3(a3, b3, c3) != get3(A3, B3, C3)) return false;
    if (get3(a3, b3, c3) == 3) {
        if (a3 != A3 || b3 != B3 || c3 != C3) return false;
    }
    return true;
}

inline i64 Dis(i64 x1, i64 y1, i64 x2, i64 y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

inline void solve() {
    i64 x1, y1, x2, y2, x3, y3;
    i64 u1, v1, u2, v2, u3, v3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    vector<i64> d1 = {Dis(x1, y1, x2, y2), Dis(x1, y1, x3, y3), Dis(x2, y2, x3, y3)};
    vector<i64> d2 = {Dis(u1, v1, u2, v2), Dis(u1, v1, u3, v3), Dis(u2, v2, u3, v3)};
    sort(d1.begin(), d1.end());
    sort(d2.begin(), d2.end());
    if (d1 != d2) {
        cout << "No\n";
        return;
    }
    if (get2(x1, x2, x3) != get2(u1, u2, u3) || get2(y1, y2, y3) != get2(v1, v2, v3)) {
        cout << "No\n";
        return;
    }
    i64 dx1 = x1 - y1, dx2 = x2 - y2, dx3 = x3 - y3;
    i64 du1 = u1 - v1, du2 = u2 - v2, du3 = u3 - v3;
    if (get2(dx1, dx2, dx3) != get2(du1, du2, du3)) {
        cout << "No\n";
        return;
    }
    if (!check3(x1, x2, x3, u1, u2, u3)) {
        cout << "No\n";
        return;
    }
    if (!check3(y1, y2, y3, v1, v2, v3)) {
        cout << "No\n";
        return;
    }
    if (!check3(dx1, dx2, dx3, du1, du2, du3)) {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
}

bool MT;

int main () {
    int T_T;
    cin >> T_T;
    while (T_T --) solve ();
#ifndef ONLINE_JUDGE
    cerr << "Memory:" << (&MS - &MT) / 1048576.0 << "MB Time:" << clock() << "ms" << endl;
#endif
    return 0;
}
/*
1. 该开 i64 的地方你开了吗？
2. 你的数组开够了吗？
3. 该取模的地方你取模了吗？
4. 你有没有理解错题意？
5. 你有没有细致的捋过整个思路？
6. 想到了再写
*/

/*
……

……这是我的失误。

我的选择，和因它而发生的这一切。

直到最后，迎来了这样的结局，我才明白您是对的……

……我知道，事到如今再来说这些，还挺厚脸皮的。但还是拜托您了。
老师。

我想，您一定会忘记我说的这些话，不过……没关系。
因为就算您什么都不记得了，在相同的情况下，应该还是会做那样的选择吧……

所以……重要的不是经历，是选择。
很多很多，只有您才能做出的选择。

我们以前聊过……关于背负责任之人的话题吧。
我当时不懂……但是现在，我能理解了。
身为大人的责任与义务。以及在其延长线上的，您所做出的选择。
甚至还有，您做出选择时的那份心情。
……

所以，老师。
您是我唯一可以信任的大人，
我相信您一定能找到，
通往与这扭曲的终点所截然不同的……
另一种结局的正确选项。

所以，老师，请您一定要……
……
把和我们的缘分，
和我们在一起的所有珍贵的回忆……
珍藏起来。

是的。……因为珍贵的东西绝不会消失。
就像「奇迹」一样……

所以回去吧，老师。
回到我们所有「奇迹」停留的地方。
……

而且，只有这才是……
通过无法理解之物，理解我们自己的唯一方法。
……

一直以来谢谢你了，
老师。
*/

//Vanitas vanitatum, et omina vanitas.