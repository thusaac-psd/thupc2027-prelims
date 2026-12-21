#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n;
    std::cin >> n;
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
    // Ranges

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