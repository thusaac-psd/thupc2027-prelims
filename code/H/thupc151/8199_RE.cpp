#include<iostream>
#include<algorithm>
using namespace std;
typedef long long ll;
int n,m,c;
const int N=1000010;
ll a[N],h[N],l[N];
int y[N],z[N*2],k[N*2],p[N],o[N];
void f(int u,int v){
	z[m]=v;
	k[m]=y[u]; 
	y[u]=m++;
}
void g(int u,ll x){
	if(x>h[u]){
		l[u]=h[u];
		h[u]=x;
	}else{
		l[u]=max(l[u],x);
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0); 
	int t;
	cin>>t;
	while(t--){
		cin>>n;
		m=c=0;
		for(int i=0;i<n;i++){
			cin>>a[i];
			h[i]=l[i]=max(0LL,a[i]);
			y[i]=p[i]=-1;
		}	
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			--u;
			--v;
			f(u,v);
			f(v,u);
		} 
		o[c++]=0;
		for(int i=0;i<c;i++){
			int u=o[i];
			for(int e=y[u];e>=0;e=k[e]){
				int v=z[e];
				if(v!=p[u]&&p[v]==-1){
					p[v]=u;
					o[c++]=v;
				}
			}
		}
		for(int i=c-1;i>=1;i--){
			int v=o[i],u=p[v];
			ll d=a[v]-a[u];
			g(u,h[v]-min(0LL,d));
			g(u,l[v]-max(0LL,d));
		}
		cout<<max(0LL,h[0]-min(0LL,a[0]))+max(0LL,l[0]-max(0LL,a[0]))<<endl;
	}
	return 0;
}