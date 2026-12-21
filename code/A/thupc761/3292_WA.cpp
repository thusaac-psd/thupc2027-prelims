#include<bits/stdc++.h>
using namespace std;
const int maxn=1e6+5;
int m,n,T;
char s[maxn],t[maxn];
bool vis[26];
int main()
{
    for(scanf("%d",&T);T--;)
    {
        scanf("%s%s",s+1,t+1),n=strlen(s+1),m=strlen(t+1);
        memset(vis,0,sizeof(vis));
        for(int i=1;i<=n;i++) vis[s[i]-'a']^=1;
        for(int i=1;i<=m;i++) vis[t[i]-'a']^=1;
        int flg=1;
        for(int i=0;i<25;i++) flg&=!vis[i];
        printf("%d",flg);
    }
    putchar('\n');
    return 0;
}