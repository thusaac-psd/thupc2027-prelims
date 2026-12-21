#include<bits/stdc++.h>

int main() {
    int n; std::cin >> n;
    std::cout << (n+1)/2 << std::endl;
    for (int i = 1; i <= (n+1)/2; ++i) {
        std::cout << i <<" "<< i+(n-1)/2 << std::endl;
    }
    std::string a; std::cin >> a; a = '*' + a;
    int fir = n, lst = 0;
    for (int i = 1; i <= (n+1)/2; ++i) {
        if (a[i] == '1') {
            fir = std::min(i, fir); lst = std::max(i, lst);
        }
    }
    if (fir == n && lst == 0) {
        std::cout << n << std::endl;
        return 0;
    }
    if (lst != (n+1)/2) {
        std::cout << lst << std::endl;
        return 0;
    }
    std::cout << fir + (n-1)/2 << std::endl;
}