#include<bits/stdc++.h>
#define ll long long
#define pa pair<int,int>
#define fi first
#define se second
#define pb emplace_back
using namespace std;
const int N = 100010;
int n, m;
int ml[N], mr[N];
int isr[N];
int main()
{
    scanf("%d", &n);
    if(n % 2 == 0)
    {
        m = n / 2;
        for(int i = 1; i <= m; i++)
            ml[i] = i + 1, mr[i] = i + n / 2;
    }
    else
    {
        m = (n / 2) + 1;
        for(int i = 1; i <= m; i++)
            ml[i] = i, mr[i] = i + n / 2;
    }
    printf("%d\n", m);
    for(int i = 1; i <= m; i++)printf("%d %d\n", ml[i], mr[i]);
    fflush(stdout);
    for(int i = 1; i <= m; i++)
    {
        char c = getchar();
        while(c != '0' && c != '1')c = getchar();
        if(c == '1')isr[ml[i]]++, isr[mr[i] + 1]--;
        else
        {
            isr[1]++;
            isr[ml[i]]--;
            isr[mr[i] + 1]++;
        }
    }
    for(int i = 1; i <= n; i++)
    {
        isr[i] += isr[i - 1];
        if(isr[i] == m)printf("%d\n", i);
    }
    return 0;
}
