#include<bits/stdc++.h>
using namespace std;
using namespace chrono;
#define int long long
#define rg register
#define PII pair<int,int>
void init();
//mt19937_64 rnd(steady_clock::now().time_since_epoch().count());
//int randint(int L,int R){
//	uniform_int_distribution<int>dist(L,R);
//	return dist(rnd);
//}
const int N=2e5+5,M=65;
int T,n,s,a[N],A,B,z,p[M],q[M],b[M][M],f[M][M];
vector<int>g[M][M];
struct node{
	int x,y,z;
};
vector<node> ans;
bool chk(){
	z=s;A=B=1;p[1]=q[1]=1;
	while(z%2==0){
		z/=2;
		p[A+1]=p[A]*2;
		A++;
	}
	while(z%3==0){
		z/=3;
		q[B+1]=q[B]*3;
		B++;
	}
	for(int i=1;i<=A+1;i++)
		for(int j=1;j<=B;j++){
			b[i][j]=f[i][j]=0;
			g[i][j].clear();
		}
	for(int k=1;k<=n;k++){
		if(s%a[k])
			return 0;
		int x=s/a[k];int i=A,j=B;
		while(x%2==0){
			x/=2;
			i--;
		}while(x%3==0){
			x/=3;
			j--;
		}
		if(x!=1)
			return 0;
		b[i][j]+=a[k];
		g[i][j].push_back(k);
	}
	for(int j=1;j<=B;j++)
		for(int i=A;i>=1;i--)
			b[i][j]+=b[i+1][j];
	for(int j=1;j<B;j++){
		f[1][j]=f[1][j-1]+b[1][j];
		for(int i=A;i>=2;i--){
			int w=z*p[i]*q[j+1];
			int x=max(f[i+1][j],f[i][j-1]+b[i][j]);
			f[i][j]=(x+w-1)/w*w;
			if(f[i][j]>f[1][j])
				return 0;
		}
	}
	for(int i=2;i<=A;i++)
		if(f[i][B-1]+b[i][B]>s)
			return 0;
	return 1;
}
int get(int i,int j){
	int x=g[i][j].back();
	g[i][j].pop_back();
	return x;
}
void hb(int i,int j,int d,int k){
	while(k--){
		int x=get(i,j),y=get(i,j),z=0,t=min(x,y);
		if(d==2)
			g[i+1][j].push_back(t);
		else{
			z=get(i,j);
			g[i][j+1].push_back(min(t,z));
		}
		ans.push_back({x,y,z});
	}
}
void sol(){
	ans.clear();
	for(int j=1;j<=B;j++)
		for(int i=1;i<=A;i++){
			int w=z*p[i]*q[j],x=0,y=0;
			if(i<A){
				if(j<B)
					x=f[i+1][j]-f[i+1][j-1]-b[i+1][j];
				else
					x=s-f[i+1][B-1]-b[i+1][j];
			}
			if(j<B)
				y=f[i][j]-f[i+1][j];
			if(x)
				hb(i,j,2,x/(w*2));
			if(y)
				hb(i,j,3,y/(w*3));
		}
	cout<<"Yes\n"<<ans.size()<<'\n';
	for(auto t:ans){
		if(t.z)
			cout<<3<<' '<<t.x<<' '<<t.y<<' '<<t.z<<'\n';
		else
			cout<<2<<' '<<t.x<<' '<<t.y<<'\n';	
	}
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n;s=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			s+=a[i];
		}
		if(chk())
			sol();
		else
			cout<<"No\n";
	}
	return 0;
}