#include <bits/stdc++.h>

using namespace std;

int n, mn = -1, mx;
string s;

int main() {
    scanf("%d", &n);
    printf("%d\n", (n + 1) / 2);
    
    for (int i = 0; i < (n + 1) / 2; ++i)
        printf("%d %d\n", i + 1, i + (n + 1) / 2);
    
    fflush(stdout);
    cin >> s;
    
    for (int i = 0; i < s.size(); ++i)
        if (s[i] == '1')
            { mn = i + 1; break; }
    
    for (int i = s.size() - 1; ~i; --i)
        if (s[i] == '1')
            { mx = i + 1; break; }
    
    if (mn == -1)
        printf("%d", n);
    else if (mn == 1)
        printf("%d", mx);
    else
        printf("%d", mn + (n + 1) / 2 - 1);
    
    fflush(stdout);
    
    return 0;
}