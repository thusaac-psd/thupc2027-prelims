#include<ctime>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<vector>
#include<map>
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
	const int N = 1e6, inf = 0x7fffffff >> 1;

    int n;
    int a[N + 10];
    int b[100][100], c[100][100];
    int fnn[100][100];

    struct node{
        int x, y, z;
    };
    vector<node> ans;

    vector<int> id[N + 10];
    map<int, int> hash;
    int cntid;

    inline void solve(){
        cin >> n, ans.clear();
        int sum = 0;
        cntid = 0, hash.clear();
        for(int i = 1; i <= n; i++){
            cin >> a[i], sum += a[i];
            if(hash.find(a[i]) == hash.end())
                hash[a[i]] = ++cntid;
            id[hash[a[i]]].push_back(i);
        }
        
        fnn[0][0] = sum;
        for(int i = 0; i <= 60; i++){
            for(int j = 0; j <= 40; j++){
                if(i)
                    fnn[i][j] = fnn[i - 1][j] / 2;
                else if(j)
                    fnn[i][j] = fnn[i][j - 1] / 3;
            }
        }
        
        for(int i = 1; i <= n; i++){
            if(sum % a[i])
                return cout << "No" << '\n', void();
            int x = sum / a[i];
            int u = 0, v = 0;
            while((x & 1) == 0)
                u++, x >>= 1;
            while(x % 3 == 0)
                v++, x /= 3;
            b[u][v]++;
            if(x != 1)
                return cout << "No" << '\n', void();
        }

        /*
        b[i][j]-2,b[i-1][j]+1,往下走
        b[i][j]-3,b[i][j-1]+1,往左走
        */

        for(int i = 0; i <= 60; i++)
            for(int j = 0; j <= 40; j++)
                c[i][j] = 0;
        c[0][0] = 1;

        for(int j = 0; j <= 40; j++){
            vector<node> ly;
            for(int i = 60; i >= 0; i--){
                c[i][j] -= b[i][j], b[i][j] = 0;
                if(c[i][j] < 0){
                    if(!i)
                        return cout << "No" << '\n', void();
                    int val = (-c[i][j] + 1) >> 1;
                    c[i][j] += val * 2, c[i - 1][j] -= val;
                    if(val)
                        ly.push_back({fnn[i][j], 2, val});
                }
            }
            reverse(ly.begin(), ly.end());
            for(node i : ly)
                ans.push_back(i);
            for(int i = 0; i <= 60; i++){
                if(c[i][j]){
                    ans.push_back({fnn[i][j + 1], 3, c[i][j]});
                    c[i][j + 1] += c[i][j] * 3, c[i][j] = 0;
                }
            }
            // __int128 dlt = 0;
            // for(int i = 60; i >= 0; i--)
            //     dlt += (__int128(1) << (60 - i)) * (c[i][j] - b[i][j]);
            // if(dlt < 0)
            //     return cout << "No" << '\n', void();
            
            // for(int i = 0; i <= 60; i++){
            //     if(c[i][j] < b[i][j])
            //         return cout << "No" << '\n', void();
            //     c[i][j] -= b[i][j], b[i][j] = 0;

            //     int val = min(dlt >> (60 - i), __int128(c[i][j]));
            //     dlt -= (__int128)val << (60 - i);
            //     c[i][j] -= val, c[i][j + 1] += val * 3;
            //     if(val > 0)
            //         ans.push_back({fnn[i][j + 1], 3, val});
                
            //     if(c[i][j] > 0)
            //         ans.push_back({fnn[i + 1][j], 2, c[i][j]});
            //     c[i + 1][j] += c[i][j] * 2, c[i][j] = 0;
            // }
        }

        for(int i = 0; i <= 60; i++)
            for(int j = 0; j <= 40; j++)
                if(b[i][j])
                    return cout << "No" << '\n', void();
    
        cout << "Yes" << '\n';
        reverse(ans.begin(), ans.end());
        int all = 0;
        for(node i : ans)
            all += i.z;
        cout << all << '\n';
        for(node i : ans){
            if(!i.z)
                continue;
            if(hash.find(i.x) == hash.end())
                hash[i.x] = ++cntid;
            int x = hash[i.x];
            if(i.y == 2){
                for(int j = 1; j <= i.z; j++){
                    int v = id[x].back();
                    id[x].pop_back();
                    int u = id[x].back();
                    id[x].pop_back();
                    if(u > v)
                        swap(u, v);
                    cout << 2 << ' ' << u << ' ' << v << '\n';
                    if(hash.find(i.x * 2) == hash.end())
                        hash[i.x * 2] = ++cntid;
                    id[hash[i.x * 2]].push_back(u);
                }
            }
            else{
                for(int j = 1; j <= i.z; j++){
                    int w = id[x].back();
                    id[x].pop_back();
                    int v = id[x].back();
                    id[x].pop_back();
                    int u = id[x].back();
                    id[x].pop_back();
                    if(u > v)
                        swap(u, v);
                    if(v > w)
                        swap(v, w);
                    if(u > v)
                        swap(u, v);
                    if(v > w)
                        swap(v, w);
                    cout << 3 << ' ' << u << ' ' << v << ' ' << w << '\n';
                    if(hash.find(i.x * 3) == hash.end())
                        hash[i.x * 3] = ++cntid;
                    id[hash[i.x * 3]].push_back(u);
                }
            }
        }
    }

	int main(){
        int T;
        cin >> T;
        while(T--){
            solve();
            for(int i = 0; i <= 90; i++)
                for(int j = 0; j <= 90; j++)
                    b[i][j] = c[i][j] = 0;
            for(int i = 0; i <= cntid; i++)
                id[i].clear();
        }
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