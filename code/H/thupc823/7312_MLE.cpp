/*E6 88 91 E7 88 B1 E4 BD A0*/
#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <cstring>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <ctime>
#include <random>
#include <bitset>
#define int long long

using namespace std;

bool START;
const int N = 3e6 + 10;
const int M = 350;
const int mod = 1e9 + 7;
const double eps = 1e-9;
const double Pi = acos(-1.0);
typedef long long LL;
typedef unsigned long long ULL;
typedef double db;
typedef long double Ldb;
typedef pair<int, int> PII;
typedef pair<int, db> PID;

#define FastInOut
#ifdef FastInOut
class FastIO{
private: 
/*-----------------------------bottom------------------------------------*/
	bool fail_ = false;
	uint8_t buf[1 << 20], *p1 = buf, *p2 = buf;
	uint8_t obuf[1 << 20], *o1 = obuf, *o2 = obuf + (1 << 20);
	int gc(){if(p1 == p2){p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin);if(p1 == p2) return EOF;}return (unsigned char)*p1 ++;}
	void pc(char c){if(o1 == o2) flush(); *o1 ++ = c;}
	static bool blank(int ch){return ch == ' ' || (ch >= '\0' && ch <= '\x1f');}
	int skip_blank(){int ch = gc();while(blank(ch)) ch = gc();return ch;}
/*--------------------------------read-----------------------------------*/
	template <typename T> T read_integral(){
		make_unsigned_t<T> x = 0; int ch = gc();bool f = 1;
		while(!isdigit(ch)){if(ch == EOF){fail_ = true; return 0;} if(ch == '-') f = !f; ch = gc();}
		while(isdigit(ch)){x = (x << 1) + (x << 3) + ch - '0'; ch = gc();}
		return f ? T(x) : T(0 - x);
	}
	template <typename T> T read_floating(){
		T x = 0; int ch = gc();bool f = 1;
		while(!isdigit(ch) && ch != '.'){if(ch == EOF){fail_ = true; return 0;} if(ch == '-') f = !f; ch = gc();}
		while(isdigit(ch)){x = x * 10 + ch - '0'; ch = gc();}
		if(ch == '.'){T t = 0, p = 1; ch = gc(); while(isdigit(ch)){t = t * 10 + ch - '0'; p *= 10; ch = gc();} x += t / p;}
		if(ch == 'e' || ch == 'E'){
			ch = gc(); bool ef = 1;
			if(ch == '+') ch = gc();
			else if(ch == '-'){ef = 0; ch = gc();}
			long long e = 0;
			while(isdigit(ch)){e = e * 10 + ch - '0'; ch = gc();}
			if(!ef) e = -e;
			x *= (T)powl(10.0L, (long double)e);
		}
		return f ? T(x) : -T(x);
	}
	string read_string(){
		string s = "";int ch = skip_blank();
		if(ch == EOF){fail_ = true; return s;}
		while(ch != EOF && !blank(ch)){s.push_back(ch); ch = gc();}
		return s;
	}
	char read_char(){
		int ch = skip_blank();
		if(ch == EOF){fail_ = true; return 0;}
		return ch;
	}
/*--------------------------------write-----------------------------------*/
	template <typename T> void write_integral(T x){
		make_unsigned_t<T> u = x;
		if(x < 0) pc('-'), u = 0 - u;
		char s[40]; int n = 0;
		do{
			s[n ++] = '0' + u % 10; u /= 10;
		}while(u);
		while(n) pc(s[-- n]);
	}
	void pw(const char *s, size_t n){
		while(n){
			if(o1 == obuf + (1 << 20)) flush();
			size_t m = min(n, (size_t)(obuf + (1 << 20) - o1));
			memcpy(o1, s, m); o1 += m; s += m; n -= m;
		}
	}
	
	int prec = 6;
	template <typename T> void write_floating(T x, int k = 6){
		if(x != x){pw("nan", 3); return;}
		if(k < 0 || k > 19 || x > 1e18L || x < -1e18L){
			flush();
			fprintf(stdout, "%.*Lf", (signed)k, static_cast<long double>(x));
			return ;
		}
		if(signbit(x)) pc('-'), x = -x;
		unsigned long long n = 1;
		for(int i = 0 ; i < k ; i ++) n *= 10;
		unsigned long long ip = (unsigned long long)x;
		long double xl = (long double)x;
		unsigned long long fp;
		if(k <= 8){
			long double frac = (xl - (long double)ip) * (long double)n;
			fp = (unsigned long long)frac;
			long double rem = frac - (long double)fp;
			unsigned long long last = k == 0 ? ip : fp;
			if(rem > 0.5L) fp ++;
			else if(rem == 0.5L && (last & 1ULL)) fp ++;
		}else{
			fp = (unsigned long long)((xl - (long double)ip) * (long double)n + 0.5L);
		}
		if(fp >= n) ip ++, fp -= n;
		write_integral(ip);
		if(k == 0) return ;
		pc('.');
		char s[20];
		for(int i = k - 1 ; i >= 0 ; i --) s[i] = '0' + fp % 10, fp /= 10;
		pw(s, k);
	}
	void write_char(char c){
		pc(c);
	}
	void write_string(const string &s){
		pw(s.data(), s.size());
	}
	void write_cstr(const char *s){
		pw(s, strlen(s));
	}
