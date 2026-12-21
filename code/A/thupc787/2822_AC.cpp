#include <bits/stdc++.h>

using namespace std;

int T, c[30];
string a;
bool flag;

int main() {
    scanf("%d", &T);
    
    while (T--) {
        memset(c, flag = 0, sizeof(c));
        cin >> a;
        
        for (int i = 0; i < a.size(); ++i)
            c[a[i] - 'a'] ^= 1;
        
        cin >> a;
        
        for (int i = 0; i < a.size(); ++i)
            c[a[i] - 'a'] ^= 1;
        
        for (int i = 0; i < 26; ++i)
            flag |= c[i];
        
        if (flag) putchar('0');
        else putchar('1');
    }
    
    return 0;
}