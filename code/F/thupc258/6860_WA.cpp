//https://www.luogu.com.cn/paste/qwlwjpu1
#include<bits/stdc++.h>
#ifdef N1K_LOCAL
	bool memory_start;
#else
	//  #pragma GCC optimize(3)
	//  #pragma GCC optimize("Ofast,no-stack-protector")
	//  #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
	//  #pragma GCC optimize("Ofast")
	//  #pragma GCC optimize("inline")
	//  #pragma GCC optimize("-fgcse")
	//  #pragma GCC optimize("-fgcse-lm")
	//  #pragma GCC optimize("-fipa-sra")
	//  #pragma GCC optimize("-ftree-pre")
	//  #pragma GCC optimize("-ftree-vrp")
	//  #pragma GCC optimize("-fpeephole2")
	//  #pragma GCC optimize("-ffast-math")
	//  #pragma GCC optimize("-fsched-spec")
	//  #pragma GCC optimize("unroll-loops")
	//  #pragma GCC optimize("-falign-jumps")
	//  #pragma GCC optimize("-falign-loops")
	//  #pragma GCC optimize("-falign-labels")
	//  #pragma GCC optimize("-fdevirtualize")
	//  #pragma GCC optimize("-fcaller-saves")
	//  #pragma GCC optimize("-fcrossjumping")
	//  #pragma GCC optimize("-fthread-jumps")
	//  #pragma GCC optimize("-funroll-loops")
	//  #pragma GCC optimize("-fwhole-program")
	//  #pragma GCC optimize("-freorder-blocks")
	//  #pragma GCC optimize("-fschedule-insns")
	//  #pragma GCC optimize("inline-functions")
	//  #pragma GCC optimize("-ftree-tail-merge")
	//  #pragma GCC optimize("-fschedule-insns2")
	//  #pragma GCC optimize("-fstrict-aliasing")
	//  #pragma GCC optimize("-fstrict-overflow")
	//  #pragma GCC optimize("-falign-functions")
	//  #pragma GCC optimize("-fcse-skip-blocks")
	//  #pragma GCC optimize("-fcse-follow-jumps")
	//  #pragma GCC optimize("-fsched-interblock")
	//  #pragma GCC optimize("-fpartial-inlining")
	//  #pragma GCC optimize("no-stack-protector")
	//  #pragma GCC optimize("-freorder-functions")
	//  #pragma GCC optimize("-findirect-inlining")
	//  #pragma GCC optimize("-fhoist-adjacent-loads")
	//  #pragma GCC optimize("-frerun-cse-after-loop")
	//  #pragma GCC optimize("inline-small-functions")
	//  #pragma GCC optimize("-finline-small-functions")
	//  #pragma GCC optimize("-ftree-switch-conversion")
	//  #pragma GCC optimize("-foptimize-sibling-calls")
	//  #pragma GCC optimize("-fexpensive-optimizations")
	//  #pragma GCC optimize("-funsafe-loop-optimizations")
	//  #pragma GCC optimize("inline-functions-called-once")
	//  #pragma GCC optimize("-fdelete-null-pointer-checks")
	//  #pragma GCC optimize("-fdelete-null-pointer-checks,inline-functions-called-once,-funsafe-loop-optimizations,-fexpensive-optimizations,-foptimize-sibling-calls,-ftree-switch-conversion,-finline-small-functions,inline-small-functions,-frerun-cse-after-loop,-fhoist-adjacent-loads,-findirect-inlining,-freorder-functions,no-stack-protector,-fpartial-inlining,-fsched-interblock,-fcse-follow-jumps,-fcse-skip-blocks,-falign-functions,-fstrict-overflow,-fstrict-aliasing,-fschedule-insns2,-ftree-tail-merge,inline-functions,-fschedule-insns,-freorder-blocks,-fwhole-program,-funroll-loops,-fthread-jumps,-fcrossjumping,-fcaller-saves,-fdevirtualize,-falign-labels,-falign-loops,-falign-jumps,unroll-loops,-fsched-spec,-ffast-math,Ofast,inline,-fgcse,-fgcse-lm,-fipa-sra,-ftree-pre,-ftree-vrp,-fpeephole2",3) 
