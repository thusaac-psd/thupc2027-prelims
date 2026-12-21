#include<bits/stdc++.h>
int main() {
    int T; std::cin >> T;
    while (T--) {
        std::string a, b;
        std::cin >> a >> b;
        std::map<char, int> A, B;
        for (int i = 0; i < a.size(); ++i) {
            A[a[i]] += 1;
        }
        for (int i = 0; i < b.size(); ++i) {
            B[b[i]] += 1;
        }
        int flag = 1;
        for (char ch = 'a'; ch <= 'z'; ch += 1) {
            if (A[ch] % 2 != B[ch] % 2) {
                flag = 0;
            }
        }
        std::cout << flag;
    }
    std::cout << '\n';
    return 0;
}