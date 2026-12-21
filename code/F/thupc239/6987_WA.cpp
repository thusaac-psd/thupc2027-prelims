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
int a[200005];
map<PII,set<int> >mp;
struct Node{int d,a,b,c;};
vector<Node>ans;
signed main(){
	int t=read(0);
	while(t--){
		bool fl=1;mp.clear(),ans.clear();
		int n=read(0),sum=0;
		for(int i=1;i<=n;++i)a[i]=read(0),sum+=a[i];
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
			}
			mp[{cnt2,cnt3}].insert(i);
		}
		while(1){
			auto it=*mp.rbegin();
//			printf("debug %lld %lld\n",it.first.first,it.first.second);
			if(it.second.size()==1){
				if(it.first.first+it.first.second!=0)fl=0;
				break;
			}
			else if(it.second.size()!=3&&it.first.first){
				PII key=it.first,nk=key;nk.first-=1;
				while(mp[key].size()!=0&&mp[key].size()!=3){
					mp[nk].insert(*mp[key].begin());
					Node op={2,0,0,0};
					op.a=*mp[key].begin(),mp[key].erase(mp[key].begin());
					op.b=*mp[key].begin(),mp[key].erase(mp[key].begin());
					ans.push_back(op);
				}
				if(mp[key].empty())mp.erase(key);
			}
			else if(it.second.size()%3==0){
				mp.erase(it.first);
				PII nk=it.first;nk.second-=1;
				while(!it.second.empty()){
					mp[nk].insert(*it.second.begin());
					Node op={3,0,0,0};
					op.a=*it.second.begin(),it.second.erase(it.second.begin());
					op.b=*it.second.begin(),it.second.erase(it.second.begin());
					op.c=*it.second.begin(),it.second.erase(it.second.begin());
					ans.push_back(op);
				}
			}else{
				fl=0;
				break;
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
