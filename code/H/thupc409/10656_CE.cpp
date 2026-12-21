#include<bits/stdc++.h>
define int long long
using namespace std;
const int MAXN=2e6+5;
int t,n,head[MAXN],tot;
long long a[MAXN],tmp[MAXN],ans;
struct Node{
	int v,nex;
} e[MAXN<<1];
void add_edge(int u,int v){
	e[++tot].nex=head[u];
	head[u]=tot;
	e[tot].v=v;
}
void dfs(int x,int fa){
	priority_queue<long long> maxx;
	priority_queue<long long,vector<long long>,greater<long long> > minn;
	for(int i=head[x];i;i=e[i].nex){
		int y=e[i].v;
		if(y==fa)  continue;
		dfs(y,x);
		maxx.push(a[y]);
		minn.push(a[y]);
	}
	long long res1=0,res2=0,res=(long long)1e18+5;
	bool flag=maxx.size()>1&&minn.size()>1;
	if(flag);
	else{
		for(int i=1;i<=2;i++){
			if(!maxx.empty())  maxx.pop();
			if(!minn.empty())  minn.pop();
		}
	}
	if(!maxx.empty())  res1=maxx.top();
	if(!minn.empty())  res2=minn.top();
	if(res2<0)  res=min(res,-res2);
	if(res1-a[x]>0)  res=min(res,res1-a[x]);
	if(res2<0&&res1-a[x]>0)  res=max(res2,res1-a[x]);
	if(res<1e18){
		if(a[x]<0&&a[x]+res>0);
		else{
			ans+=res;
			a[x]+=res;
			tmp[x]=res; 
		}
	}
	while(!maxx.empty())  maxx.pop();
	while(!minn.empty())  minn.pop();
}
void getans(int x,int fa,long long now){
//	cout<<x<<' '<<a[x]<<' '<<now<<'\n';
	if(a[x]<0){
		a[x]+=tmp[fa];
		if(a[x]<0)  ans-=a[x];
		now=0; 
	}
	else{
		if(a[x]<now)  now=a[x];
		else{
			ans+=a[x]-now;
			now=a[x];
		}
	}
	for(int i=head[x];i;i=e[i].nex){
		int y=e[i].v;
		if(y==fa)  continue;
		getans(y,x,now);
	}
}
signed main(){#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=2e6+5;
int t,n,head[MAXN],tot;
long long a[MAXN],tmp[MAXN],ans;
struct Node{
	int v,nex;
} e[MAXN<<1];
void add_edge(int u,int v){
	e[++tot].nex=head[u];
	head[u]=tot;
	e[tot].v=v;
}
void dfs(int x,int fa){
	priority_queue<long long> maxx;
	priority_queue<long long,vector<long long>,greater<long long> > minn;
	for(int i=head[x];i;i=e[i].nex){
		int y=e[i].v;
		if(y==fa)  continue;
		dfs(y,x);
		maxx.push(a[y]);
		minn.push(a[y]);
	}
	long long res1=0,res2=0,res=(long long)1e18+5;
	bool flag=maxx.size()>1&&minn.size()>1;
	if(flag);
	else{
		for(int i=1;i<=2;i++){
			if(!maxx.empty())  maxx.pop();
			if(!minn.empty())  minn.pop();
		}
	}
	if(!maxx.empty())  res1=maxx.top();
	if(!minn.empty())  res2=minn.top();
	if(res2<0)  res=min(res,-res2);
	if(res1-a[x]>0)  res=min(res,res1-a[x]);
	if(res2<0&&res1-a[x]>0)  res=max(res2,res1-a[x]);
	if(res<1e18){
		if(a[x]<0&&a[x]+res>0);
		else{
			ans+=res;
			a[x]+=res;
			tmp[x]=res; 
		}
	}
	while(!maxx.empty())  maxx.pop();
	while(!minn.empty())  minn.pop();
}
void getans(int x,int fa,long long now){
//	cout<<x<<' '<<a[x]<<' '<<now<<'\n';
	if(a[x]<0){
		a[x]+=tmp[fa];
		if(a[x]<0)  ans-=a[x];
		now=0; 
	}
	else{
		if(a[x]<now)  now=a[x];
		else{
			ans+=a[x]-now;
			now=a[x];
		}
	}
	for(int i=head[x];i;i=e[i].nex){
		int y=e[i].v;
		if(y==fa)  continue;
		getans(y,x,now);
	}
}
signed main(){
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			head[i]=0;
			tmp[i]=0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add_edge(u,v);
			add_edge(v,u);
		}
		dfs(1,1);
		getans(1,1,0);
//		cout<<"ans:"<<ans<<'\n'; 
		cout<<ans<<'\n';
		ans=0;tot=0;
	}
}
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			head[i]=0;
			tmp[i]=0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add_edge(u,v);
			add_edge(v,u);
		}
		dfs(1,1);
		getans(1,1,0);
//		cout<<"ans:"<<ans<<'\n'; 
		cout<<ans<<'\n';
		ans=0;tot=0;
	}
}