#include<iostream>
#include<string>
int a[200005];
std::string str;
int main() {
    int n; std::cin >> n;
    std::cout << (n + 1) / 2 << '\n';
    if (n & 1) {
        for (int i = 1; i <= (n + 1) / 2; i++) {
            std::cout << i << " " << i + n / 2 << '\n';
        }
    } else {
        for (int i = 2; i <= (n + 1) / 2 + 1; i++) {
            std::cout << i << " " << i + (n - 1) / 2 << '\n';
        }
    }
    std::cout << std::flush;
    std::cin >> str;
    for (int i = 1; i <= (n + 1) / 2; i++) a[i] = str[i - 1] - '0';
    if (a[1]) {
        for (int i = 2; i <= (n + 1) / 2 + 1; i++) {
            if (!a[i]) {
                if (n & 1) std::cout << i - 1 << std::endl;
                else std::cout << i << std::endl;
                return 0;
            }
        }
    } else {
        for (int i = 2; i <= (n + 1) / 2; i++) {
            if (a[i]) {
                if (n & 1) std::cout << i + n / 2 << '\n';
                else std::cout << i + (n - 1) / 2 + 1 << '\n';
                return 0;
            }
        }
        std::cout << 1 << '\n';
    }
}
