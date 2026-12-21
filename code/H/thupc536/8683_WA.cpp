#include<bits/stdc++.h>
using namespace std;
long long t,n,a[2000005],id[2000005],f[2000005],cnt[2000005];
vector<long long>edge[2000005],ww[2000005];
void read(long long &x)
{
	x=0;
	int w=1;
	char ch=getchar();
	while(ch<'0' or ch>'9')
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while(ch>='0' and ch<='9')
	{
		x=(x<<3)+(x<<1)+ch-48;
		ch=getchar();
	}
	x*=w;
}
void write(long long x)
{
	if(x<0){putchar('-');x=-x;}
	int sta[100],top=0;
	do
	{
		sta[top++]=x%10;
		x/=10;
	}while(x);
	while(top--) putchar(sta[top]+48);
	putchar('\n');
}
long long fid(long long a){return f[a]==a?a:f[a]=fid(f[a]);}
long long solve()
{
	for(int i=1;i<=n;i++) id[i]=i;
	sort(id+1,id+1+n,[](long long x,long long y){return a[x]==a[y]?x>y:a[x]>a[y];});
	long long ans=0;
	for(int i=1;i<=n;i++) cnt[i]=0;
	for(int i=1;i<=n;i++)
	{
		long long o=id[i];
		if(a[o]<=0) break;
		for(int v:edge[o]){
			if(!(a[v]>a[o]||(a[v]==a[o]&&v>o))){
				ww[i].push_back(v);
				cnt[v]++;
			}
		}
	}
	for(int i=1;i<=n;i++) f[i]=i;
	
	id[n+1]=0;a[0]=0;
	long long num=0;
	for(int i=n;i>=1;i--){
		long long o=id[i];
		if(a[o]>0){
			ans+=(a[o]-max(0ll,a[id[i+1]]))*(num+1);
			for(int v:ww[i]){
				if(cnt[fid(v)]>1) num--;
				cnt[fid(v)]--;
				if(cnt[fid(v)]>1) num++;
			}
			ww[i].clear();
		}
		if(cnt[fid(o)]>1) num++;
		for(int v:edge[o]){
			if(!(a[v]>a[o]||(a[v]==a[o]&&v>o))&&fid(v)!=fid(o)){
				if(cnt[fid(v)]>1) num--;
				if(cnt[fid(o)]>1) num--;
				cnt[fid(o)]+=cnt[fid(v)];
				if(cnt[fid(o)]>1) num++;
				f[fid(v)]=fid(o);
			}
		}
	}
	return ans;
}
int main()
{
//	freopen("1.out","w",stdout);
	read(t);
	while(t--)
	{
		read(n);
		for(int i=1;i<=n;i++){
			read(a[i]);
		}
		long long u,v;
		for(int i=1;i<n;i++){
			read(u);read(v);
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		
		long long ans=solve();
		for(int i=1;i<=n;i++) a[i]=-a[i];
		ans+=solve();
		
		write(ans);
		for(int i=1;i<=n;i++) edge[i].clear();
		
	}
	return 0;
}