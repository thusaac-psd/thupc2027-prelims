#include<bits/stdc++.h>
#define ll long long
#define pir pair<int,int>
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define mp make_pair
using namespace std;
template<typename T> inline void chkmin(T &a,T b){a=min(a,b);}
template<typename T> inline void chkmax(T &a,T b){a=max(a,b);}
inline int re()
{
    int f=1,num=0;
    char c=getchar();
    while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
    while(c>='0'&&c<='9') num=num*10+c-'0',c=getchar();
    return num*f;
}
inline ll rell()
{
    int f=1;ll num=0;
    char c=getchar();
    while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
    while(c>='0'&&c<='9') num=num*10+c-'0',c=getchar();
    return num*f;
}
int T;
void clear();
const int N=1000010;
int n,m;
char s[N],t[N];
int tong1[N],tong2[N];
void work()
{
    for(int i=1;i<=26;i++) tong1[i]=tong2[i]=0;
    scanf("%s%s",s+1,t+1);
    n=strlen(s+1);m=strlen(t+1);
    for(int i=1;i<=n;i++) tong1[s[i]-'a'+1]++;
    for(int i=1;i<=m;i++) tong2[t[i]-'a'+1]++;
    for(int i=1;i<=26;i++) if(tong1[i]%2!=tong2[i]%2){printf("0");return;}
    printf("1");
    return;
}
int main()
{
    T=re();
    while(T--) work(),clear();
    return 0;
}
void clear()
{
    return;
}