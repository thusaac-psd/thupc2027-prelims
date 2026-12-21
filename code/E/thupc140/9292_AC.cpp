#include <bits/stdc++.h>
using namespace std;
const int maxn = 1e5 + 5;
int n;
int a[maxn];
char s[maxn];
int main() {
    scanf("%d", &n);
    int m = (n + 1) >> 1;
    printf("%d\n", m);
    fflush(stdout);
    for(int i = 1; i <= m; i ++) {
        printf("%d %d\n", i + 1, min(n, i + m));
        fflush(stdout);
    }
    scanf("%s", s + 1);
    bool one = false;
    for(int i = 1; i <= m; i ++) {
        if(s[i] == '1') {
            one = true;
            break;
        }
    }
    if(!one) {
        printf("1\n");
        fflush(stdout);
        return 0;
    }
    if(s[1] == '1') {
        int sum = 0;
        for(int i = 1; i <= m; i ++) {
            if(s[i] == '1') sum ++;
            else break;
        }
        printf("%d\n", 1 + sum);
        fflush(stdout);
        return 0;
    }
    for(int i = 1; i <= m; i ++) {
        if(s[i] == '1') {
            printf("%d\n", min(i + m, n));
            fflush(stdout);
            break;
        }
    }
    return 0;
}
/*
8
1111
ans:4
*/
