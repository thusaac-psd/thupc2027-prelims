#include <bits/stdc++.h>
#define N 150010
#define M 15000010
using namespace std;
typedef long long ll;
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
        int n=0;for(char c=getchar();c!=EOF&&c!='\n'&&c!=' ';c=getchar())s[n++]=c;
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
int n, m, rot = 1, cnt, l[N], r[N], pos[N];
char s[M], c[M];
int hd[M], nxt[M], top[M], dep[M], q[M], fa[M];
int tr[19000][26], ct, qe[N];
bitset<M> ed, vis;
int b[M], ans;
inline int gt(int u, char x)
{
	if (q[u] > 0) return tr[q[u]][x - 'a'];
	if (!(q[u] & (1 << (x - 'a')))) return 0;
	for (int v = hd[u]; v; v = nxt[v]) if (c[v] == x) return v;
	return 0;
}
inline void build()
{
	cnt = 1, q[1] = ++ct, hd[1] = 0, ed.reset(), vis.reset();
	for (int i = 1; i <= n; i++)
	{
		int u = 1;
		for (int j = l[i], v; j <= r[i]; j++, u = v)
			if (!(v = gt(u, s[j])))
			{
				v = ++cnt, fa[v] = u, c[v] = s[j], dep[v] = dep[u] + 1;
				if (q[u] > 0) tr[q[u]][c[v] - 'a'] = v;
				else q[u] |= 1 << (c[v] - 'a');
				q[v] = dep[v] <= 3 ? ++ct : INT_MIN;
				nxt[v] = hd[u], hd[u] = v;
			}
		pos[i] = u, ed[u] = 1;
	}
	int h = 0, t = 0;
	for (int v = hd[1]; v; v = nxt[v]) top[v] = 1, qe[t++ % N] = v;
	while (h < t)
	{
		int u = qe[h++ % N];
		for (int v = hd[u]; v; v = nxt[v])
		{
			int nw = top[u], w;
			while (nw != 1 && !(w = gt(nw, c[v]))) nw = top[nw];
			if (nw == 1) w = gt(nw, c[v]);
			top[v] = w ? w : 1, qe[t++ % N] = v;
		}
	}
}
inline int sol(int up[], int pr[])
{
	int len = dep[pos[rot]], ans = len;
	for (int i = 1; i <= len; i++) b[i] = 0;
	vis.reset(); fill(q + 1, q + 1 + cnt, 0);
	auto ins = [&](int u, int w)
		{
			while (u != 1 && !q[u])
			{
				int x = min(w, dep[u]);
				q[u] = ~b[x], b[x] = u, u = up[u];
			}
		};
	ins(pos[rot], len);
	for (int i = len; i; i--)
		while (b[i])
		{
			int r = b[i], u = r;
			b[i] = ~q[r];
			if (vis[r]) continue;
			while (1)
			{
				vis[u] = 1;
				if (ed[u]) ans = i, ins(u, i);
				while (1)
				{
					while (hd[u] && vis[hd[u]]) hd[u] = nxt[hd[u]];
					if (hd[u] || u == r) break;
					u = pr[u];
				}
				if (!hd[u]) break;
				int v = hd[u]; hd[u] = nxt[v], u = v;
			}
		}
	for (int i = 1; i <= n; i++) if (!vis[pos[i]]) return 0;
	return ans;
}
int main()
{
    read(n);
	for (int i = 1; i <= n; i++){
        l[i] = m + 1;int cur=0;
        char c;for(c=getchar();c<'a'||c>'z';c=getchar());
        for(;c>='a'&&c<='z';c=getchar())s[l[i]+cur]=c,cur++;
        r[i] = (m += cur), rot = r[i] - l[i] < r[rot] - l[rot] ? i : rot;
        // for(int j=l[i];j<=r[i];j++)cerr<<s[j];
        // cerr<<'\n';
    }
	if (n == 1) return cout << m, 0;
	build();
	ans = sol(top, fa);
	if (ans == 0) return cout << 0, 0;
	fill(hd + 1, hd + cnt + 1, 0);
	for (int i = 2; i <= cnt; i++) if (top[i] != 1) nxt[i] = hd[top[i]], hd[top[i]] = i;
	ans = min(ans, sol(fa, top));
    write(ans);
	return 0;
}