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
		Node G=(p[1]+p[2]+p[3])/3;
		fo(i,1,3) vp[i]=p[i]-G;
		Node Gpie=(q[1]+q[2]+q[3])/3;
		fo(i,1,3) vq[i]=q[i]-Gpie;
		bool pos=0,neg=0,no=0;
		int per[4];
		m1(per,0);
		fo(i,1,3)
		{
			bool flg=0;
			fo(j,1,3) if(vp[j]==vq[i]){flg=1;per[i]=j,pos=1;break;}
			fo(j,1,3) if(vp[j]+vq[i]==Node(0,0)){flg=1;per[i]=j,neg=1;break;}
			if(!flg){no=1;break;}
		}
		if(no||(pos&&neg)) return void(puts("No"));
		int sum=0;
		if(per[1]>per[2]) sum++;
		if(per[1]>per[3]) sum++;
		if(per[2]>per[3]) sum++;
		if(sum%2==0&&neg) return void(puts("No"));
		if(sum%2==1&&pos) return void(puts("No"));
		Node dif=Gpie-G;
		Node x=vp[1],y=vp[2];
		int c=dif.x,f=dif.y;
		int a=x.x,b=y.x,d=x.y,e=y.y;
		if(can(a*f-c*d,a*e-b*d)&&can(c*e-b*f,a*e-b*d))
		{
			if(a*e-b*d==0) puts("Yes");
			else
			{
				int Y=(a*f-c*d)/(a*e-b*d),X=(c*e-b*f)/(a*e-b*d);
				if(per[1]==1&&per[2]==2&&per[3]==3&&(X%2&&Y%2)) puts("No");
				else puts("Yes");
			}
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
