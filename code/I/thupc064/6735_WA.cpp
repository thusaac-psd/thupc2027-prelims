#include<ctime>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#define int __int128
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
	const int N = 2e5, inf = 0x7fffffff >> 1;

    inline int abs(int a){
        return a >= 0 ? a : -a;
    }

    struct vec{
        int x, y;
        friend inline int operator * (const vec &x, const vec &y){
            return x.x * y.y - x.y * y.x;
        }
        inline int dis(){
            return x * x + y * y;
        }
        inline vec rev(){
            if(x > 0 || (x == 0 && y >= 0))
                return {x, y};
            return {-x, -y};
        }
        friend inline bool operator < (const vec &x, const vec &y){
            return x.x != y.x ? x.x < y.x : x.y < y.y;
        }
        friend inline bool operator != (const vec &x, const vec &y){
            return x.x != y.x || x.y != y.y;
        }
    };

    struct node{
        int x, y;
        friend inline vec operator - (const node &x, const node &y){
            return vec{x.x - y.x, x.y - y.y};
        }
    } p[3], q[3];

    inline void solve(){
        cin >> p[0].x >> p[0].y >> p[1].x >> p[1].y >> p[2].x >> p[2].y;
        cin >> q[0].x >> q[0].y >> q[1].x >> q[1].y >> q[2].x >> q[2].y;

        if(abs((p[1] - p[0]) * (p[2] - p[0])) != abs((q[1] - q[0]) * (q[2] - q[0])))
            return cout << "No" << '\n', void();

        vec dlt0 = {p[0].x + p[1].x + p[2].x - p[0].x * 3, p[0].y + p[1].y + p[2].y - p[0].y * 3};
        vec dlt1 = {p[0].x + p[1].x + p[2].x - p[1].x * 3, p[0].y + p[1].y + p[2].y - p[1].y * 3};
        vec dlt2 = {p[0].x + p[1].x + p[2].x - p[2].x * 3, p[0].y + p[1].y + p[2].y - p[2].y * 3};

        //其中，0和1可以表示2，2没用

        auto check = [&](node s, node t) -> bool {
            //以dlt0作为x轴，dlt1作为y轴,s为原点
            t.x -= s.x, t.y -= s.y;

            //先求个交点
            /*
            dlt0.x*k=t.x+dlt1.x*l
            dlt0.y*k=t.y+dlt1.y*l

            (dlt0.x-dlt0.y)*k=t.x-t.y+(dlt1.x-dlt1.y)*l
            */
            
            vec x = dlt0, y = dlt1;

            int D = x.x * y.y - x.y * y.x;
            int D1 = t.x * y.y - x.y * t.y;
            int D2 = x.x * t.y - y.x * t.x;
            if(D1 % D != 0)
                return 0;
            if(D2 % D)
                return 0;
            return 1;
        };

        if(!check(p[0], q[0]))
            return cout << "No" << '\n', void();
        if(!check(p[1], q[1]))
            return cout << "No" << '\n', void();
        if(!check(p[2], q[2]))
            return cout << "No" << '\n', void();
        
        static vec a[3], b[3];
        a[0] = (p[0] - p[1]).rev();
        a[1] = (p[0] - p[2]).rev();
        a[2] = (p[1] - p[2]).rev();
        b[0] = (q[0] - q[1]).rev();
        b[1] = (q[0] - q[2]).rev();
        b[2] = (q[1] - q[2]).rev();
        sort(a, a + 3), sort(b, b + 3);
        // cout << a[0].x << ' ' << a[0].y << '\n';
        if(a[0] != b[0])
            return cout << "No" << '\n', void();
        if(a[1] != b[1])
            return cout << "No" << '\n', void();
        if(a[2] != b[2])
            return cout << "No" << '\n', void();

        cout << "Yes" << '\n';
    }

	int main(){

        // vec dlt0 = {1, 1}, dlt1 = {2, 1};
        // auto check = [&](node s, node t) -> bool {
        //     //以dlt0作为x轴，dlt1zuoweiy轴,s为原点
        //     t.x -= s.x, t.y -= s.y;

        //     //先求个交点
        //     /*
        //     dlt0.x*k=t.x+dlt1.x*l
        //     dlt0.y*k=t.y+dlt1.y*l

        //     (dlt0.x-dlt0.y)*k=t.x-t.y+(dlt1.x-dlt1.y)*l
        //     */
            
        //     vec x = dlt0, y = dlt1;

        //     int D = x.x * y.y - x.y * y.x;
        //     int D1 = t.x * y.y - x.y * t.y;
        //     int D2 = x.x * t.y - y.x * t.x;
        //     if(D1 % D != 0) return 0;
        //     if(D2 % D) return 0;
        //     return 1;
        // };

        // cout << check({0, 0}, {3, 4}) << '\n';

        int T;
        cin >> T;
        while(T--)
            solve();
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