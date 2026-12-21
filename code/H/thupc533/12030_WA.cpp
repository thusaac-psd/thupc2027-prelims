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

bool bz[N];
LL mx[N],me[N];
set<pair<LL,int>,greater<pair<LL,int>>>stk;

LL Ans;

void Main(){

	fr(i,1,n){
		nxt[i].clear();
		bz[i]=0;
	}
	Ans=0;

	cin>>n;
	fr(i,1,n){
		cin>>a[i];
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
	
	Ans=0;
	fr(i,1,n){
		Ans+=a[i]+b[i];
		for(int j:nxt[i])if(i<j){
			Ans-=min(a[i],a[j]);
			Ans-=min(b[i],b[j]);
		}
	}

	stk.clear();
	fr(i,1,n){
		mx[i]=me[i]=0;
		for(int j:nxt[i]){
			LL d=max(a[j]-a[i],b[j]-b[i]);
			if(d>mx[i])me[i]=mx[i],mx[i]=d;
			else if(d>me[i])me[i]=d;
		}
		stk.insert({me[i],i});
	}

	while(!stk.empty()){
		auto [D,i]=*stk.begin();
		stk.erase({D,i});
		bz[i]=1;
		if(D!=0){
			Ans+=2*D;
			for(int j:nxt[i]){
				if(!bz[j]){
					LL d=max(a[i]-a[j],b[i]-b[j]);
					stk.erase({me[j],j});
					if(mx[j]==d)mx[j]=d+D;
					else if(d+D>mx[j])me[j]=mx[j],mx[j]=d+D;
					else if(d+D>me[j])me[j]=d+D;
					stk.insert({me[j],j});
				}
				Ans-=(min(a[i]+D,a[j])-min(a[i],a[j]));
				Ans-=(min(b[i]+D,b[j])-min(b[i],b[j]));
			}
			a[i]+=D;
			b[i]+=D;
		}
		// else break;
	}

	cout<<Ans<<"\n";

	return;
}

int main(){

	// freopen("H.in","r",stdin);

	ios::sync_with_stdio(false),cin.tie(nullptr);

	int Test=1;
	cin>>Test;
	while(Test--)Main();

	return 0;
}