#include<bits/stdc++.h>
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
#define int __int128
using namespace std;
int get(int ans=0,int x=1){
	char ch=getchar();
	while(ch>57||ch<48){if(ch=='-')x=-1;ch=getchar();}
	while(ch>47&&ch<58){ans=(ans<<3)+(ans<<1)+ch-48;ch=getchar();}
	return ans*x;
}struct Opt{
	int d,c[3];
	Opt(int x,int y,int z,int w=0):d(x){c[0]=y,c[1]=z,c[2]=w;}
};int T;
void solve(int n){
	map<int,vector<int>>mp;
	rep(i,1,n)mp[get()].emplace_back(i);
	vector<Opt>op;
	int al=n,ok=1;
	for(auto it=mp.begin();it!=mp.end()&&ok&&al>1;++it){
		auto&v=it->second;
		int val=it->first,c=v.size();
		sort(v.begin(),v.end());
		if(!c)continue;
		if(c==1)ok=false;
		else{
			int q=c/3;q-=((c-3*q)&1);
			int p=(c-3*q)>>1,pos=0;
			rep(t,0,q-1){
				int a=v[pos++],b=v[pos++],d=v[pos++];
				op.emplace_back(3,a,b,d);
				mp[3*val].emplace_back(a),al-=2;
			}rep(t,0,p-1){
				int a=v[pos++],b=v[pos++];
				op.emplace_back(2,a,b);
				mp[2*val].emplace_back(a),al-=1;
			}
		}
	}if(al!=1)ok=false;
	if(!ok)return puts("No"),void();
	printf("Yes\n%d\n",(signed)op.size());
	for(auto&opt:op){
		printf("%d ",(signed)opt.d);
		rep(i,0,opt.d-1)printf("%lld ",(long long)opt.c[i]);
		puts("");
	}
}signed main(){
	T=get();
	rep(_,1,T)solve(get());
	return 0;
}