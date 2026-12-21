#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
void write(int x){
	if(x<0){
		x=-x;
		putchar('-');
	}
	if(x>9){
		write(x/10);
	}
	putchar(x%10+'0');
}
const int inf=0x7fffffffffffff;
int a[2000010];
int deg[2000010];
vector<int>g[2000010];
queue<int>q;
int vis[2000010];
vector<int>cad[2000010];
vector<int>cmi[2000010];
int ans=0;
void pass(int u,int v){
	int m1=-inf,m2=-inf,sum=0,ad,mi;
	if(cad[u].size()==0) ad=mi=0;
	else if(cad[u].size()==1){
		ad=cad[u][0];
		mi=cmi[u][0];
	}
	else{
		m1=max(cad[u][0],cad[u][1]);
		m2=min(cad[u][0],cad[u][1]);
		sum+=cad[u][0]+cad[u][1];
		for(int id=2;id<cad[u].size();id++){
			int i=cad[u][id];
			if(i>=m1){
				m2=m1;
				m1=i;
			}
			sum+=i;
		}
		ans-=sum-m1;
		ad=m1-m2;
		a[u]-=m2;//calculate the sources of the sons
		//let (m2) sources pass U, m1-m2 sources get ready
//		cout<<m1<<' '<<m2<<endl;
		
		sum=0;
		m1=max(cmi[u][0],cmi[u][1]);
		m2=min(cmi[u][0],cmi[u][1]);
		sum+=cmi[u][0]+cmi[u][1];
		for(int id=2;id<cmi[u].size();id++){
			int i=cmi[u][id];
			if(i>=m1){
				m2=m1;
				m1=i;
			}
			sum+=i;
		}
		ans-=sum-m1;
		mi=m1-m2;
		a[u]+=m2;//calculate the sources of the sons
		//let (m2) sources pass U, m1-m2 sources get ready
	}
	if(ad-mi<a[u]){
		int d=a[u]-(ad-mi);
		if(d<=mi) mi-=d;//u dont need more sources
		else{
			d-=mi;
			mi=0;
			ans+=d;
//			cout<<"pass:"<<u<<' '<<v<<' '<<d<<endl;
			ad+=d;//u need more sources
		}
	}
	if(ad-mi>a[u]){
		int d=ad-mi-a[u];
		if(d<=ad) ad-=d;
		else{
			d-=ad;
			ad=0;
			ans+=d;
			mi+=d;
		}
	}
	if(v==-1) return ;
//	cout<<"push:"<<ad<<' '<<mi<<endl;
	cad[v].push_back(ad);
	cmi[v].push_back(mi);
}
void solve(){
	int n=read();
	if(n==1){
		write(abs(read()));
		putchar('\n');
		return ;
	}
	if(n==2){
		int x=read(),y=read();
		if(x*y==0) write(x+y);
		if(x*y<0) write(abs(x-y));
		if(x*y>0) write(max(abs(x),abs(y)));
		putchar('\n');
		read();read();
		return ;
	}
	for(int i=1;i<=n;i++){
		vis[i]=deg[i]=0;
		g[i].clear();
		cad[i].clear();
		cmi[i].clear();
		a[i]=read();
	}
	ans=0;
	for(int i=1;i<n;i++){
		int u,v;
		u=read();
		v=read();
		g[u].push_back(v);
		g[v].push_back(u);
		deg[u]++;
		deg[v]++;
	}
	for(int i=1;i<=n;i++){
		if(deg[i]==1){
			q.push(i);
			vis[i]=1;
		}
	}
	int cnt=0;
	while(!q.empty()&&cnt!=n-1){
		int u=q.front();
		q.pop();
		vis[u]=2;
		cnt++;
		for(int v:g[u]){
			if(vis[v]==2) continue;
			pass(u,v);
			deg[u]--;
			deg[v]--;
			if(deg[v]==1){
				vis[v]=1;
				q.push(v);
			}
		}
	}
	int u=q.front();
	q.pop();
	pass(u,-1);
	write(ans);
	putchar('\n');
}
signed main(){
	int _=read();
	while(_--){
		solve();
	}
	return 0;
}
/*
1
4
0 1 1 1
1 2
1 3
1 4
*/