public:
	~FastIO(){flush();}
	explicit operator bool() const{return !fail_;}
	void flush(){fwrite(obuf, 1, o1 - obuf, stdout); o1 = obuf;}
	FastIO& setprecision(int k){prec = k; return *this;}
	/*--------------------------------------------------------------*/
	template <typename T> std::enable_if_t<
		std::is_integral<T>::value && !std::is_same<T, char>::value && !std::is_same<T, bool>::value, FastIO&
	> operator >> (T &x){x = read_integral<T>(); return *this;}
	template <typename T> std::enable_if_t<
		std::is_floating_point<T>::value, FastIO&
	> operator >> (T &x){x = read_floating<T>(); return *this;}
	FastIO& operator >> (char &x){x = read_char(); return *this;}
	FastIO& operator >> (string &x){x = read_string(); return *this;}
	FastIO& operator >> (bool &x){long long t = read_integral<long long>(); x = t != 0; return *this;}
	/*--------------------------------------------------------------*/
	template <typename T> std::enable_if_t<
		std::is_integral<T>::value && !std::is_same<T, char>::value && !std::is_same<T, bool>::value, FastIO&
	> operator << (T x){write_integral(x); return *this;}
	template <typename T> std::enable_if_t<
		std::is_floating_point<T>::value, FastIO&
	> operator << (T x){write_floating(x, prec); return *this;}
	FastIO& operator << (char x){write_char(x); return *this;}
	FastIO& operator << (const string &x){write_string(x); return *this;}
	FastIO& operator << (const char *x){write_cstr(x); return *this;}
	FastIO& operator << (bool x){write_integral(static_cast<int>(x)); return *this;}
}io;
#define cin io
#define cout io
#define endl '\n'
#endif

int n;
int a[N];
vector<PII> e[N];

int s = 0;
int d[N];

void dfs(int u, int fa){
	for(auto it : e[u]){
		int j = it.first, w = it.second;
		if(j == fa) continue;
		d[j] = d[u] + w;
		dfs(j, u);
	}
}

bool END;
signed main(){

#ifndef ONLINE_JUDGE
	// freopen("data.in", "r", stdin);
	// freopen("data.out", "w", stdout);
#endif

	int T;
	cin >> T;
	
	while(T --){
		cin >> n;
		for(int i = 1 ; i <= 2 * n ; i ++){
			e[i].clear();
		}

		for(int i = 1 ; i <= n ; i ++){
			cin >> a[i];
		}

		for(int i = 1 ; i < n ; i ++){
			int x, y;
			cin >> x >> y;
			e[x].push_back({y, abs(a[x] - a[y])});
			e[y].push_back({x, abs(a[x] - a[y])});
		}

		int cnt = n;
		for(int i = 1 ; i <= n ; i ++){
			cnt ++;
			e[i].push_back({cnt, abs(a[i])});
			e[cnt].push_back({i, abs(a[i])});
			cnt ++;
			e[i].push_back({cnt, abs(a[i])});
			e[cnt].push_back({i, abs(a[i])});
		}

		s = 1;
		for(int i = 1 ; i <= cnt ; i ++){
			d[i] = 0;
		}
		dfs(s, 0);
		for(int i = 1 ; i <= cnt ; i ++){
			if(d[i] > d[s]) s = i;
		}
		for(int i = 1 ; i <= cnt ; i ++){
			d[i] = 0;
		}
		dfs(s, 0);

		int ans = 0;
		for(int i = 1 ; i <= cnt ; i ++){
			ans = max(ans, d[i]);
		}
		cout << ans / 2 << '\n';
	}

	cerr << "Time : " << (db)clock() / CLOCKS_PER_SEC << "s\n";
	cerr << "Memory : " << (db)abs(&END - &START) / 1024.0 / 1024.0 << "MB\n";
	return 0;
}