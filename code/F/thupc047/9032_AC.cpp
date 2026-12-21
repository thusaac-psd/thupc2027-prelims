#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int N=1e6+5;
int T,n,a[N],c[N][2],sum;
vector<int>v[75][75];int cnt[75][75];
struct opt{int op,x,y,z;};vector<opt>op;
inline void work2(int sc2,int sc3){opt c;c.op=2;
//	cerr<<2<<' '<<v[sc2-1][sc3].size()<<'\n';
	if(!v[sc2-1][sc3].empty())c.x=v[sc2-1][sc3].back(),v[sc2-1][sc3].pop_back();
	if(!v[sc2-1][sc3].empty())c.y=v[sc2-1][sc3].back(),v[sc2-1][sc3].pop_back();
	if(c.x>c.y)swap(c.x,c.y);
	op.emplace_back(c),v[sc2][sc3].emplace_back(c.x);
//	cerr<<2<<' '<<c.x<<' '<<c.y<<'\n';
}inline void work3(int sc2,int sc3){opt c;c.op=3;
//	cerr<<3<<' '<<v[sc2][sc3-1].size()<<'\n';
	if(!v[sc2][sc3-1].empty())c.x=v[sc2][sc3-1].back(),v[sc2][sc3-1].pop_back();
	if(!v[sc2][sc3-1].empty())c.y=v[sc2][sc3-1].back(),v[sc2][sc3-1].pop_back();
	if(!v[sc2][sc3-1].empty())c.z=v[sc2][sc3-1].back(),v[sc2][sc3-1].pop_back();
	if(c.x>c.y)swap(c.x,c.y);if(c.y>c.z)swap(c.y,c.z);if(c.x>c.y)swap(c.x,c.y);
	op.emplace_back(c),v[sc2][sc3].emplace_back(c.x);
}bool f;
inline void work(int sc2,int sc3){
//	cerr<<sc2<<' '<<sc3<<' '<<f<<'\n';
//	cerr<<1<<":"<<cnt[0][0]<<','<<v[0][0].size()<<"-----";
//	cerr<<2<<":"<<cnt[1][0]<<','<<v[1][0].size()<<"-----";
//	cerr<<3<<":"<<cnt[0][1]<<','<<v[0][1].size()<<"-----";
//	cerr<<6<<":"<<cnt[1][1]<<','<<v[1][1].size()<<"\n";
	if((!f)||(int)v[sc2][sc3].size()>=cnt[sc2][sc3])return;
	int ff=0;
	for(int i=sc2-1;i>=0;--i)if(!v[i][sc3].empty()){ff+=2;break;}
	for(int i=sc3-1;i>=0;--i)if(!v[sc2][i].empty()){ff+=3;break;}
//	cerr<<ff<<'\n';
	if(ff!=2&&sc3!=0){++cnt[sc2][sc3-1],work(sc2,sc3-1);++cnt[sc2][sc3-1],work(sc2,sc3-1);
	++cnt[sc2][sc3-1],work(sc2,sc3-1);cnt[sc2][sc3-1]-=3,work3(sc2,sc3);}
	else if(ff!=3&&sc2!=0){++cnt[sc2-1][sc3],work(sc2-1,sc3);
	++cnt[sc2-1][sc3],work(sc2-1,sc3);cnt[sc2-1][sc3]-=2,work2(sc2,sc3);}
	else return f=false,void();
}
inline void solve()
{
	cin>>n;int w=0;sum=0;op.clear();f=true;
	for(int i=1;i<=n;++i)cin>>a[i],w=__gcd(w,a[i]);
	for(int i=1;i<=n;++i){
		a[i]/=w;sum+=a[i];c[i][1]=0;
		while(a[i]%3==0)++c[i][1],a[i]/=3;
		c[i][0]=__lg(a[i]);
		if((1ll<<c[i][0])!=a[i])return cout<<"No\n",void();
	}int sc[2]={0,0};
	while(sum%3==0)++sc[1],sum/=3;
	sc[0]=__lg(sum);
	if((1ll<<sc[0])!=sum)return cout<<"No\n",void();
	for(int i=1;i<=n;++i)if(c[i][0]>sc[0]||c[i][1]>sc[1])return cout<<"No\n",void();
	for(int i=1;i<=n;++i)v[c[i][0]][c[i][1]].emplace_back(i);
	++cnt[sc[0]][sc[1]],work(sc[0],sc[1]);
	if(!f)cout<<"No\n";
	else{
		cout<<"Yes\n";
		cout<<op.size()<<'\n';
		for(auto it:op)(it.op==2)?(cout<<2<<' '<<it.x<<' '<<it.y<<'\n'):(cout<<3<<' '<<it.x<<' '<<it.y<<' '<<it.z<<'\n');
	}
	for(int i=0;i<=sc[0];++i)for(int j=0;j<=sc[1];++j)v[i][j].clear(),cnt[i][j]=0;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>T;while(T--)solve();
	return 0;
}
/*
1
9
2 1 1 4 4 6 6 6 6

*/