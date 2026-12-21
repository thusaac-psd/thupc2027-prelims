#include<bits/stdc++.h>
#define pb push_back
#define int long long 
using namespace std;
char buf[1<<20],*ip1,*ip2;
#define gc() (ip1==ip2&&(ip2=(ip1=buf)+fread(buf,1,1<<20,stdin)),ip1==ip2?EOF:*ip1++)
inline int read(){
	int k=0,f=1;char c=gc();
	for(;!isdigit(c);c=gc()) if(c=='-') f=-1;
	for(;isdigit(c);c=gc()) k=(k<<1)+(k<<3)+(c^48);
	return k*f; 
}
mt19937 rnd(time(0));
const int N=2e5+5;
int n,a[N],d,h[70][40],v[70][40],c[70][40],t[70][40];
pair<int,int> pp[N];
struct node{
	int id,x,y;	
}p[N];
struct Op{
    int k,a,b,c;
};
multiset<int> mk; 
inline int div3(int x){
	return (x>=0?(x+2)/3:x/3);
}
void solve(){
	n=read();
	d=0;
	memset(h,0,sizeof(h));memset(v,0,sizeof(v));memset(c,0,sizeof(c));memset(t,0,sizeof(t));
	for(int i=1;i<=n;i++) a[i]=read(),d+=a[i];
	int P=0,Q=0;
	while(d%2==0) d/=2,P++;
	while(d%3==0) d/=3,Q++;
	for(int i=1;i<=n;i++){
		int t=a[i],c2=0,c3=0;
		while(t%2==0) t/=2,c2++;
		while(t%3==0) t/=3,c3++;
		if(t!=d){
			cout<<"No\n";
			return;			
		}
		p[i]={i,c2,c3};
        pp[i]={c2,c3};
		c[c2][c3]++;
	}
	c[P][Q]--;
	sort(p+1,p+n+1,[](node x,node y){
		if(x.x!=y.x) return x.x<y.x;
		if(x.y!=y.y) return x.y<y.y;
		return x.id<y.id;
	});
	for(int j=0;j<=Q;j++)
		for(int i=0;i<=P;i++){
			int r=c[i][j];
			if(i>0) r+=h[i-1][j];
			if(j>0) r+=v[i][j-1];
			if(i==P&&j==Q){
				if(r!=0){
					cout<<"No\n";
					return;
				} 
			}
			else if(i==P){
				if(r%3!=0){
					cout<<"No\n";
					return;					
				}
				v[i][j]=r/3;
			}
			else if(j==Q){
				if(r%2!=0){
					cout<<"No\n";
					return;			
				}
				h[i][j]=r/2;
			}
			else{
				h[i][j]=(2*r%3+3)%3;
				v[i][j]=(r-2*h[i][j])/3;
			}
		}
	for(int j=0;j<Q;j++)
		for(int i=P-1;i>=0;i--){
			int fh=div3((j>0?h[i][j-1]:0)-v[i][j]);
			int fv=2*t[i+1][j]-v[i+1][j];
			t[i][j]=max(fh,fv);
		}
	for(int i=0;i<=P;i++)
		for(int j=0;j<=Q;j++){
			int nh=h[i][j]+3*t[i][j];
			int nv=v[i][j]-2*t[i][j];
			if(i>0) nv+=t[i-1][j];
			if(j>0) nh-=t[i][j-1];
//			cout<<nh<<' '<<nv<<'\n';
			if(nv<0||nh<0){
				cout<<"No\n";
				return;
			}
			h[i][j]=nh,v[i][j]=nv;
		}
    vector<int> g[70][40];
	for(int k=1;k<=n;k++){
		auto [i,j]=pp[k];
        g[i][j].pb(k);
	}
	vector<Op> ans;
	for(int j=0;j<=Q;j++)
		for(int i=0;i<=P;i++){
			for(int k=0;k<h[i][j];k++){
                int x=g[i][j].back();g[i][j].pop_back();
                int y=g[i][j].back();g[i][j].pop_back();
                if(x>y) swap(x,y);
                ans.pb({2,x,y,0});
                g[i+1][j].pb(x);
            }
            for(int k=0;k<v[i][j];k++){
                int x=g[i][j].back();g[i][j].pop_back();
                int y=g[i][j].back();g[i][j].pop_back();
                int z=g[i][j].back();g[i][j].pop_back();
                if(x>y) swap(x,y);
                if(x>z) swap(x,z);
                if(y>z) swap(y,z);
                ans.pb({3,x,y,z});
                g[i][j+1].pb(x);
            }
		}
	cout<<"YES\n"<<ans.size()<<'\n';
    for(auto [k,x,y,z]:ans){
        cout<<k<<' '<<x<<' '<<y;
        if(k==3) cout<<' '<<z;
        cout<<'\n';
    }
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int T=read();
	while(T--) solve();
	return 0;
}