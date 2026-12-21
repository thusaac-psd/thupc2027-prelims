#include <bits/stdc++.h>
#define f(c, a, b) for (register int c = a; c <= b; c++)
#define fd(c, a, b) for (register int c = b; c >= a; c--)
#define mp make_pair
#define fi first
#define se second
#define pb push_back
#define vi vector<int>
#define int long long
#define vpii vector<pi>
#define il inline
#define ri register
#define aint(a) a.begin(), a.end()
#define fr(a) freopen(a, "r", stdin)
#define fo(a) freopen(a, "w", stdout);
#define debug puts("------------------------")
#define lowbit(x) (x & -x)
#define ls(x) x << 1
#define rs(x) x << 1 | 1
#define co const

namespace DEBUG{
	const bool DeBug=true;
	int db_cnt;
	il void db() { if (DeBug) puts("--------------"); return; }
	il void db(const auto a) { if (DeBug) ++ db_cnt, std::cerr << "-- | t" << db_cnt << " : " << a << '\n'; return; }
	il void db(const auto a, const auto b) { if (DeBug) ++ db_cnt, std::cerr << "-- | t" << db_cnt << " : " << a << ", " << b << '\n'; return; }
	il void db(const auto a, const auto b, const auto c) { if (DeBug) ++ db_cnt, std::cerr << "-- | t" << db_cnt << " : " << a << ", " << b << ", " << c << '\n'; return; }
	il void db(const auto a, const auto b, const auto c, const auto d) { if (DeBug) ++ db_cnt, std::cerr << "-- | t" << db_cnt << " : " << a << ", " << b << ", " << c << ", " << d << '\n'; return; }
	il void db(const auto a, const auto b, const auto c, const auto d, const auto e) { if (DeBug) ++ db_cnt, std::cerr << "-- | t" << db_cnt << " : " << a << ", " << b << ", " << c << ", " << d << ", " << e << '\n'; return; }
	il void db(const auto *a, const auto len) { if (DeBug) { ++ db_cnt; std::cerr << "-- | t" << db_cnt << " : {"; if (!len) std::cerr << "empty";else { std::cerr << a[1]; for (int i = 2; i <= len; ++ i ) std::cerr << ", " << a[i]; } std::cerr << "}\n"; } return; }
}

namespace Functions{}

namespace FastIO{
	il int read() {ri int ans = 0;ri char c = getchar();ri bool neg = 0;while ((c < '0') | (c > '9')) neg ^= !(c ^ '-'), c = getchar();while ((c >= '0') & (c <= '9')) ans = (ans << 3) + (ans << 1) + c - 48, c = getchar();return neg ? -ans : ans;}
	il void write(ri int x) {if (x < 0)x = -x, putchar('-');if (x > 9)write(x / 10);putchar(x % 10 + '0');}
	il void writes(ri int x) {write(x);putchar(' ');}
	il void writed(ri int x) {write(x);putchar('\n');}
}

namespace Typedef{
	typedef long double lb;
	typedef long long ll;
	typedef std::set<int>::iterator IT;
}

using namespace DEBUG;
using namespace Typedef;
using namespace FastIO;

namespace Mod{
	template<int mod>
	inline unsigned int down(unsigned int x) {
		return x >= mod ? x - mod : x;
	}
	template<int mod>
	struct Modint {
		unsigned int x;
		Modint() = default;
		Modint(unsigned int x) : x(x) {}
		friend std::istream& operator>>(std::istream& in, Modint& a) {return in >> a.x;}
		friend std::ostream& operator<<(std::ostream& out, Modint a) {return out << a.x;}
		friend Modint operator+(Modint a, Modint b) {return down<mod>(a.x + b.x);}
		friend Modint operator-(Modint a, Modint b) {return down<mod>(a.x - b.x + mod);}
		friend Modint operator*(Modint a, Modint b) {return 1LL * a.x * b.x % mod;}
		friend Modint operator/(Modint a, Modint b) {return a * ~b;}
		friend Modint operator^(Modint a, int b) {Modint ans = 1; for(; b; b >>= 1, a *= a) if(b & 1) ans *= a; return ans;}
		friend Modint operator~(Modint a) {return a ^ (mod - 2);}
		friend Modint operator-(Modint a) {return down<mod>(mod - a.x);}
		friend Modint& operator+=(Modint& a, Modint b) {return a = a + b;}
		friend Modint& operator-=(Modint& a, Modint b) {return a = a - b;}
		friend Modint& operator*=(Modint& a, Modint b) {return a = a * b;}
		friend Modint& operator/=(Modint& a, Modint b) {return a = a / b;}
		friend Modint& operator^=(Modint& a, int b) {return a = a ^ b;}
		friend Modint& operator++(Modint& a) {return a += 1;}
		friend Modint& operator--(Modint& a) {return a -= 1;}
		friend bool operator==(Modint a, Modint b) {return a.x == b.x;}
		friend bool operator!=(Modint a, Modint b) {return !(a == b);}
		friend bool operator<(Modint a, Modint b) {return (a.x<b.x);}
		friend bool operator>(Modint a, Modint b) {return (a.x>b.x);}
	};
	typedef Modint<998244353> _int;
}

