#include<bits/stdc++.h>
using namespace std;
namespace gza{
	#define int long long
	#define pb push_back
	#define MT int TTT=R;while(TTT--)
	#define pc putchar
	#define R read()
	#define fo(i,a,b) for(int i=a;i<=b;i++)
	#define rep(i,a,b) for(int i=a;i>=b;i--)
	#define m1(a,b) memset(a,b,sizeof a)
	namespace IO
	{
		inline int read()
		{
		    int x=0;
		    char ch=getchar();
		    bool f=0;
		    while(!isdigit(ch)){if(ch=='-') f=1;ch=getchar();}
		    while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
		    if(f) x=-x;
		    return x;    
		}
		template<typename T> inline void write(T x)
		{
		    if(x<0) pc('-'),x=-x;
		    if(x>9) write(x/10);
		    pc(x%10+'0');
		}
	};
	namespace math
	{
		inline int gcd(int a,int b)
		{
			int az=__builtin_ctz(a),bz=__builtin_ctz(b),z=(az>bz)?bz:az,t;
		    b>>=bz;
		    while(a) a>>=az,t=a-b,b=a,az=__builtin_ctz(t<0?-t:t),a=t<0?-t:t;
		    return b<<z;
		}
		inline int qmi(int a,int b,int p)
		{
			int res=1;
			while(b)
			{
				if(b&1) res=res*a%p;
				a=a*a%p;
				b>>=1;
			}
			return res;
		}
		const int MAXN=2e6+10;
		int my_fac[MAXN],my_inv[MAXN];
		void init_binom(int mod)
		{
			my_fac[0]=1;fo(i,1,min(MAXN,mod)-1) my_fac[i]=my_fac[i-1]*i%mod;
			my_inv[min(MAXN,mod)-1]=qmi(my_fac[min(MAXN,mod)-1],mod-2,mod);rep(i,min(MAXN,mod)-2,0) my_inv[i]=my_inv[i+1]*(i+1)%mod;
		}
		int binom(int a,int b,int mod)
		{
			if(a<b||b<0) return 0; 
			return my_fac[a]*my_inv[b]%mod*my_inv[a-b]%mod;
		}
	};
	using namespace IO;
	using namespace math;
	
	struct Node{
		int x,y;
		Node(int a=0,int b=0){x=a,y=b;}
		Node operator+ (const Node& A)const
		{
			return {x+A.x,y+A.y};
		}
		Node operator- (const Node& A)const
		{
			return {x-A.x,y-A.y};
		}
		Node operator/ (const int& a)const
		{
			return {x/a,y/a};
		}
		bool operator< (const Node& A)
		{
			if(abs(x)==abs(A.x)) return abs(y)<abs(A.y);
			return abs(x)<abs(A.x);
		}
		bool operator== (const Node& A)
		{
			return x==A.x&&y==A.y;
		}
		bool operator!= (const Node& A)
		{
			return x!=A.x||y!=A.y;
		}
	}p[4],q[4],vp[4],vq[4];
	bool can(int x,int y)
	{
		if(x&&!y) return 0;
		if(!x&&!y) return 1;
		return x%y==0;
	}
	void solve()
	{
		fo(i,1,3) p[i].x=R*3,p[i].y=R*3;
		fo(i,1,3) q[i].x=R*3,q[i].y=R*3;
		vp[1]=p[2]-p[1];
		vp[2]=p[3]-p[2];
		vp[3]=p[1]-p[3];
		vq[1]=q[2]-q[1];
		vq[2]=q[3]-q[2];
		vq[3]=q[1]-q[3];
		int per[4]={0,0,0},flg=1;
		fo(i,1,3)
		{
			bool f=0;
			fo(j,1,3) if(vq[i]==vp[j]){per[i]=j,f=1;break;}
			if(!f){flg=0;break;}
		}
		if(!flg) return void(puts("No"));
		if(per[1]>per[3]) swap(per[1],per[3]),q[1]=q[2]+q[3]-q[1];
		if(per[2]>per[3]) swap(per[2],per[3]),q[3]=q[1]+q[2]-q[3];
		if(per[1]>per[2]) swap(per[1],per[2]),q[2]=q[1]+q[3]-q[2];
		if(q[1]-p[1]!=q[2]-p[2]) return void(puts("ERR"));
		if(q[1]-p[1]!=q[3]-p[3]) return void(puts("ERR"));
		Node dif=q[1]-p[1],x=p[1]-p[2]-p[2]+p[3],y=p[2]-p[1]-p[1]+p[3];
		int c=dif.x,f=dif.y;
		int a=x.x,b=y.x,d=x.y,e=y.y;
		if(can(a*f-c*d,a*e-b*d)&&can(c*e-b*f,a*e-b*d))
		{
			puts("Yes");
		}
		else puts("No");

	}
	void main(){
		MT solve();
	}
}
signed main(){
	
	gza::main();
}
