#include<bits/stdc++.h>
#define B7 __int128
#define pb push_back
#define point pair<int,int>
#define U6 unsigned long long
#define x first
#define y second
#define Qin ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define mpr make_pair
using namespace std;void solve();void init();
void file(string s){freopen((s+".in").c_str(),"r",stdin);freopen((s+".out").c_str(),"w",stdout);}
int main(){Qin;init();int t,M=1;M?(cin>>t,0):t=1;while(t--)solve();return 0;}
#define int long long
const int inf=1e18,N_=100050,mod=998244353,P=1e9+7,N=1e6+50,N2=5050;
void init(){}
vector<int>v[70][70];
vector<vector<int> >ans;
int A[N],a[70][70],X[N],Y[N];
map<int,pair<int,int> >mp;
int k,sum=0,n,m;
int merge(int x,int y){
	vector<int>v;
	v.pb(x);
	v.pb(y);
	ans.pb(v);
	int X=min(x,y);
	return X;
}
int merge(int x,int y,int z){
	vector<int>v;
	v.pb(x);
	v.pb(y);
	v.pb(z);
	ans.pb(v);
	int X=min(min(x,y),z);
	return X;
}
int e[80],failed=0;
void subsolve(int I){
	int need=0;
	for(int i=m;i>=0;i--){
		if(v[I][i].size()<need){
			e[i]=need;
			need-=v[I][i].size();
		}else{
			e[i]=v[I][i].size()+((v[I][i].size()-need)%2+2)%2;
			need=e[i]-v[I][i].size();
		}
		need*=3;
	}
	// for(int i=0;i<=m;i++){
		// cout<<e[i]<<" ";
	// }
	// cout<<endl;
	// for(int i=0;i<=m;i++){
		// cout<<v[I][i].size()<<" ";
	// }
	// cout<<endl;
	// cout<<need<<endl;
	if(need){
		failed=1;
		return;
	}
	// cout<<"Here"<<endl;
	for(int i=0;i<=m;i++){
		// cout<<"%"<<v[I][i].size()<<endl;
		if(i<m){
			while(v[I][i+1].size()<e[i+1]){
				int x,y,z;
				x=v[I][i].back();
				v[I][i].pop_back();
				y=v[I][i].back();
				v[I][i].pop_back();
				z=v[I][i].back();
				v[I][i].pop_back();
				x=merge(x,y,z);
				v[I][i+1].pb(x);
				// cout<<"#"<<endl;
			}
		}
		// cout<<"*"<<v[I][i].size()<<endl;
		while(v[I][i].size()){
			int x,y;
			x=v[I][i].back();
			v[I][i].pop_back();
			y=v[I][i].back();
			v[I][i].pop_back();
			x=merge(x,y);
			v[I+1][i].pb(x);
			// cout<<"("<<endl;
		}
		// cout<<"&"<<v[I][i].size()<<endl;
	}	
	// cout<<"Here"<<endl;
}
void Clr(){
	for(int i=0;i<=n;i++){
		for(int j=0;j<=m;j++){
			v[i][j].clear();
		}
	}
}
void solve(){
	cin>>k;
	failed=0;
	sum=0;
	ans.clear();
	for(int i=1;i<=k;i++){
		cin>>A[i];
		sum+=A[i];
	}
	int B=sum;
	n=m=0;
	while(B%2==0){
		B/=2;
		n++;
	}
	while(B%3==0){
		B/=3;
		m++;
	}
	a[0][0]=B;
	mp.clear();
	for(int i=1;i<=n;i++){
		a[i][0]=a[i-1][0]*2;
	}
	for(int i=0;i<=n;i++){
		for(int j=0;j<=m;j++){
			if(j)a[i][j]=a[i][j-1]*3;
			mp[a[i][j]]={i,j};
		}
	}
	for(int i=1;i<=k;i++){
		if(mp.count(A[i])){
			X[i]=mp[A[i]].x;
			Y[i]=mp[A[i]].y;
			v[X[i]][Y[i]].pb(i);
		}else{
			cout<<"No"<<endl;
			Clr();
			return;
		}
	}
	for(int i=0;i<n;i++){
		subsolve(i);
		// cout<<"!"<<i<<endl;
		if(failed){
			cout<<"No"<<endl;
			Clr();
			return;
		}
		// cout<<"!"<<i<<endl;
	}
	for(int i=0;i<m;i++){
		if(v[n][i].size()%3){
			cout<<"No"<<endl;
			Clr();
			return;
		}
		while(v[n][i].size()){
			int x,y,z;
			x=v[n][i].back();
			v[n][i].pop_back();
			y=v[n][i].back();
			v[n][i].pop_back();
			z=v[n][i].back();
			v[n][i].pop_back();
			x=merge(x,y,z);
			v[n][i+1].pb(x);
		}
	}
	cout<<"Yes"<<endl;
	cout<<ans.size()<<endl;
	for(int i=0;i<ans.size();i++){
		vector<int>&v=ans[i];
		cout<<v.size()<<" ";
		for(int i=0;i<v.size();i++){
			cout<<v[i]<<" ";
		}
		cout<<endl;
	}
			Clr();
}