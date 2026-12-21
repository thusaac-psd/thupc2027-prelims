#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

using namespace std;

const int N=2e6+5,V=1e9;

int n;
LL a[N],b[N];
VI nxt[N];

void dfs(int i,int fa){
	int mx=0,me=0;
	for(int j:nxt[i]){
		int d=max(a[j]-a[i],b[j]-b[i]);
		if(d>mx)me=mx,mx=d;
		else if(d>me)me=d;
	}
	if(me!=0){
		a[i]+=me;
		b[i]+=me;
	}
	for(int j:nxt[i])if(j!=fa){
		dfs(j,i);
	}
	return;
}

LL Ans,sm;

void Main(){

	fr(i,1,n){
		nxt[i].clear();
	}
	Ans=0;

	cin>>n;
	fr(i,1,n){
		cin>>a[i];
		Ans+=abs(a[i]);
		b[i]=0;
		if(a[i]<0){
			b[i]=-a[i];
			a[i]=0;
		}
	}
	fr(i,1,n-1){
		int x,y;
		cin>>x>>y;
		nxt[x].pub(y);
		nxt[y].pub(x);
	}

	int id=1;
	fr(i,1,n)if(max(a[i],b[i])>max(a[id],b[id]))id=i;

	while(1){
		// dfs(id,0);
		fr(i,1,n){
			int mx=0,me=0;
			for(int j:nxt[i]){
				int d=max(a[j]-a[i],b[j]-b[i]);
				if(d>mx)me=mx,mx=d;
				else if(d>me)me=d;
			}
			if(me!=0){
				a[i]+=me;
				b[i]+=me;
			}
		}
		sm=0;
		fr(i,1,n){
			sm+=a[i]+b[i];
			for(int j:nxt[i])if(i<j){
				sm-=min(a[i],a[j]);
				sm-=min(b[i],b[j]);
			}
		}
		if(sm==Ans)break;
		Ans=sm;
	}

	cout<<Ans<<"\n";

	return;
}

int main(){

	ios::sync_with_stdio(false),cin.tie(nullptr);
	
	int Test=1;
	cin>>Test;
	while(Test--)Main();

	return 0;
}