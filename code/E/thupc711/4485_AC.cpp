#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);

    int n;
    std::cin >> n;

    int m = (n + 1) / 2;

    std::cout << m << '\n';

    for (int i = 1; i <= m; i++)
        std::cout << i << ' ' << i + m - 1 << '\n';

    std::cout << std::flush;

    char s[100002];
    std::cin >> s;

    int f = 0;
    int l = 0;

    for (int i = 0; i < m; i++)
    {
        if (s[i] == '1')
        {
            if (f == 0)
                f = i + 1;
            l = i + 1;
        }
    }

    int p;

    if (n % 2 == 0 && f == 0)
        p = n;
    else if (f == 1)
        p = l;
    else
        p = f + m - 1;

    std::cout << p << '\n';
    std::cout << std::flush;

    return 0;
}