#include <bits/stdc++.h>
#define N 150010
#define M 15000010
using namespace std;
#if(defined(_WIN32)||defined(_WIN64))
#define fread _fread_nolock
#define fwrite _fwrite_nolock
#else
#define fread fread_unlocked
#define fwrite fwrite_unlocked
#endif
#define SuperIO
namespace FastIO_SuperGetcharPutchar{
    const int LENGTH=1<<21;
    char ibuf[LENGTH],obuf[LENGTH],*p1,*p2,*p3=obuf,*p4=obuf+LENGTH-1; 
    inline void sp_flush(){fwrite(obuf,1,p3-obuf,stdout),p3=obuf;}
    inline char sp_getchar(){
        if(p1==p2){
            p2=(p1=ibuf)+fread(ibuf,1,LENGTH,stdin);
            return p1==p2?EOF:*p1++;
        } return *p1++;
    } inline void sp_putchar(const char &x){*p3++=x;if(p3==p4)sp_flush();}
    struct FLUSH{~FLUSH(){sp_flush();}}HSULF;
}
#define getchar FastIO_SuperGetcharPutchar::sp_getchar
#define putchar FastIO_SuperGetcharPutchar::sp_putchar
#ifndef SuperIO
    #if(defined(_WIN32)||defined(_WIN64))
    #define getchar _getchar_nolock
    #define putchar _putchar_nolock
    #else
    #define getchar getchar_unlocked
    #define putchar putchar_unlocked
    #endif
#endif
typedef long long ll;
namespace FastIO_Plus{
    inline int read(){
        char c=getchar();int f=1;for(;c<'0'||c>'9';c=getchar())if(c=='-')f=-f;
        int s=0;for(;c>='0'&&c<='9';c=getchar())s=(s<<1)+(s<<3)+(c^48);
        return s*f;
    }inline ll lread(){
        char c=getchar();int f=1;for(;c<'0'||c>'9';c=getchar())if(c=='-')f=-f;
        ll s=0;for(;c>='0'&&c<='9';c=getchar())s=(s<<1)+(s<<3)+(c^48);
        return s*f;
    }inline void read(char&c){c=getchar();}
#ifndef SuperIO
    inline void read(float&x){scanf("%f",&x);}
    inline void read(double&x){scanf("%lf",&x);}
    inline void read(long double&x){scanf("%Lf",&x);}
#endif
    inline void read(char*s){
        char c;for(c=getchar();c=='\n'||c==' ';c=getchar());
        int n=0;for(;c!=EOF&&c!='\n'&&c!=' ';c=getchar())s[n++]=c;
        s[n]='\0';
    }template<typename T>inline void read(T&x){
        char c=getchar();T f=T(1);
        for(;c<'0'||c>'9';c=getchar())if(c=='-')f=T(-1);
        for(x=T(0);c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);x=f*x;
    }template<typename T,typename...Arp>inline void read(T&x,Arp&...arp){read(x),read(arp...);}
    const int LENGTH=(1<<7);char stk[LENGTH];int ToP;
    inline void write(const char&c){putchar(c);}
    inline void write(const char*s){int len=strlen(s);for(register int i=0;i<len;i++)putchar(s[i]);}
    template<typename T>inline void write(T val){
        if(val==0)return putchar('0'),void(0);
        if(val<0)putchar('-'),val=-val;
        for(ToP=0;val>0;stk[ToP++]=val%10+'0',val/=10);
        for(;ToP;putchar(stk[--ToP]));
    }template<typename T,typename...Arp>inline void write(T x,Arp...arp){write(x),write(arp...);}
}using namespace FastIO_Plus;
int n, m, rot = 1, cnt;
int l[N], r[N], nw;
char s[M], c[M];
int ans;
int hd[M], nxt[M], dep[M], top[M];
int pos[N];
bitset<M> ed, vis;
inline int gt(int u, char c)
{
	for (int v = hd[u]; v; v = nxt[v])
		if (::c[v] == c)
			return v;
	return 0;
}
int q[M];
int b[M];
inline void ins(int u, int val)
{
	while (u != 1 && top[u] > 0)
	{
		int v = top[u], w = min(val, dep[u]);
		top[u] = ~b[w], b[w] = u, u = v;
	}
}
inline void sol()
{
	cnt = 1, hd[1] = 0, ed.reset(), vis.reset();
	for (int i = 1; i <= n; i++)
	{
		nw = 1;
		for (int j = l[i], v; j <= r[i]; j++, nw = v)
			if (!(v = gt(nw, s[j])))
				v = ++cnt, c[v] = s[j], hd[v] = 0, nxt[v] = hd[nw], hd[nw] = v, dep[v] = dep[nw] + 1;
		pos[i] = nw, ed[nw] = 1;
	}
	int h = 1, t = 0;
	for (int v = hd[1]; v; v = nxt[v]) top[v] = 1, q[++t] = v;
	while (h <= t)
	{
		int u = q[h++], w;
		for (int v = hd[u]; v; v = nxt[v])
		{
			nw = top[u];
			while (nw != 1 && !(w = gt(nw, c[v]))) nw = top[nw];
			if (nw == 1) w = gt(nw, c[v]);
			top[v] = w ? w : 1, q[++t] = v;
		}
	}
	int len = dep[pos[rot]]; ans = min(ans, len);
	for (int i = 1; i <= len; i++) b[i] = 0;
	ins(pos[rot], len);
	for (int i = len; i; i--)
		while (b[i])
		{
			int u = b[i], t = 0;
			b[i] = ~top[u];
			if (vis[u]) continue;
			q[++t] = u;
			while (t)
			{
				u = q[t--], vis[u] = 1;
				if (ed[u]) ans = min(ans, i), ins(u, i);
				for (int v = hd[u]; v; v = nxt[v]) if (!vis[v]) q[++t] = v;
			}
		}
	for (int i = 1; i <= n; i++) if (!vis[pos[i]]) ans = 0;
}
int main()
{
	ans = 1e9;read(n);
	for (int i = 1; i <= n; i++) {
        l[i] = m + 1;int cur=0;char c;for(c=getchar();c<'a'||c>'z';c=getchar());
        for(;c>='a'&&c<='z';c=getchar())s[l[i]+cur]=c,cur++;//,cerr<<"!!! getchar "<<c<<'\n',cur++;
        r[i] = (m += cur), rot = r[i] - l[i] < r[rot] - l[rot] ? i : rot;
        // cerr<<"len: "<<l[i]<<' '<<r[i]<<'\n';
        // cerr<<"found: ";for(int i=l[i];i<=r[i];i++)cerr<<s[i];cerr<<' '<<cur<<'\n';
    }
	sol();
	for (int i = 1; i <= n; i++) reverse(s + l[i], s + r[i] + 1);
	sol();
    write(ans,'\n');
	return 0;
}