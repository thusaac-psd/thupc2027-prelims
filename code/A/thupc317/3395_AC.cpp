#include <bits/stdc++.h>
using namespace std;
const int N=1e6+99;
int T;
char s[N],r[N];
int n,m,num[30],nnum[30];
int main(){
    for(scanf("%d",&T);T--;){
        scanf("%s %s",s+1,r+1);
        memset(num,0,sizeof num);
        memset(nnum,0,sizeof nnum);
        n=strlen(s+1);
        m=strlen(r+1);
        for(int i=1;i<=n;i++)num[s[i]-'a']^=1;
        for(int i=1;i<=m;i++)nnum[r[i]-'a']^=1;
        bool ok=1;
        for(int i=0;i<=26;i++)if(num[i]!=nnum[i])ok=0;
        putchar(ok?'1':'0');
    }
    puts("");
    return 0;
}