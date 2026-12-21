#include<bits/stdc++.h>
#define vi vector<int>
#define io(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define pb push_back
#define int long long
#define ld long double
#define ull unsigned long long
// #define ll long long
#define LL __int128
#define vit vi::iterator
// #define faster 1
#define vvi vector<vector<int>>
#define pii pair<int,int>
#define vp vector<pii>
#define piv pair<int,vi>
#define pic pair<int,char>
#define pdi pair<double,int>
#define mst(x,y) memset(x,y,sizeof x)
#define D(x) cout<<#x<<": "<<x<<endl;
#define DE(x) cout<<#x<<": "<<x<<" ";
#define MAXSIZE 1<<21
#define pl p<<1
#define pr p<<1|1
using namespace std;
inline int ksm(int x,int a,int mod){int mul=1;while(a){if(a&1)mul=1ll*mul*x%mod;x=1ll*x*x%mod;a>>=1;}return mul;}
namespace lry{
	char Stack[50];
	char buf[MAXSIZE],*p1=buf,*p2=buf;
	char pbuf[MAXSIZE],*pp=pbuf;
	inline int gc(){
		#if faster
			return p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++;
		#else
			return getchar();
		#endif
	}
	inline void pc(const char &c){
		#if faster
			if(pp-pbuf==MAXSIZE) fwrite(pbuf,1,MAXSIZE,stdout),pp=pbuf;*pp++=c;
		#else
			putchar(c);
		#endif
	}
	inline bool blank(const char x){return !(x^32)||!(x^10)||!(x^13)||!(x^9);}
	inline void read(double &rdx){double t=0;int x=0,s=0,f=1;char c;do c=gc();while(!isdigit(c)&&c!='-'&&c!='.');if(c=='-')f=-1,c=gc();while(isdigit(c)&&c!='.')x=(c^48)+(x<<1)+(x<<3),c=gc();if(c=='.')c=gc();else{rdx=x*f;return;}while(c>='0'&&c<='9')t=t*10+(c^48),s=-~s,c=gc();while(s--)t/=10;rdx=(x+t)*f;}
	inline void read(ld &rdx){ld t=0;int x=0,s=0,f=1;char c;do c=gc();while(!isdigit(c)&&c!='-'&&c!='.');if(c=='-')f=-1,c=gc();while(isdigit(c)&&c!='.')x=(c^48)+(x<<1)+(x<<3),c=gc();if(c=='.')c=gc();else{rdx=x*f;return;}while(c>='0'&&c<='9')t=t*10+(c^48),s=-~s,c=gc();while(s--)t/=10;rdx=(x+t)*f;}
	inline void read(string &x){x="";char a=gc();for(;blank(a)&&(a^-1);a=gc());for(;!blank(a)&&(a^-1);a=gc())x+=a;}
	inline void read(char &x){char a=gc();for(;blank(a)&&(a^-1);a=gc());if(!blank(a)&&(a^-1))x=a;}
	inline void read(int &x){int ret=0,f=0;char ch=gc();while(!isdigit(ch)){if(ch=='-')f=1;ch=gc();}while(isdigit(ch)){ret=(ret<<1)+(ret<<3)+(ch^48);ch=gc();}x=(f?-ret:ret);}
	inline void read(ull &x){ull ret=0;char ch=gc();while(isdigit(ch)){ret=(ret<<1)+(ret<<3)+(ch^48);ch=gc();}x=ret;}
	inline void read(LL &x){LL ret=0,f=0;char ch=gc();while(!isdigit(ch)){if(ch=='-')f=1;ch=gc();}while(isdigit(ch)){ret=(ret<<1)+(ret<<3)+(ch^48);ch=gc();}x=(f?-ret:ret);}
	template<typename t,typename ...T> inline void read(t &x,T&...y){read(x),read(y...);}
	inline void write(int x){(x<0&&(pc('-'),1)&&(x=-x))||(x==0&&(pc('0'),1));char *top=Stack;while(x!=0)*top++=x%10^48,x/=10;while(top--!=Stack)pc(*top);}
	inline void write(LL x){(x<0&&(pc('-'),1)&&(x=-x))||(x==0&&(pc('0'),1));char *top=Stack;while(x!=0)*top++=x%10^48,x/=10;while(top--!=Stack)pc(*top);}
	inline void write(ull x){x==0&&(pc('0'),1);char *top=Stack;while(x!=0)*top++=x%10^48,x/=10;while(top--!=Stack)pc(*top);}
	inline void write(char x){pc(x);}
	inline void write(const char *x){fputs(x,stdout);}
	inline void write(const string &x){fputs(x.c_str(),stdout);}
	inline void writeln(int x){write(x),pc('\n');}
	inline void writetr(int x){write(x),pc(' ');}
	inline void writeln(char x){write(x),pc('\n');}
	inline void writetr(char x){write(x),pc(' ');}
	inline void writeln(ull x){write(x),pc('\n');}
	inline void writetr(ull x){write(x),pc(' ');}
	inline void writeln(LL x){write(x),pc('\n');}
	inline void writetr(LL x){write(x),pc(' ');}
	inline void writeln(string x){write(x),pc('\n');}
	inline void writetr(string x){write(x),pc(' ');}
	inline void write(ld x){
		#if faster
			fwrite(pbuf,1,pp-pbuf,stdout);
			pp=pbuf;
		#endif
		printf(("%."+to_string(10)+"Lf").c_str(),x);
	}
	inline void writeln(ld x){write(x);pc('\n');}
	inline void writetr(ld x){write(x);pc(' ');}
	template<typename t,typename ...T> inline void write(t x,T...y){write(x),write(y...);}
	inline void write(ld x,int len){
		#if faster
			fwrite(pbuf,1,pp-pbuf,stdout);
			pp=pbuf;
		#endif
		printf(("%."+to_string(len)+"Lf").c_str(),x);
	}
	inline void writeln(ld x,int len){write(x,len);pc('\n');}
	inline void writetr(ld x,int len){write(x,len);pc(' ');}
}
using namespace lry;
constexpr int Maxn=700/8+5,bse=1e8;
int aux[Maxn<<3];
struct bignum{
	int s[Maxn],l;
	bool neg;
	inline void clr(){l=0;memset(s,0,sizeof(s));neg=false;}bignum(){clr();}
	inline void write(){if(neg&&!(l==1&&s[1]==0))pc('-');printf("%lld",s[l]);for(int i=l-1;i;i--)printf("%08lld",s[i]);}
	inline void read(){char c=getchar();bool sign=false;while(c!='-'&&(c<'0'||c>'9'))c=getchar();if(c=='-'){sign=true;c=getchar();}int i,x=0,k=1,L=0,fl,o;for(;c>='0'&&c<='9';c=getchar()){if(!(L-1)&&!aux[L])L--;aux[++L]=c-'0';}clr();neg=sign;l=L/8+((o=L%8)>0);for(i=1;i<=o;i++)x=x*10+aux[i];if(o)s[l]=x;for(fl=!o?l+1:l,i=o+1,x=0;i<=L;i++,k++){x=x*10+aux[i];if(!(k^8))s[--fl]=x,x=k=0;}if(!l)l=1;if(l==1&&s[1]==0)neg=false;}
	inline int toint()const{int x=0;for(int i=l;i;i--)x=x*bse+s[i];return neg?-x:x;}
	inline bignum& operator=(int b){clr();if(b<0){neg=true;b=-b;}do{s[++l]=b%bse;b/=bse;}while(b>0);return *this;}
	inline bool abs_less(const bignum& b)const{if(l^b.l)return l<b.l;for(int i=l;i;i--)if(s[i]^b.s[i])return s[i]<b.s[i];return false;}
	inline bignum abs_add(const bignum& b)const{bignum c;c.clr();int x=0;int k=max(l,b.l);c.l=k;for(int i=1;i<=k;i++){x=x+(i<=l?s[i]:0)+(i<=b.l?b.s[i]:0);c.s[i]=x%bse;x/=bse;}if(x)c.s[++c.l]=x;return c;}
	inline bignum abs_sub(const bignum& b)const{bignum c,d=*this;c.clr();int x=0;for(int i=1;i<=l;i++){if((x=d.s[i])<b.s[i]){d.s[i+1]--;x+=bse;}c.s[i]=x-b.s[i];}c.l=l;for(;!c.s[c.l]&&c.l>1;c.l--);return c;}
	inline bignum operator-()const{bignum c=*this;if(!(l==1&&s[1]==0))c.neg=!neg;return c;}
	inline bignum operator+(const bignum& b)const{if(neg==b.neg){bignum c=abs_add(b);c.neg=neg;if(c.l==1&&c.s[1]==0)c.neg=false;return c;}else{if(abs_less(b)){bignum c=b.abs_sub(*this);c.neg=b.neg;if(c.l==1&&c.s[1]==0)c.neg=false;return c;}else{bignum c=abs_sub(b);c.neg=neg;if(c.l==1&&c.s[1]==0)c.neg=false;return c;}}}
	inline bignum operator-(const bignum& b)const{bignum neg_b=b;neg_b.neg=!b.neg;return *this+neg_b;}
	inline bignum operator*(const bignum& b)const{bignum c;int x;int i,j,k;c.clr();for(i=1;i<=l;i++){x=0;for(j=1;j<=b.l;j++){x=x+1LL*s[i]*b.s[j]+c.s[k=i+j-1];c.s[k]=x%bse;x/=bse;}if(x)c.s[i+b.l]=x;}c.l=l+b.l;for(;!c.s[c.l]&&c.l>1;c.l--);c.neg=neg^b.neg;if(c.l==1&&c.s[1]==0)c.neg=false;return c;}
	inline bignum operator*(const int& b)const{bignum tmp;tmp=b;return *this*tmp;}
	inline bignum operator/(const bignum& b)const{if(b.l<2)return *this/b.toint();bignum c,d;int i,j,le,r,mid,k;c.clr();d.clr();bignum abs_this=*this,abs_b=b;abs_this.neg=abs_b.neg=false;for(i=l;i;i--){for(j=++d.l;j>1;j--)d.s[j]=d.s[j-1];d.s[1]=abs_this.s[i];if(d<abs_b)continue;le=k=0;r=bse-1;while(le<=r){mid=(le+r)>>1;bignum tmp=abs_b*mid;(tmp<=d)?(le=mid+1,k=mid):(r=mid-1);}c.s[i]=k;d=d-abs_b*k;}c.l=l;for(;!c.s[c.l]&&c.l>1;c.l--);c.neg=neg^b.neg;if(c.l==1&&c.s[1]==0)c.neg=false;return c;}
	inline bignum operator%(const bignum& b)const{if(b.l<2)return *this%b.toint();bignum c;int i,j,le,r,mid,k;c.clr();bignum abs_this=*this,abs_b=b;abs_this.neg=abs_b.neg=false;for(i=l;i;i--){for(j=++c.l;j>1;j--)c.s[j]=c.s[j-1];c.s[1]=abs_this.s[i];if(c<abs_b)continue;le=k=0;r=bse-1;while(le<=r){mid=(le+r)>>1;bignum tmp=abs_b*mid;(tmp<=c)?(le=mid+1,k=mid):(r=mid-1);}c=c-abs_b*k;}for(;!c.s[c.l]&&c.l>1;c.l--);c.neg=neg;if(c.l==1&&c.s[1]==0)c.neg=false;return c;}
	inline bignum operator+(const int& b)const{bignum tmp;tmp=b;return *this+tmp;}
	inline bignum operator-(const int& b)const{bignum tmp;tmp=b;return *this-tmp;}
	inline bignum operator/(const int& b)const{bignum c;int x=0;c.clr();for(int i=l;i;i--){c.s[i]=(x*bse+s[i])/b;x=(x*bse+s[i])%b;}for(c.l=l;!c.s[c.l]&&c.l>1;c.l--);return c;}
	inline bignum operator%(const int& b)const{bignum c;int x=0;c.clr();for(int i=l;i;i--)x=(x*bse+s[i])%b;return c=x;}
	inline bignum operator+=(const bignum& b){return *this=*this+b;}
	inline bignum operator+=(int b){bignum tmp;tmp=b;return *this+=tmp;}
	inline bignum operator-=(const bignum& b){return *this=*this-b;}
	inline bignum operator-=(int b){bignum tmp;tmp=b;return *this-=tmp;}
	inline bignum operator*=(const bignum& b){return *this=*this*b;}
	inline bignum operator*=(int b){return *this=*this*(int)b;}
	inline bignum operator/=(const bignum& b){return *this=*this/b;}
	inline bignum operator/=(int b){bignum tmp;tmp=b;return *this/=tmp;}
	inline bignum operator%=(const bignum& b){return *this=*this%b;}
	inline bignum operator%=(int b){bignum tmp;tmp=b;return *this%=tmp;}
	inline bool operator<(const bignum& b)const{if(neg!=b.neg)return neg>b.neg;if(neg==false)return abs_less(b);else return b.abs_less(*this);}
	inline bool operator<=(const bignum& b)const{return !(*this>b);}
	inline bool operator>(const bignum& b)const{return b<*this;}
	inline bool operator>=(const bignum& b)const{return !(*this<b);}
	inline bool operator==(const bignum& b)const{if(neg!=b.neg)return false;if(l!=b.l)return false;for(int i=l;i;i--)if(s[i]!=b.s[i])return false;return true;}
	inline bool operator!=(const bignum& b)const{return !(*this==b);}
	inline bool operator<(int b)const{bignum tmp;tmp=b;return *this<tmp;}
	inline bool operator<=(int b)const{bignum tmp;tmp=b;return *this<=tmp;}
	inline bool operator>(int b)const{bignum tmp;tmp=b;return *this>tmp;}
	inline bool operator>=(int b)const{bignum tmp;tmp=b;return *this>=tmp;}
	inline bool operator==(int b)const{bignum tmp;tmp=b;return *this==tmp;}
	inline bool operator!=(int b)const{bignum tmp;tmp=b;return *this!=tmp;}
};
constexpr int N=700+10,M=10+10,K=100000+10,B=300,QMAX=500000+10,base=133,MAXN=100000,mod=1000000007;
constexpr int inf=0x3f3f3f3f3f3f3f3f;
constexpr int base1=233,base2=133,mod1=998244353,mod2=1000000087;
constexpr int dir[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
constexpr int into[4]={2,3,0,1};
constexpr double alpha=0.75,eps=1e-18;
int T;
string s,t;
signed main(){
	read(T);
	while(T--){
		read(s,t);
		int n=s.size(),m=t.size();
		s=" "+s; t=" "+t;
		if((n&1)!=(m&1)){
			write(0ll); continue;
		}
		static int a[N],b[N];
		for(int i=0;i<26;i++) a[i]=b[i]=0;
		for(int i=1;i<=n;i++) a[s[i]-'a']++;
		for(int i=1;i<=m;i++) b[t[i]-'a']++;
		bool flag=1;
		for(int i=0;i<26;i++){
			if((a[i]&1)!=(b[i]&1)) flag=0;
		}
		write((int)flag);
	}
	pc('\n');
	#if faster
		fwrite(pbuf,1,pp-pbuf,stdout);
		pp=pbuf;
	#endif
	return 0;
}
/*
10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a
*/