#include <iostream>
#include <string>

#ifdef RunTimeTest
#include <chrono>
#define GetTimeMs std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()
#endif

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n;
    std::cin >> n;
    if (n == 2) {
        std::cout << 1 << '\n' << 1 << ' ' << 1 << '\n';
        std::cout.flush();
        int res;
        std::cin >> res;
        if (res) std::cout << 1 << '\n';
        else std::cout << 2 << '\n';
        std::cout.flush();
        return 0;
    }
    int k = (n + 1) / 2;
    std::cout << k << '\n';
    int l = 1, r = 2 * k - 1;
    std::cout << l << ' ' << k << '\n';
    std::cout << k << ' ' << r << '\n';
    ++l;
    --r;
    while (l < k && r > k) {
        std::cout << l << ' ' << r << '\n';
        ++l;
        --r;
    }
    std::cout.flush();

    std::string res;
    std::cin >> res;
    if (res[0] == '1' && res[1] == '1') std::cout << k << '\n';
    else if (res[0] == '0' && res[1] == '0') std::cout << n << '\n';
    else {
        int f;
        if (res[0] == '1') f = -1;
        else f = 1;
        bool flag = false;
        for (int i = 2; i < k; ++i) {
            if (res[i] == '0') {
                std::cout << k + (k + 1 - i) * f << '\n';
                flag = true;
                break;
            }
        }
        if (!flag) std::cout << k + f << '\n';
    }

    std::cout.flush();

    return 0;
}