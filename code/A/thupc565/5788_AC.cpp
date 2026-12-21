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
constexpr int N = 2e6 + 15, mod = 998244353;
constexpr i64 inf = 1e18;
constexpr double eps = 1e-6, PI = 3.14159265358979323846264;


bool MS;

string a, b;

inline char solve () {
    cin >> a >> b;
    int ma = 0, mb = 0;
    for (char ch : a) ma ^= 1 << ch - 'a';
    for (char ch : b) mb ^= 1 << ch - 'a';
    return (ma == mb) + '0';
}

bool MT;

int main () {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T_T;
    cin >> T_T;
    while (T_T --) cout << solve ();
#ifndef ONLINE_JUDGE
    cerr << "Memory:" << (&MS - &MT) / 1048576.0 << "MB Time:" << clock() << "ms" << endl;
#endif
    return 0;
}
/*
1. 该开 long long 的地方你开了吗？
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