#endif
using namespace std;
typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
namespace IO{
	char buf[1 << 20], *p1 = buf, *p2 = buf;
	#define getchar() (p1 == p2 && (p2 = (p1 = buf) + \
		fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1++)
	inline ll read(){
		ll x = 0,h = 1;
		char ch = getchar();
		while(!(ch=='-'||('0'<=ch&&ch<='9'))) ch = getchar();
		if(ch=='-') h = -1;
		else x = ch-'0';
		ch = getchar();
		while('0'<=ch&&ch<='9'){
			x = x*10+ch-'0';
			ch = getchar();
		}
		return x*h;
	}
	inline ll digread(){
		char ch = getchar();
		while(!('0'<=ch&&ch<='9')) ch = getchar();
		return ch-'0';
	}
	inline char readCH(){
		char ch = getchar();
		while(!(ch=='x')) ch = getchar();
		return ch;
	}
	inline void print(ll x){
		if(x>9) print(x/10);
		putchar(x%10+'0');
	}
	inline void write(ll x){
		if(x<0) putchar('-'),x = -x;
		print(x);
	}
}
using namespace IO;
namespace Debug {
    inline void print(int x) { std::cerr << x; }
    inline void print(short x) { std::cerr << x; }
    inline void print(long x) { std::cerr << x; }
    inline void print(long long x) { std::cerr << x; }
    inline void print(unsigned x) { std::cerr << x; }
    inline void print(unsigned short x) { std::cerr << x; }
    inline void print(unsigned long x) { std::cerr << x; }
    inline void print(unsigned long long x) { std::cerr << x; }
    inline void print(float x) { std::cerr << x; }
    inline void print(double x) { std::cerr << x; }
    inline void print(long double x) { std::cerr << x; }
    inline void print(char x) { std::cerr << '\'' << x << '\''; }
    inline void print(signed char x) { std::cerr << static_cast<int>(x); }
    inline void print(unsigned char x) { std::cerr << static_cast<int>(x); }
    inline void print(bool x) { std::cerr << (x ? "true" : "false"); }
    inline void print(const char* x) { std::cerr << '"' << x << '"'; }
    inline void print(const std::string& x) { std::cerr << '"' << x << '"'; }
    template<typename T, size_t N>
    inline void print(const T (&x)[N]) {
        std::cerr << '[';
        for (size_t i = 0; i < N; ++i) {
            if (i) std::cerr << ", ";
            print(x[i]);
        }
        std::cerr << ']';
    }
    template<size_t N>
    inline void print(const char (&x)[N]) {
        std::cerr << '"' << x << '"';
    }
    template<typename T1, typename T2>
    inline void print(const std::pair<T1, T2>& x) {
        std::cerr << '(';
        print(x.first);
        std::cerr << ", ";
        print(x.second);
        std::cerr << ')';
    }
    template<typename T>
    inline auto print(const T& x) -> decltype(x.begin(), x.end(), void()) {
        std::cerr << '[';
        bool first = true;
        for (const auto& i : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(i);
        }
        std::cerr << ']';
    }
    template<typename K, typename V>
    inline void print(const std::map<K, V>& x) {
        std::cerr << '{';
        bool first = true;
        for (const auto& i : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(i.first);
            std::cerr << ": ";
            print(i.second);
        }
        std::cerr << '}';
    }

    template<typename K, typename V>
    inline void print(const std::unordered_map<K, V>& x) {
        std::cerr << '{';
        bool first = true;
        for (const auto& i : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(i.first);
            std::cerr << ": ";
            print(i.second);
        }
        std::cerr << '}';
    }
    template<typename T>
    inline void print(const std::set<T>& x) {
        std::cerr << '{';
        bool first = true;
        for (const auto& i : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(i);
        }
        std::cerr << '}';
    }

