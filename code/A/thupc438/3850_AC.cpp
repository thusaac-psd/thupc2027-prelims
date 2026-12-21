#include<bits/stdc++.h>
#define LL long long
#define fi first
#define se second
using namespace std;

const int N=1e6+10;
int T,n,a[26],b[26],m;
char s[N],t[N];

void solve(){
    scanf("%s%s",s+1,t+1);
    n=strlen(s+1);m=strlen(t+1);
    for(int i=0;i<26;i++)a[i]=b[i]=0;
    for(int i=1;i<=n;i++)a[s[i]-'a']++;
    for(int i=1;i<=m;i++)b[t[i]-'a']++;
    for(int i=0;i<26;i++)if(a[i]+b[i]&1)return putchar('0'),void();
    putchar('1');
}

signed main(){
    // freopen("a.in","r",stdin);
    // freopen("a.out","w",stdout);
    scanf("%d",&T);
    while(T--)solve();
    return 0;
}