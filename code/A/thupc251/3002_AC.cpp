#include <bits/stdc++.h>
#define in(x) freopen(#x".in","r",stdin)
#define out(x) freopen(#x".out","w",stdout)
#define ll long long
#define int long long
#define vector basic_string
#define pii array<int,2>
using namespace std;
ll read(){
    ll s=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9') (ch=='-')&&(f=-1),ch=getchar();
    while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
    return s*f;
}
int T,c[30];
char s[1000010],t[1000010];
signed main(){
    //ios::sync_with_stdio(false);
    T=read();
    while(T--){
        memset(c,0,sizeof c);
        scanf("%s%s",s+1,t+1);
        for(int i=1;s[i];i++) c[s[i]-'a']++;
        for(int i=1;t[i];i++) c[t[i]-'a']++;
        int fl=0;
        for(int i=0;i<26;i++) if(c[i]&1) fl=1;
        putchar("10"[fl]);
    }
    return 0;
}