    template<typename T>
    inline void print(const std::unordered_set<T>& x) {
        std::cerr << '{';
        bool first = true;
        for (const auto& i : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(i);
        }
        std::cerr << '}';
    }
    inline void debug_out() { std::cerr << std::endl; }
    template<typename T, typename... Args>
    inline void debug_out(const T& first, const Args&... rest) {
        print(first);
        if (sizeof...(rest)) std::cerr << ", ";
        debug_out(rest...);
    }
    template<typename... Args>
    inline void debug(const Args&... args) {
        std::cerr << "DEBUG: ";
        debug_out(args...);
    }
}
using namespace Debug;
#define File(name)                     \
    freopen(#name ".in", "r", stdin);  \
    freopen(#name ".out", "w", stdout);
//#define RunTime ((double)clock()/CLOCKS_PER_SEC)
/*
*/
namespace MathLab{
	inline ll ksm(ll _x,ll _k,const ll _mod){
		ll _res = 1;
		while(_k){
			if(_k&1) _res = _res*_x%_mod;
			_x = _x*_x%_mod;
			_k>>=1;
		}
		return _res;
	}
	inline ll phi(ll _x){
		ll _res = _x;
		for(ll _i = 2; _i*_i <= _x; _i++){
			if(_x%_i==0){
				while(_x%_i==0) _x/=_i;
				_res = _res*(_i-1)/_i;
			}
		}
		if(_x>1) _res = _res*(_x-1)/_x;
		return _res;
	}
	inline ll gcd(ll _x,ll _y){
		return _y?gcd(_y,_x%_y):_x;
	}
	inline ll lcm(ll _x,ll _y){
		return _x*_y/gcd(_x,_y);
	}
	inline bool IsPrime(ll _x){
		if(_x<=1) return 0;
		for(ll _i = 2; _i*_i <= _x; _i++) if(_x%_i==0) return 0;
		return 1;
	}
	inline void AddMod(ll &_x,ll _y,const ll _mod){
		_x = (_x+_y>=_mod?_x+_y-_mod:_x+_y);
	}
	inline void MulMod(ll &_x,ll _y,const ll _mod){
		_x = _x*_y%_mod;
	}
	inline ll GetMid(ll _x){
		return (_x&1LL)?((_x>>1LL)+1LL):(_x>>1LL);
	}
	inline ll GetFac(ll _x,const ll _mod){
		return _x?GetFac(_x-1,_mod)*_x%_mod:1LL;
	}
	inline ll Inv(ll _x,const ll _mod){
		return ksm(_x,_mod-2,_mod);
	}
	inline void BuildCombination(ll *facArr,ll *invArr,ll _W,const ll _mod){
		facArr[0] = 1;for(ll i = 1; i <= _W; i++) facArr[i] = facArr[i-1]*i%_mod;
		invArr[_W] = Inv(facArr[_W],_mod);for(ll i = _W; i >= 1; i--) invArr[i-1] = invArr[i]*i%_mod;
	}
	inline void BuildInvArr(ll *invArr,ll _W,const ll _mod){
		invArr[1] = 1;for(ll i = 2; i <= _W; i++) invArr[i] = invArr[_mod%i]*(_mod-_mod/i)%_mod;
	}
	inline ll ExGcd(ll a,ll b,ll &x,ll &y){
		if(!b){
			x = 1,y = 0;
			return a;
		}
		ll d = ExGcd(b,a%b,y,x);
		y-=a/b*x;
		return d;
	}
}
using namespace MathLab;
namespace PolyStaticMod{
	const ll PolyN = 20;
    const ll PolyMod = 998244353;
    const ll PolyG = 3;
    struct Poly{
        vector<ll> a;
        inline Poly(){a.clear();}
        inline Poly(vector<ll> &_a){a = _a;}
        inline Poly(ll *_a,ll len){a.clear();a.resize(len);for(ll i = 0; i < len; i++) a[i] = _a[i]%PolyMod;}
        inline Poly(ll len){a.clear();a.resize(len);}
		inline Poly(Poly &_a,ll len){a.clear();a.resize(len);for(ll i = 0; i < len; i++) a[i] = _a.a[i];}
        inline void Clear(){a.clear();}
        inline void ReClear(ll newlen){a.clear(),a.resize(newlen);}
		inline void ClearRange(ll Poly_endpos,ll _val = 0){for(ll i = 0; i < Poly_endpos; i++) a[i] = _val;}
		inline void CopyPoly(Poly &_a,ll len){a.clear();a.resize(len);for(ll i = 0; i < len; i++) a[i] = _a.a[i];}
		inline void CopyArr(ll *_a,ll len){a.clear();a.resize(len);for(ll i = 0; i < len; i++) a[i] = _a[i];}
        inline void PolySplay(ll newlen){a.resize(newlen);}
        inline ll siz(){return a.size();}
        inline void Print(bool op = false){
            ll _n = a.size();
			if(op) printf("%lld\n",_n);
			for(ll i = 0; i < _n; i++) printf("%lld ",a[i]);
			puts("");
        }
    };
    inline Poly operator + (Poly &A,Poly &B){
        Poly C = A;C.PolySplay(max(A.siz(),B.siz()));
        for(ll i = 0; i < (ll)B.siz(); i++) C.a[i] = (C.a[i]+B.a[i])%PolyMod;
        return C;
    }
    inline Poly operator - (Poly &A,Poly &B){
        Poly C = A;C.PolySplay(max(A.siz(),B.siz()));
        for(ll i = 0; i < (ll)B.siz(); i++) C.a[i] = (C.a[i]-B.a[i])%PolyMod;
        return C;
    }
    inline Poly operator * (Poly &A,ll &B){
        Poly C = A;
        for(ll i = 0; i < (ll)C.siz(); i++) C.a[i] = C.a[i]*B%PolyMod;;
        return C;
    }
    inline Poly numCheng(Poly &A,Poly &B,ll len){
        Poly C(len);
//        puts("NumCheng:");debug(A.a);debug(B.a);
        for(ll i = 0; i < len; i++) C.a[i] = A.a[i]*B.a[i]%PolyMod;
//        debug(C.a);
        return C;
    }
//    inline Poly FFT_Multy(Poly &A,Poly &B){
//        fprintf(stderr,"Error!PolyStaticMod No FFT!\n");
//        return A;
//    }
    ll Buttle_R[PolyN],curButtleN = -1;
	inline void buildButtle(ll _n){
		ll _p = __builtin_ctz(curButtleN = _n); 
        for(ll i = 0; i < _n; i++) Buttle_R[i] = (Buttle_R[i>>1]>>1)|((i&1)<<(_p-1));
	}
    inline void NTT(Poly &A,ll typ,ll _n){
    	if(_n!=curButtleN) buildButtle(_n);
    	A.PolySplay(_n);
        for(ll i = 0; i < _n; i++) if(i<Buttle_R[i]) swap(A.a[i],A.a[Buttle_R[i]]);
        for(ll i = 1; i < _n; i<<=1){
            ll wn = ksm(PolyG,(PolyMod-1)/(i<<1),PolyMod);
            if(typ==-1) wn = Inv(wn,PolyMod);
            for(ll j = 0; j < _n; j+=(i<<1)){
                ll w = 1;
                for(ll k = 0; k < i; k++,w = w*wn%PolyMod){
                    ll x = A.a[j+k];
                    ll y = w*A.a[j+k+i]%PolyMod;
                    A.a[j+k] = (x+y)%PolyMod;
                    A.a[j+k+i] = (x-y+PolyMod)%PolyMod;
                }
            }
        }
        if(typ==-1){
            ll inv_n = Inv(_n,PolyMod);
            for(ll i = 0; i < _n; i++) A.a[i] = A.a[i]*inv_n%PolyMod;
        }
    }
    inline Poly NTT_Multy(Poly &A,Poly &B){
        Poly xA = A,xB = B;
        ll _n = A.siz(),_m = B.siz();
        _m = _n+_m;
        ll _len = 1,_p = 0;
        while(_len<_m) _p++,_len<<=1;
        _n = _len;
        NTT(xA,1,_n),NTT(xB,1,_n);
		Poly C = numCheng(xA,xB,_n);
		NTT(C,-1,_n);
		C.PolySplay(_m-1);
		return C;
    }
	inline Poly PolyInv(Poly &A){
		if(A.a.empty()||A.a[0]==0){puts("PolyInv ERRor");}
		ll _n = 1,_m = A.a.size();while(_n<_m) _n<<=1;
		A.PolySplay(_n);
		Poly preR(_n),p,q;
		preR.a[0] = Inv(A.a[0],PolyMod);
		for(ll len = 2; len <= _n; len<<=1){
			p = preR,q.CopyPoly(A,len);
			NTT(p,1,len);NTT(q,1,len);
			q = numCheng(p,q,len);NTT(q,-1,len);
			q.ClearRange(len>>1,0);
			p = preR;
			NTT(p,1,len);
			NTT(q,1,len);
			q = numCheng(p,q,len);NTT(q,-1,len);
			preR.PolySplay(len);
			for(ll i = (len>>1); i < len; i++) preR.a[i] = (preR.a[i]*2-q.a[i])%PolyMod;
		}
		for(ll i = 0; i < _n; i++) preR.a[i] = (preR.a[i]%PolyMod+PolyMod)%PolyMod;
		A.PolySplay(_m);
		preR.PolySplay(_m);
		return preR;
	}
	inline Poly DAO(Poly &A){
		Poly r = A;
		ll _n = r.a.size();
		for(ll i = 1; i < _n; i++) r.a[i-1] = r.a[i]*i%PolyMod;
		r.a[_n-1] = 0;
		return r;
	}
	inline Poly JI(Poly &A,ll *invArr){
		Poly r = A;
		ll _n = A.a.size();
		r.a.resize(_n+1);
		for(ll i = _n; i >= 1; i--) r.a[i] = r.a[i-1]*invArr[i]%PolyMod;
		r.a[0] = 0;
		return r;
	}
	inline Poly PolySqrt(Poly &A){
		ll _m = A.a.size(),_n = 1;
		while(_n<_m) _n<<=1;
		A.PolySplay(_n);
		Poly p(1),q(1);
		p.a[0] = 1;
		for(ll len = 2; len <= _n; len<<=1){
			p.PolySplay(len),q.PolySplay(len);
			for(ll i = 0; i < (len>>1); i++) q.a[i] = (p.a[i]<<1)%PolyMod;
			q = PolyInv(q);
			NTT(p,1,len);p = numCheng(p,p,len);NTT(p,-1,len);
			for(ll i = 0; i < len; i++) p.a[i] = (p.a[i]+A.a[i])%PolyMod;
			p = NTT_Multy(p,q);p.PolySplay(len);
		}
		A.PolySplay(_m);
		p.PolySplay(_m);
		return p;
	}
	const ll InvAryW = PolyN-10;
	ll InvAry[PolyN];
	inline void BuildInvAry(){
		BuildInvArr(InvAry,InvAryW,PolyMod);
	}
	inline Poly PolyLn(Poly &A){
		ll _m = A.a.size();
		Poly p = A,q = A;p = PolyInv(p),q = DAO(A);
		p = NTT_Multy(p,q);
		p.PolySplay(_m);
		p = JI(p,InvAry);
		p.PolySplay(_m);
		return p;
	}
	inline Poly PolyExp(Poly &A){
		ll _m = A.a.size(),_n = 1;
		while(_n<_m) _n<<=1;
		A.PolySplay(_n);
		Poly p(1),q(1);
		p.a[0] = 1;
		for(ll len = 2; len <= _n; len<<=1){
			q = p;
			q.PolySplay(len);q = PolyLn(q);
			for(ll i = 0; i < len; i++) q.a[i] = (A.a[i]-q.a[i])%PolyMod;
			q.a[0] = (q.a[0]+1)%PolyMod;
			p = NTT_Multy(p,q);p.PolySplay(len);
		}
		A.PolySplay(_m);
		p.PolySplay(_m);
		return p;
	}
	inline Poly PolyKsm(Poly &A,ll k){
		if(k==0){Poly X(A.siz());X.a[0] = 1;return X;}
		if(k==1) return A;
		Poly X = A;
		ll _m = X.a.size();
		X = PolyLn(X);
		for(ll i = 0; i < _m; i++) X.a[i] = X.a[i]*k%PolyMod;
		X = PolyExp(X);
		return X;
	}
	inline void CDQ_Div_NTT(Poly &F,Poly &G,ll _l,ll _r){
		if(_l==_r) return;
		ll _mid = (_l+_r)>>1;
		CDQ_Div_NTT(F,G,_l,_mid);
		Poly p(_mid-_l+1),q(_r-_l+1);
		for(ll i = _l; i <= _mid; i++) p.a[i-_l] = F.a[i];
		for(ll i = 1; i <= _r-_l; i++) q.a[i] = G.a[i];
		NTT(p,1,_r-_l+1);
		NTT(q,1,_r-_l+1);
		p = numCheng(p,q,_r-_l+1);
		NTT(p,-1,_r-_l+1);
		for(ll i = _mid+1; i <= _r; i++) F.a[i] = (F.a[i]+p.a[i-_l])%PolyMod;
		CDQ_Div_NTT(F,G,_mid+1,_r);
	}
	inline Poly DivNTT(Poly &G,ll _len){
		ll _n = 1;while(_n<_len) _n<<=1;
		Poly _f(_n),_g = G;_g.PolySplay(_n);
		_f.a[0] = 1;
		CDQ_Div_NTT(_f,_g,0,_n-1);
		_f.PolySplay(_len);
		return _f;
	}
}
using namespace PolyStaticMod;
namespace Matrix{
	const ll Matrix_maxN = 10;
	const ll Matrix_mod = 998244353;
	struct matrix{
		ll matrixN,matrixM;
		ll a[Matrix_maxN][Matrix_maxN];
		inline matrix(){matrixN = matrixM = 0;}
		inline matrix(ll _matrixN,ll _matrixM){matrixN = _matrixN,matrixM = _matrixM;for(ll i = 1; i <= matrixN; i++) for(ll j = 1; j <= matrixM; j++) a[i][j] = 0;}
		inline matrix(ll _matrixN,ll _matrixM,ll **_a){matrixN = _matrixN,matrixM = _matrixM;for(ll i = 1; i <= matrixN; i++) for(ll j = 1; j <= matrixM; j++) a[i][j] = _a[i][j];}
		inline void matrixClear(){matrixN = matrixM = 0;}
		inline void matrixResize(ll _matrixN,ll _matrixM){matrixN = _matrixN,matrixM = _matrixM;}
		inline void matrixCopy(ll _matrixN,ll _matrixM,ll **_a){matrixN = _matrixN,matrixM = _matrixM;for(ll i = 1; i <= matrixN; i++) for(ll j = 1; j <= matrixM; j++) a[i][j] = _a[i][j];}
	};
	inline matrix operator *(matrix &A,matrix &B){
		matrix C(A.matrixN,B.matrixM);
		for(ll i = 1; i <= A.matrixN; i++) for(ll j = 1; j <= B.matrixM; j++) C.a[i][j] = 0;
		for(ll i = 1; i <= A.matrixN; i++) for(ll j = 1; j <= B.matrixM; j++) for(ll k = 1; k <= A.matrixM; k++) C.a[i][j] = (C.a[i][j]+A.a[i][k]*B.a[k][j])%Matrix_mod;
		return C;
	}
	inline matrix MatrixKsm(matrix &x,ll k){
		matrix res = x,p = x;
		if(k==0){
			for(ll i = 1; i <= res.matrixN; i++) for(ll j = 1; j <= res.matrixM; j++) res.a[i][j] = (i==j?1:0);
			return res;
		}
		while(k){
			if(k&1) res = res*p;
			p = p*p;
			k>>=1;
		}
		return res;
	}
}
using namespace Matrix;
namespace G4M1{
	const ll N = 200010;
	ll n,a[N],dt;
	priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> q;
	vector<vector<ll>> res;
	pair<ll,ll> dirc[N];ll cnt = 0;
    void main(){
		n = read();
		bool flag = true;
		for(ll i = 1; i <= n; i++){
			a[i] = read();
			ll x = a[i];
			while(a[i]%2==0) a[i]/=2;
			while(a[i]%3==0) a[i]/=3;
			if(i==1) dt = a[i];
			else if(dt!=a[i]) flag = false;
			a[i] = x/dt;
			// printf("%lld ",a[i]);puts("");
		}
		if(!flag){
			puts("No");
			return;
		}
		while(!q.empty()) q.pop();
		for(ll i = 1; i <= n; i++) q.push({a[i],i});
		res.clear();
		while(q.size()!=1){
			// printf("%lld\n",(ll)q.size());
			auto [val,id] = q.top();q.pop();
			dirc[cnt = 1] = {val,id};
			while(!q.empty()&&q.top().first==dirc[1].first){
				dirc[++cnt] = q.top();q.pop();
			}
			if(cnt==1){
				puts("No");
				return;
			}
			if(cnt%3==0){
				for(ll i = 1; i <= cnt; i+=3){
					// sort(dirc+i,dirc+i+3,cmp);
					res.push_back({3,dirc[i].second,dirc[i+1].second,dirc[i+2].second});
					q.push({3*dirc[1].first,dirc[i].second});
				}
			} else if(cnt%3==1){
				res.push_back({2,dirc[1].second,dirc[2].second});q.push({2*dirc[1].first,dirc[1].second});
				res.push_back({2,dirc[3].second,dirc[4].second});q.push({2*dirc[1].first,dirc[3].second});
				for(ll i = 5; i <= cnt; i+=3){
					res.push_back({3,dirc[i].second,dirc[i+1].second,dirc[i+2].second});
					q.push({3*dirc[1].first,dirc[i].second});
				}
			} else if(cnt%3==2){
				res.push_back({2,dirc[1].second,dirc[2].second});q.push({2*dirc[1].first,dirc[1].second});
				for(ll i = 3; i <= cnt; i+=3){
					res.push_back({3,dirc[i].second,dirc[i+1].second,dirc[i+2].second});
					q.push({3*dirc[1].first,dirc[i].second});
				}
			}
		}
		printf("Yes\n%lld\n",(ll)res.size());
		for(auto u : res){
			for(auto v : u) printf("%lld ",v);
			puts("");
		} 

    }
}

#ifdef N1K_LOCAL
	bool memory_end;
#endif
int main(){
	#ifdef N1K_LOCAL 
		fprintf(stderr,"Using N1K_LOCAL\n");
	#endif
	// PolyStaticMod::BuildInvAry();
	ll T = read();
	while(T--) G4M1::main();
	#ifdef N1K_LOCAL
		fprintf(stderr,"\nEnd---\n");
		double run_time=1.0*clock()/CLOCKS_PER_SEC;
		double run_space=((&memory_end)-(&memory_start))/1048576.0;
		fprintf(stderr,"Time: %.3lfs Space:%.3lfMB\n",run_time,run_space);
	#endif
	return 0;
}
/*

*/


