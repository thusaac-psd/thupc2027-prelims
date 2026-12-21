//https://www.cnblogs.com/skylineidolon/p/9134026.html
//https://www.cnblogs.com/skylineidolon/p/17029299.html
#include<bits/stdc++.h>
#define ll   long long
#define pb   emplace_back
#define mp   make_pair
#define orz  1000000007
#define fi   first
#define se   second
using namespace std;
int T,n,x[200005],y[200005],z[200005],m;
ll pre[65][65];
vector<int> v[200005];
ll a[200005],s[200005];
ll A[200005];
pair<pair<int,int>,int> P[200005];
int AX[200005],AY[200005];
bitset<121810005> b,c;
int fnd(ll o){
	int l=0,r=n+1;
	while(r-l>1){
		int m=(l+r)>>1;
		if(s[m]<=o)l=m;
		else r=m;
	}
	return l;
}
int sol(int i,int X,int Y){
	int k=z[i-1]+X*(y[i]+1)+Y;
	if(b[k]==1&&c[k]==1) return P[i].se;
	ll p=pre[X][Y];
	int tmp=++m;
	if(b[k]){
		int k1=fnd(s[i]-p);
		int k2=fnd(s[i]-p/2ll);
		v[tmp].pb(sol(k2,X-1,Y));
		v[tmp].pb(sol(i,X-1,Y));
	}
	else{
		int k1=fnd(s[i]-p);
		int k2=fnd(s[i]-p*2ll/3ll);
		int k3=fnd(s[i]-p/3ll);
		v[tmp].pb(sol(k2,X,Y-1));
		v[tmp].pb(sol(k3,X,Y-1));
		v[tmp].pb(sol(i,X,Y-1));
	}
	sort(v[tmp].begin(),v[tmp].end());
	return v[tmp][0];
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    pre[0][0]=1;
    for(int i=0;i<=60;++i){
    	for(int j=0;j<=60;++j){
    		pre[i+1][j]=pre[i][j]*2ll;
    		pre[i][j+1]=pre[i][j]*3ll;
    	}
    }
    cin>>T;
    while(T--){
    	cin>>n;
    	for(int i=1;i<=n;++i)cin>>A[i];
    	bool ok=1;
    	ll g=A[1];
    	for(int i=2;i<=n;++i)g=__gcd(g,A[i]);
    	for(int i=1;i<=n;++i)A[i]/=g;
    	for(int i=1;i<=n;++i){
    		ll o=A[i];
    		int x=0,y=0;
    		while(o%2==0)o/=2,++x;
    		while(o%3==0)o/=3,++y;
    		if(o>1)ok=0;
    		P[i]=mp(mp(x-y,x+y),i);
    	}
    	if(!ok){
    		cout<<"No\n";
    		continue;
    	}
    	sort(P+1,P+n+1);
    	for(int i=1;i<=n;++i)a[i]=A[P[i].se];
    	for(int i=1;i<=n;++i)s[i]=s[i-1]+a[i];
    	for(int i=1;i<=n;++i){
    		x[i]=y[i]=0;
    		while(s[i]%2==0)s[i]/=2,++x[i];
    		while(s[i]%3==0)s[i]/=3,++y[i];
    		z[i]=(x[i]+1)*(y[i]+1);
    	}
    	if(s[n]>1){
    		cout<<"No\n";
    		continue;
    	}
    	for(int i=1;i<=n;++i)s[i]=s[i-1]+a[i];
    	x[0]=x[n],y[0]=y[n],z[0]=z[n];
    	for(int i=1;i<=n;++i)z[i]=z[i-1]+z[i];
    	for(int i=0;i<=z[n];++i)b[i]=0;
    	for(int i=0;i<=z[n];++i)c[i]=0;
    	for(int i=0;i<z[0];++i)b[i]=1,c[i]=1;
    	ll o=1;
    	for(int i=0;i<=x[n];++i){
    		ll p=o;
    		for(int j=0;j<=y[n];++j){
    			int l=0;
    			int l2=0,l31=0,l32=0;
    			ll p2=p/2ll,p31=p*2ll/3ll,p32=p/3ll;
    			for(int r=1;r<=n;++r)if(x[r]>=i&&y[r]>=j){
    				while(s[l]+p<s[r])++l;
    				if(s[l]+p==s[r]){
    					int k=z[r-1]+i*(y[r]+1)+j;
    					if(l+1==r){
    						b[k]=1;
    						c[k]=1;
    						continue;
    					}
    					if(i>0){
    						while(s[l2]+p2<s[r])++l2;
    						if(s[l2]+p2==s[r]){
    							int k1=z[l2-1]+(i-1)*(y[l2]+1)+j;
    							int k2=z[r-1]+(i-1)*(y[r]+1)+j;
    							if((b[k1]|c[k1])&(b[k2]|c[k2])){
    								b[k]=1;
    								continue;
    							}
    						}
    					}
    					if(j>0){
    						while(s[l31]+p31<s[r])++l31;
    						while(s[l32]+p32<s[r])++l32;
    						if(s[l31]+p31==s[r]&&s[l32]+p32==s[r]){
    							int k1=z[l31-1]+i*(y[l31]+1)+(j-1);
    							int k2=z[l32-1]+i*(y[l32]+1)+(j-1);
    							int k3=z[r-1]+i*(y[r]+1)+(j-1);
    							if((b[k1]|c[k1])&(b[k2]|c[k2])&(b[k3]|c[k3])){
    								c[k]=1;
    								continue;
    							}
    						}
    					}
    				}
    			}
    			p*=3ll;
    		}
    		o*=2ll;
    	}
    	if(b[z[n]-1]|c[z[n]-1]){
    		cout<<"Yes\n";
    		for(int i=1;i<=m;++i)v[i].clear();
    		m=0;
    		sol(n,x[n],y[n]);
    		cout<<m<<'\n';
    		for(int i=m;i;--i){
    			cout<<(int)v[i].size();
    			for(int x:v[i])cout<<' '<<x;
    			cout<<'\n';
    		}
    	}
    	else{
    		cout<<"No\n";
    	}
    }
    return 0;
}
