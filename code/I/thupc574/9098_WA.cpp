#include <bits/stdc++.h>

using namespace std;

namespace SpadeZ
{
int main()
{
    long long x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    long long u1, v1, u2, v2, u3, v3;
    cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;

    auto check = [&](long long x1, long long y1, long long x2, long long y2,
                     long long x3, long long y3)
    {
        long long dx = u1 - x1, dy = v1 - y1;
        if (u2 - x2 != dx || u3 - x3 != dx || v2 - y2 != dy || v3 - y3 != dy)
            return false;
        long long A1 = x2 - x1, B1 = x3 - x2, C1 = -dx;
        long long A2 = y2 - y1, B2 = y3 - y2, C2 = -dy;
        auto calc = [&](long long A1, long long B1, long long C1, long long A2,
                        long long B2, long long C2)
        {
            if (abs(C1) % gcd(abs(A1), abs(B1)) ||
                abs(C2) % gcd(abs(A2), abs(B2)))
                return false;
            if (A1 * B2 != A2 * B1)
                return true;
            return A1 * C2 == A2 * C1 && B1 * C2 == B2 * C1;
        };
        return calc(3 * A1, 3 * B1, C1, 3 * A2, 3 * B2, C2) ||
               calc(3 * A1, 3 * B1, C1 + A1 + 2 * B1, 3 * A2, 3 * B2,
                    C2 + A2 + 2 * B2) ||
               calc(3 * A1, 3 * B1, C1 + 2 * A1 + B1, 3 * A2, 3 * B2,
                    C2 + 2 * A2 + B2);
    };

    if (check(x1, y1, x1 + x1 - x3, y1 + y1 - y3, x1 + x1 - x2, y1 + y1 - y2) ||
        check(x2 + x2 - x3, y2 + y2 - y3, x2, y2, x2 + x2 - x1, y2 + y2 - y1) ||
        check(x3 + x3 - x2, y3 + y3 - y2, x3 + x3 - x1, y3 + y3 - y1, x3, y3) ||
        check(x1, y1, x2, y2, x1 + x2 - x3, y1 + y2 - y3) ||
        check(x1, y1, x1 + x3 - x2, y1 + y3 - y2, x3, y3) ||
        check(x2 + x3 - x1, y2 + y3 - y1, x2, y2, x3, y3) ||
        check(x1, y1, x2, y2, x3, y3))
        cout << "Yes\n";
    else
        cout << "No\n";

    return 0;
}
} // namespace SpadeZ

int main()
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T = 1;
    cin >> T;
    while (T--)
        SpadeZ::main();
    return 0;
}
