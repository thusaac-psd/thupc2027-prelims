#include <bits/stdc++.h>
using ll = long long;
// #define N 1000010

using namespace std;
const ll mod = 998244353;


vector<vector<ll>> Ans;
ll gcd(ll a,ll b){
	return b?gcd(b,a%b):a;
}

array<ll,2> calc(ll w){
	ll x=0,y=0;
	while(w%2==0) {
		w/=2;
		x++;
	}
	while(w%3==0) {
		w/=3;
		y++;
	}
	if(w>1) return {-1,-1};
	return {x,y};
}

ll f[62][42],up[62][42],ri[62][42],g[62][42];
vector <ll> b[62][42];
// const ll n=60,m=40;



void solve(){

	ll K;
	cin>>K;
	vector <ll> a(K);
	for(ll &v:a) cin>>v;

	ll G=0;
	for(ll &v:a) G=gcd(G,v);

	for(ll &v:a) v/=G;

	ll sum=0;
	for(ll &v:a) sum+=v;

	// ll mn=1e18;
	// for(ll &v:a) mn=min(mn,v);

	// if(sum%mn!=0){
	// 	cout<<"No\n";
	// 	return ;
	// }
	// for(ll &v:a) if(v&mn!=0){
	// 	cout<<"No\n";
	// 	return ;
	// } 

	// sum/=mn;
	// for(ll &v:a) v/=mn;



	auto [X,Y] = calc(sum);	
	ll X_ = X;
	ll Y_ = Y;

	if(X==-1) {
		cout<<"No\n";
		return ;
	}

	for(ll i=0;i<=X;i++) for(ll j=0;j<=Y;j++) {
		f[i][j]=g[i][j]=0;
		up[i][j]=ri[i][j]=0;
		vector<ll>().swap(b[i][j]);
	}
	vector<vector<ll>>().swap(Ans);

	ll id=1;
	for(ll &v:a) {
		auto [i,j] = calc(v);
		if(i==-1 || i>X || j>Y){
			cout<<"No\n";
			return ;
		}
		f[i][j] ++;
		b[i][j].push_back(id);
		id++;
	}

	g[X][Y] = 1;
	while(X>0 || Y>0) {
		// out();

		// cout<<X<<" "<<Y<<" : \n";
		// for(ll j=Y;j>=0;j--){
		// 	for(ll i=0;i<=X;i++) cout<<f[i][j]<<" ";
		// 	cout<<endl;
		// }
		// cout<<"--------\n";
		// for(ll j=Y;j>=0;j--){
		// 	for(ll i=0;i<=X;i++) cout<<g[i][j]<<" ";
		// 	cout<<endl;
		// }
		// cout<<"--------\n";

		{
			ll J=-1;
			for(ll j=0;j<=Y;j++)if(f[X][j]) {J=j;break;}

			if(J==-1) {
				if(X>0) {
					for(ll j=0;j<=Y;j++) if(g[X][j]) {
						g[X-1][j] += g[X][j]*2;
						ri[X-1][j] += g[X][j];
						g[X][j]=0;
					}
					X--;
					continue;
				}
			}
			else {
				ll k=J;
				while(!g[X][k] && k<=Y) k++;
				if(k>Y) {
					cout<<"No\n";
					return ;
				}
				// g[X][k] have 1 , then trans down to f[X][J]
				for(ll t=k;t>J;t--) {
					g[X][t]--;
					g[X][t-1] += 3;
					up[X][t-1] ++;
				}
				g[X][J]--;
				f[X][J]--;
				continue;
			}
		}
		{
			ll I=-1;
			for(ll i=0;i<=X;i++) if(f[i][Y]) {
				I=i;
				break;
			}
			if(I==-1) {
				if(Y>0) {
					for(ll i=0;i<=X;i++) if(g[i][Y]) {
						g[i][Y-1] += g[i][Y]*3;
						up[i][Y-1] += g[i][Y];
						g[i][Y] = 0;
					}
					Y--;
					continue;
				}
			}
			else {
				ll k=I;
				while(!g[k][Y] && k<=X) k++;
				if(k>X) {
					cout<<"No\n";
					return ;
				}
				for(ll t=k;t>I;t--) {
					g[t][Y]--;
					g[t-1][Y] += 2;
					ri[t-1][Y] ++;
				}
				g[I][Y]--;
				f[I][Y]--;
				continue;
			}
		}

	}

	// when X==0 && Y==0 , end.

	// now construct the way.

	X = X_;
	Y = Y_;

	for(ll i=0;i<=X;i++) for(ll j=0;j<=Y;j++) {
		auto &B = b[i][j];
		while(up[i][j]--) {
			// take 3
			assert(B.size()>=3);
			ll x,y,z;
			x=B.back();B.pop_back();
			y=B.back();B.pop_back();
			z=B.back();B.pop_back();
			Ans.push_back({x,y,z});
			b[i][j+1].push_back(min(min(x,y),z));
		}
		while(ri[i][j]--) {
			// take 2
			assert(B.size()>=2);
			ll x,y;
			x=B.back();B.pop_back();
			y=B.back();B.pop_back();
			Ans.push_back({x,y});
			b[i+1][j].push_back(min(x,y));
		}
	}



	cout<<"Yes\n";
	cout<<Ans.size()<<"\n";
	for(auto &b:Ans) {
		cout<<b.size()<<" ";
		for(ll &v:b) cout<<v<<" ";
		cout<<"\n";
	}


}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int T=1;
	cin>>T;
	while(T--) solve();


	return 0;
}
/*

1
36
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5

8
1 1 1 2 2 2 3 6

2
8
1 1 1 2 2 2 3 6
8
5 5 5 10 10 10 15 30
36
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5
5 5 5 5 5 5


*/