#include <bits/stdc++.h>
int c[2][114];
std::string s;
int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    std::cout.tie(0);
    int t;
    for(std::cin>>t;t--;) {
        for(int i = 0;i < 26;i++) {
            c[0][i] = 0;
            c[1][i] = 0;
        }
        std::cin>>s;
        for(int i = 0;i < s.size();i++) {
            c[0][s[i]-'a']++;
        }
        std::cin>>s;
        for(int i = 0;i < s.size();i++) {
            c[1][s[i]-'a']++;
        }
        for(int i = 0;i < 26;i++) {
            if((c[0][i]&1)^(c[1][i]&1)) {
                std::cout<<0;
                goto fail;
            }
        }
        std::cout<<1;
        fail:;
    }
    return 0;
}