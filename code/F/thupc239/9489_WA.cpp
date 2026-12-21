#include<bits/stdc++.h>
#define PII pair<int,int>
#define LDB long double
#define LL long long
#define ULL unsigned long long
#define comp complex<double>
#define int long long
//#define int __int128
//const int mod=1e9+7;
//const int mod=998244353;
const LL inf=0x3f3f3f3f,INF=0x3f3f3f3f3f3f3f3f,Inf=0x66ccff66ccff;
const double pi=acos(-1);
namespace FastIO{
	inline int read(int mod=0){
		int x=0,f=1;char ch=getchar();
		if(mod==0){while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}}
		else{while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=(x*10%mod+ch-48)%mod;ch=getchar();}}
		return x*f;}
	void _write(int x){if(!x)return;_write(x/10),putchar('0'+x%10);}
	inline void write(int x){
		if(x==0){putchar('0');return;}
		else if(x<0)putchar('-'),x=-x;
		_write(x);}
}
namespace FlushIO{
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
	char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
	inline int read(){
		int x=0,f=1;char ch=getchar();
		while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=x*10+ch-48;ch=getchar();}
		return x*f;}
	#undef getchar
}//8(:D
using namespace FastIO;
//using namespace FlushIO;
using namespace std;
int a[200005],cnt[45],lim2=65,lim3=40;
set<int>mp[70][45];
struct Node{int d,a,b,c;};
vector<Node>ans;
signed main(){
	int t=read(0);
	while(t--){
		bool fl=1;ans.clear();
		for(int i=0;i<=lim2;++i)
			for(int j=0;j<=lim3;++j)mp[i][j].clear();
		int n=read(0),sum=0,lst=0;
		for(int i=1;i<=n;++i)a[i]=read(0),sum+=a[i];
		for(int i=1;i<=n;++i){
			int tmp=a[i];
			while(tmp%2==0)tmp/=2;
			while(tmp%3==0)tmp/=3;
			if(!lst)lst=tmp;
			if(tmp!=lst){
				fl=0;
				break;
			}
		}
		if(fl){
			for(int i=1;i<=n;++i){
				if(sum%a[i]!=0){
					fl=0;
					break;
				}int val=sum/a[i];
				int cnt2=0,cnt3=0;
				while(val%2==0)val/=2,++cnt2;
				while(val%3==0)val/=3,++cnt3;
				if(val!=1){
					fl=0;
					break;
				}mp[cnt2][cnt3].insert(i);
//				printf("%lld : %lld %lld\n",i,cnt2,cnt3);
			}
			if(fl){
				for(int i=lim2;i>=1;--i){
					for(int j=0;j<=lim3;++j)cnt[j]=0;
					for(int j=0,c=0;j<=lim3;++j){
						cnt[j]=c,c=c*3;
						if(mp[i][j].empty())continue;
						if(mp[i][j].size()>1){
							if(mp[i][j].size()>c)c=(mp[i][j].size()==c+1);
							else c-=mp[i][j].size();
						}else{
							if(c==0)++c;
							else --c;
						}
					}
					for(int j=lim3;j>=0;--j){
						if(cnt[j]*3>mp[i][j].size()){
							fl=0;
							break;
						}int tmp=cnt[j];
						while(tmp--){
							mp[i][j-1].insert(*mp[i][j].begin());
							Node op={3,0,0,0};
							op.a=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							op.b=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							op.c=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							ans.push_back(op);
						}
						if(mp[i][j].size()==1){
							fl=0;
							break;
						}
						if(mp[i][j].size()&1){
							if(j==0){
								fl=0;
								break;
							}
							mp[i][j-1].insert(*mp[i][j].begin());
							Node op={3,0,0,0};
							op.a=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							op.b=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							op.c=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							ans.push_back(op);
						}
						while(!mp[i][j].empty()){
							mp[i-1][j].insert(*mp[i][j].begin());
							Node op={2,0,0,0};
							op.a=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							op.b=*mp[i][j].begin(),mp[i][j].erase(mp[i][j].begin());
							ans.push_back(op);
						}
					}
					if(!fl)break;
				}
				if(fl){
					for(int j=lim3;j>=1;--j){
						if(mp[0][j].size()%3!=0){
							fl=0;
							break;
						}
						while(!mp[0][j].empty()){
							mp[0][j-1].insert(*mp[0][j].begin());
							Node op={3,0,0,0};
							op.a=*mp[0][j].begin(),mp[0][j].erase(mp[0][j].begin());
							op.b=*mp[0][j].begin(),mp[0][j].erase(mp[0][j].begin());
							op.c=*mp[0][j].begin(),mp[0][j].erase(mp[0][j].begin());
							ans.push_back(op);
						}
					}
				}
			}
		}
		if(!fl)printf("NO\n");
		else{
			printf("YES\n");
			for(Node nd:ans){
				printf("%lld %lld %lld ",nd.d,nd.a,nd.b);
				if(nd.d==3)printf("%lld ",nd.c);
				printf("\n");
			}
		}
	} 
	return 0;
}
/*
1
8
18 18 18 18 18 18 54 162

1
8
1 1 1 1 1 1 2 4
*/