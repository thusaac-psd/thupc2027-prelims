#include <iostream>

int main()
{
    int n;
    std::cin >> n;

    int m = (n + 1) / 2;

    std::cout << m << std::endl;

    for (int i = 1; i <= m; i++)
        std::cout << i << ' ' << i + m - 1 << std::endl;

    char s[100002];
    std::cin >> s;

    for (int i = 1; i <= n; i++)
    {
        int b = 1;

        for (int j = 1; j <= m; j++)
        {
            int c = (j <= i && i <= j + m - 1) ? '1' : '0';
            if (s[j - 1] != c)
                b = 0;
        }

        if (b)
        {
            std::cout << i << std::endl;
            break;
        }
    }

    return 0;
}