namespace Number{
	const int N = 1e6 + 3;
	int n, m;//**//
	const int INF=1e18,P=1000000007;
	const double eps=1e-6;
}

/*Namespace*/

using namespace Number;
using namespace Mod;
using namespace Functions;
using namespace std;
struct Node{
	int x,  y; 
	friend Node operator + (Node x , Node y){
		return {x . x + y . x , x.y + y.y}; 
	}
	friend Node operator - (Node x , Node y){
		return {x . x - y . x , x.y - y.y}; 
	}
	friend Node operator - (Node y){
		return {- y . x ,- y.y}; 
	}
	friend bool operator == (Node x , Node y){
		if(x . x == y. x && x.y==y.y) return 1;
		return 0; 
	}
}a[33] , b[33];

Node u[33] , v[44];

namespace Solution{
	inline void solve(){
		f(i , 0 , 2) cin >> a[i] . x >> a[i] . y;
		f(i , 0 , 2) cin >> b[i] . x >> b[i] . y;
		f(i, 0 , 2){
			int j = (i + 1) % 3 , k = (i + 2) % 3;
			u[i] = a[i] + a[i] - a[j] - a[k];
			v[i] = b[i] - b[j] - b[k] + b[i];
		}
		Node S = a[0] + a[1] + a[2] , T = b[0] + b[1] + b[2];
		Node D = T - S;
		//我是唐诗 
		Node P = {0 , 0};int  type=-1;
		if(v[0] == u[0] && v[1] == u[1] && v[2] == u[2]) type = 0;
		if(v[0] == u[1] && v[1] == u[2] && v[2] == u[0] )type = 1;
		if(v[0] == u[2] && v[1] == u[0] && v[2] == u[1]) type = 2;
		if(v[0] == -u[0] && v[1] == -u[2] && v[2] == -u[1]) type = 3;
		if(v[0] == -u[2] && v[1] == -u[1] && v[2] == -u[0]) type = 4;
		if(v[0] == -u[1] && v[1] == -u[0] && v[2] == -u[2]) type = 5;
		if(type == -1) 
			return puts("No") , void();
		int d = u[0] . x * u[1] . y - u[0] . y * u[1] . x;
		int A = D . x * u[1]. y - D . y * u[1] . x;
		int B = u[0] . x * D . y - u[0] . y * D . x;
		if(A % d != 0 || B % d != 0) 
			return puts("No") , void();
		int x = A/d , y = B/d;
		x = (x % 3 + 3) % 3; y = (y % 3 + 3) % 3;
		if(type == 0 && x == 0 && y == 0) return puts("Yes") , void();
		if((type == 1 ) && ((x == 1 && y == 2))) return puts("Yes") , void();
		if((type == 2 ) && (x == 2 && y == 1)) return puts("Yes") , void();
		if(type == 3 && x == 2 && y == 0) return puts("Yes") , void();
		if(type == 4 && x == 0 && y == 2) return puts("Yes") , void();
		if(type == 5 && x == 1 && y == 1) return puts("Yes") , void();
			return puts("No") , void();
		return;
	}
	inline int Solve(){

		return 0;
	}
}


signed main() {
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	int T=read();

	while(T--)
	    Solution::solve();


	//while(T--)
	//    std::cout<<Solution::Solve()<<'\n';


    return 0;
}
//[1,4] [1,2] [1,1  