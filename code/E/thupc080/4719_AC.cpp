#include<bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10;
char s[N];

int main()
{
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    printf("%d\n", m);
    for(int i = 1; i <= m; i ++) printf("%d %d\n", i, m + i - 1);
    fflush(stdout);
    scanf("%s", s + 1);
    int ans = 0;
    int l = 1, r = m;
    while(l <= m)
    {
        if(s[l] == '0') l ++;
        else break;
    }
    while(r >= 1)
    {
        if(s[r] == '0') r --;
        else break;
    }
    if(l == 1) printf("%d\n", r);
    else printf("%d\n", l + m - 1);
    fflush(stdout);
    return 0;
}