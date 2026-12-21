#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rg register
#define PII pair<int,int>
void init();
//mt19937_64 rnd(steady_clock::now().time_since_epoch().count());
//int randint(int L,int R){
//	uniform_int_distribution<int>dist(L,R);
//	return dist(rnd);
//}
const int N=2e5+5;
struct node{
	int d,p,q,r;
};
int T,n,sum,base,tot,un,mn;
int a[N],x[N],ux[N],uo[N];
int mx[N],mt[N],md[N];
int rest;

map<int,int>cnt,m2,m3;
vector<node>op;
vector<int>v;
void roll(int u,int m,int k){
	while(un>u){
		cnt[ux[un]]=uo[un];
		un--;
	}while(mn>m){
		if(mt[mn]==2)
			m2[mx[mn]]-=md[mn];
		else
			m3[mx[mn]]-=md[mn];
		mn--;
	}
	rest=k;
	return ;
}
bool dfs(int u,int need){
	if(!need)
		return 1;
	if(need>rest)
		return 0;
	if(need>tot/u)
		return 0;
	int cu=un,cm=mn,k=rest;
	int old=(cnt.count(u)?cnt[u]:0),t=min(old,need);
	ux[++un]=u,uo[un]=old,cnt[u]=old-t;rest-=t;
	int rem=need-t;
	if(need==t)
		return 1;
	if(u==1){
		roll(cu,cm,k);
		return 0;
	}
	if(!(u%2)){
		mx[++mn]=u;
		mt[mn]=2;
		md[mn]=rem;
		m2[u]+=rem;
		if(dfs(u/2,rem*2))
			return 1;
		roll(cu,cm,k);
	}if(!(u%3)){
		mx[++mn]=u;
		mt[mn]=3;
		md[mn]=rem;
		m3[u]+=rem;
		if(dfs(u/3,rem*3))
			return 1;
		roll(cu,cm,k);
	}if(!(u%2)&&!(u%3)){
		for(int i=1;i<rem;i++){
			mx[++mn]=u;mt[mn]=2;
			md[mn]=i;m2[u]+=i;
			
			mx[++mn]=u;mt[mn]=3;
			md[mn]=rem-i;m3[u]+=rem-i;
			
			if(dfs(u/2,i*2)&&dfs(u/3,(rem-i)*3))
				return 1;
			roll(cu,cm,k);
		}
		return 0;
	}
	roll(cu,cm,k);
	return 0;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n;
		bool f=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			int num=a[i];
			sum+=a[i];
			while(!(num%2))
				num/=2;
			while(!(num%3))
				num/=3;
			if(i==1)
				base=num;
			if(base!=num)
				f=1;
		}
		if(f){
			cout<<"No\n";
			continue;
		}
		cnt.clear(),m2.clear(),m3.clear();
		un=mn=tot=0;rest=n;
		for(int i=1;i<=n;i++){
			x[i]=a[i]/base;
			cnt[x[i]]++;
			tot+=x[i];
		}
		int s=tot;
		while(!(s%2))
			s/=2;
		while(!(s%3))
			s/=3;
		if(s!=1){
			cout<<"No\n";
			continue;
		}
		if(!dfs(tot,1)){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		op.clear();v.clear();
		map<int,vector<int>>mp;
		for(int i=1;i<=n;i++)
			mp[x[i]].push_back(i);
		for(auto z:m2)
			v.push_back(z.first);
		for(auto z:m3)
			v.push_back(z.first);
		sort(v.begin(),v.end());
		v.erase(unique(v.begin(),v.end()),v.end());
		for(int u:v){
			int c2=(m2.count(u)?m2[u]:0),c3=(m3.count(u)?m3[u]:0);
			if(c2){
				auto &B=mp[u/2];
				for(int i=0;i<c2;i++){
					int p=B.back();B.pop_back();
					int q=B.back();B.pop_back();
					op.push_back({2,p,q,0});
					mp[u].push_back(min(p,q));
				}
			}
			if(c3){
				auto &B=mp[u/3];
				for(int i=0;i<c3;i++){
					int p=B.back();B.pop_back();
					int q=B.back();B.pop_back();
					int r=B.back();B.pop_back();
					op.push_back({3,p,q,r});
					mp[u].push_back(min({p,q,r}));
				}
			}
		}
		cout<<op.size()<<'\n';
		for(auto v:op){
			if(v.d==2)
				cout<<v.d<<' '<<v.p<<' '<<v.q<<'\n';
			else
				cout<<v.d<<' '<<v.p<<' '<<v.q<<' '<<v.r<<'\n';
		}
	}
	return 0;
}
/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6

1 1 1 2 2 2 3 6
18
3*6-6
12-6-3 3-1 1 1 6-2 2 2

*/