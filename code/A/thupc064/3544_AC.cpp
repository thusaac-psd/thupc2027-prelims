#include<ctime>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
typedef long long ll;
using namespace std;
bool ST; namespace fast_IO {
#define IOSIZE 100000
	static unsigned int precision = 6, POW[10] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};	// 鍚戜笅鍙栨暣鍒板皬鏁扮偣鍚庣 precision 浣?
	static char obuf[IOSIZE], *p3 = obuf;
#ifdef ONLINE_JUDGE
	static char ibuf[IOSIZE], *p1 = ibuf, *p2 = ibuf;
#define getchar() ((p1==p2)and(p2=(p1=ibuf)+fread(ibuf,1,IOSIZE,stdin),p1==p2)?(EOF):(*p1++))
#endif
#define putchar(x) ((p3==obuf+IOSIZE)&&(fwrite(obuf,p3-obuf,1,stdout),p3=obuf),*p3++=x)
	inline int64_t read() { int64_t s = 0; int w = 1; char ch; while (ch = getchar(), !(ch>47 and ch<58) and (ch != EOF)) if (ch == '-') w = -1; if (ch == EOF) return false; while ((ch>47 and ch<58)) s = s * 10 + ch - 48, ch = getchar(); return s * w; }
	template<typename T> static inline bool read(T &s) { s = 0; int w = 1; char ch; while (ch = getchar(), !(ch>47 and ch<58) and (ch != EOF)) if (ch == '-') w = -1; if (ch == EOF) return false; while ((ch>47 and ch<58)) s = s * 10 + ch - 48, ch = getchar(); return s *= w, true; }
	template<typename T> static inline void print(T x) { if (x < 0) putchar('-'), x = -x; if (x > 9) print(x / 10); putchar(x % 10 + 48); }
	static inline bool read(char &s) { while (s = getchar(), isspace(s) and s != EOF); return s != EOF; }
	static inline void print(char x) { putchar(x); }
	static inline bool read(char *s) { char ch; while (ch = getchar(), (ch<33) && ch != EOF); if (ch == EOF) return false; while (!(ch<33) and (ch != EOF)) *s++ = ch, ch = getchar(); *s = '\0'; return true; }
	static inline void print(char *x) { while (*x) putchar(*x++); }
	static inline void print(const char *x) { for (int i = 0; x[i]; i++) putchar(x[i]); }
	static inline bool read(std::string& s) { s = ""; char ch; while (ch = getchar(), (ch<33) and ch != EOF); if (ch == EOF) return false; while (!(ch<33)) s += ch, ch = getchar(); return true; }
	static inline void print(std::string x) { for (int i = 0, n = x.size(); i < n; i++) putchar(x[i]); }
	static inline bool read(bool &b) { char ch; while(ch=getchar(), (ch<33) and ch != EOF); return ch == EOF ?false :(b=ch^48, true); }
	static inline void print(bool b) { putchar(b+48); }
	static inline bool read(double &x) { char ch = getchar(); int f = 1; for(; (ch<48 or 57<ch) and (ch != EOF); ch=getchar()) if(ch == '-')	f = -1; if(ch == EOF)	return false; for(x=0; 47<ch and ch<58; ch=getchar())	x = x*10 + (ch^48); if(ch != '.')	return x *= f, true; double y = 0.1; for(ch=getchar(); 47<ch and ch<58; ch=getchar())	x += y*(ch^48), y /= 10; return x *= f, true; }
	static inline void print(double x) { if(x < 0) putchar('-'), x = -x; if(!precision) print((unsigned long long)(x-(unsigned long long)(x)>=0.5 ?x+1 :x)); else { unsigned long long xx = x; double y = ((x-xx)*POW[precision]); unsigned long long yy = (y-(unsigned long long)(y)>=0.5 ?y+1 :y); if(yy == POW[precision])	xx++, yy = 0; print(xx), putchar('.'); for(int j=precision-1; ~j; j--)	putchar(48+yy/POW[j]%10); } }
	template<typename T, typename... T1> static inline int read(T& a, T1&... other) { return read(a) + read(other...); }
	template<typename T, typename... T1> static inline void print(T a, T1... other) { print(a), print(other...); }
	static struct Fast_IO {
		bool flag = 1;
		inline ~Fast_IO() { fwrite(obuf, p3 - obuf, 1, stdout); }
		// inline void SetPrecision(int x) { if(x > 9)	throw runtime_error("Precision too high!"); else if(x < 0) throw runtime_error("Precision too low!"); else precision = x; } // 娴偣鏁扮簿搴﹁涓?x锛屽嵆绮剧‘鍒板皬鏁扮偣鍚?x 浣嶃€?
		inline operator bool() { return flag; }
	} io;
	Fast_IO& operator >> (Fast_IO &io, char *b) { return io.flag &= read(b), io; }
	template<typename T> static Fast_IO& operator >> (Fast_IO &io, T &b) { return io.flag &= read(b), io; }
	template<typename T> static Fast_IO& operator << (Fast_IO &io, T b) { return print(b), io; }
#define cout io
#define cin io
#define endl '\n'
} using namespace fast_IO;
namespace furina{
	const int N = 1e2, mod = 998244353, inf = 0x7fffffff >> 1;

    string s, t;
    int ts[26], tt[26];

    inline void solve(){
        cin >> s >> t;
        for(int i = 0; i < 26; i++)
            ts[i] = tt[i] = 0;
        for(int i = 0; i < s.length(); i++)
            ts[s[i] - 'a'] ^= 1;
        for(int i = 0; i < t.length(); i++)
            tt[t[i] - 'a'] ^= 1;
        
        for(int i = 0; i < 26; i++)
            if(ts[i] != tt[i])
                return cout << 0, void();
        cout << 1;
    }

	int main(){
        int T;
        cin >> T;
        while(T--)
            solve();
        cout << '\n';
        return 0;
	}
} bool ED;
signed main(){
	furina::main();
	cerr << 1000. * clock() / CLOCKS_PER_SEC << "ms" << '\n';
	cerr << (abs(&ST - &ED) >> 20) << "mb" << '\n';
	return 0;
}
/*
g++ -o furina furina.cpp -std=c++14 -Wall -O2 -lm -Wl,--stack=2000000000 & furina
*/