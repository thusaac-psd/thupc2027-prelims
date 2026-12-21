#include<iostream>
#include<cstring>
#include<vector>
#include<stack>
#include<algorithm>
using namespace std;
typedef unsigned long long ull;
const ull inf=1e9+7;
int n,m,c[16000005],mnlen=1e9,vr2,f[16000005],vr,bh[16000005],y[150005],x[150005],lt[16000005],rt[16000005],R;
int sz[20000005],low[20000005],dfn[20000005];
bool vis[20000005];
string s[150005];
string T;
ull pws[16000005],has[16000005];
int st[150005][25],lgs[150005]; 
int head[4000005],nxt[34000005],tot[34000005],cnt;
stack<int> q;
ull qry(int l,int r){
	return has[r]-has[l-1]*pws[r-l+1];
}
void add(int u,int v){
	nxt[++cnt]=head[u];
  	head[u]=cnt;         
  	tot[cnt]=v; 
}
int LCP(int x,int y){
	int l=0,r=min(m-x+1,m-y+1),mid;
	while(l<r){
		mid=(l+r+1)>>1;
		if(qry(x,x+mid-1)==qry(y,y+mid-1)){
			l=mid;
		}
		else{
			r=mid-1;
		}
	}
	return l;
}
int cmp(int x,int y){
	int l=LCP(x,y);
	if(l==min(m-x+1,m-y+1)){
		return x>y;
	}
	return (T[x+l-1]<T[y+l-1]);
}
void dfs(int x){
	dfn[x]=low[x]=++vr2;
	vis[x]=1;
	q.push(x);
	for(int i=head[x];~i;i=nxt[i]){
		int to=tot[i];
		if(!dfn[to]){
			dfs(to);
			low[x]=min(low[x],low[to]);
		}
		else if(vis[to]){
			low[x]=min(low[x],dfn[to]);
		}
	}
	if(dfn[x]==low[x]){
		while(!q.empty()){
			int cur=q.top();
			q.pop();
			sz[x]+=(cur<=n); 
			vis[cur]=0;
			if(cur==x){
				break;
			}
		}
	}
}
int check(int x){
	for(int i=1;i<=cnt;i++){
		head[i]=tot[i]=nxt[i]=0;
	}
	for(int i=1;i<=vr;i++){
		dfn[i]=low[i]=sz[i]=vis[i]=0;
	} 
	while(!q.empty()){
		q.pop();
	}
	for(int i=1;i<=4000000;i++){
		head[i]=-1;
	}
	cnt=-1;
	vr=n;
	for(int i=1;i<=n;i++){
		st[i][0]=++vr;
		add(st[i][0],y[i]);
	}
	for(int i=1;(1<<i)<=n;i++){
		for(int j=1;j+(1<<i)-1<=n;j++){
			st[j][i]=++vr;
			add(st[j][i],st[j][i-1]);
			add(st[j][i],st[j+(1<<(i-1))][i-1]);
		}
	}
	for(int i=1;i<=m;i++){
		int cur=bh[i+f[i]]-1;
	//	cout<<cur<<" "<<i<<" "<<f[i]<<" "<<lt[i]<<" "<<rt[i]<<endl; 
		if(lt[i]<=rt[i]&&f[i]>=x&&(i>=2&&T[i-2]!='#')){
			int k=lgs[rt[i]-lt[i]+1];
			add(cur,st[lt[i]][k]);
			add(cur,st[rt[i]-(1<<k)+1][k]);
		}
	}
	for(int i=1;i<=vr;i++){
		if(!dfn[i]){
			dfs(i);
		}
	}
	for(int i=1;i<=vr;i++){
		if(sz[i]==n){
			return 1;
		}
	}
	return 0;
}
int main(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>s[i];
	}
	for(int i=2;i<=n;i++){
		lgs[i]=lgs[i>>1]+1;
	}
	for(int i=1;i<=n;i++){
		T+=s[i];
		T+="#";
		mnlen=min(mnlen,(int)(s[i].size()));
		bh[(int)(T.size())]=i+1;
	}
	m=(int)(T.size());
	pws[0]=1;
	for(int i=1;i<=m;i++){
		pws[i]=pws[i-1]*inf;
		has[i]=has[i-1]*inf+(ull)(T[i-1]-'a'+1);
		c[i]=i;
	}
	sort(c+1,c+m+1,cmp);
	for(int i=1;i<=m;i++){
		if(c[i]==1||(c[i]>=2&&T[c[i]-2]=='#')){
			x[++R]=i;
			if(c[i]==1){
				y[R]=1;
			}
			else{
				y[R]=bh[c[i]-1];
			}
		}
	}
	for(int i=m;i>=1;i--){
		if(T[i-1]=='#'){
			f[i]=0;
		}
		else{
			f[i]=f[i+1]+1;
		}
	}
	for(int i=m;i>=1;i--){
		int ls,rs,l,r,mid;
		l=1;
		r=i;
		while(l<r){
			mid=(l+r)>>1;
			if(LCP(c[mid],c[i])>=f[c[i]]){
				r=mid;
			}
			else{
				l=mid+1;
			}
		}
		ls=l;
		l=i;
		r=m;
		while(l<r){
			mid=(l+r+1)>>1;
			if(LCP(c[mid],c[i])>=f[c[i]]){
				l=mid;
			}
			else{
				r=mid-1;
			}
		}
		rs=l;
		int lp,rp;
		lp=lower_bound(x+1,x+R+1,ls)-x;
		rp=upper_bound(x+1,x+R+1,rs)-x-1;
	//	cout<<c[i]<<" "<<ls<<" "<<rs<<endl;
		lt[c[i]]=lp;
		rt[c[i]]=rp;
	}
//	cout<<T<<endl;
//	for(int i=1;i<=R;i++){
//		cout<<x[i]<<" ";
//	} 
//	cout<<endl;
	int lm,rm,midm;
	lm=0,rm=mnlen;
	while(lm<rm){
		midm=(lm+rm+1)>>1; 
		//cout<<lm<<" "<<rm<<endl; 
		if(check(midm)){
			lm=midm;
		}
		else{
			rm=midm-1; 
		}
	}
	cout<<lm;
	return 0;
} 