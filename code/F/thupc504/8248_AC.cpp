#include<bits/stdc++.h>
using namespace std;
int w,n,x,y,cnt,ans[200011][5];
long long z,ss,bs,f[71][71],p[71][71],g[71][71],sx[71][71],sy[71][71];
queue<int> q[71][71];
void vclean(queue<int> &a){
	queue<int> c;
	swap(a,c);
}
int gettop(int a,int b){
	int c=q[a][b].front();
	q[a][b].pop();
	return c;
}
void split(long long &a,int &u,int &v){
	u=0;
	v=0;
	while(a%2ll==0ll){
		a=a/2ll;
		u++;
	}
	while(a%3ll==0ll){
		a=a/3ll;
		v++;
	}
	if(bs==-1ll)bs=a;
	if(bs!=a)bs=-2ll;
	x=max(x,u);
	y=max(y,v);
}
void solve(){
	scanf("%d",&n);
	ss=0ll;
	x=0;
	y=0;
	bs=-1ll;
	int u,v;
	for(int i=1;i<=n;i++){
		scanf("%lld",&z);
		ss=ss+z;
		split(z,u,v);
		p[u][v]++;
		q[u][v].push(i);
	}
	split(ss,u,v);
	f[u][v]++;
	if(bs==-2ll){
		printf("No\n");
		return;
	}
	for(int i=x;i>=0;i--){
		for(int j=0;j<y;j++){
			if(j>0)g[i][j]=g[i][j-1];
			else g[i][j]=0;
			if(f[i][j]>=p[i][j]+g[i][j])g[i][j]=0ll;
			else g[i][j]=p[i][j]+g[i][j]-f[i][j];
			g[i][j]=(g[i][j]+2ll)/3ll;
		}
		for(int j=y;j>=0;j--){
			sy[i][j]=g[i][j];
			if(j<y)f[i][j+1]=f[i][j+1]-g[i][j];
			f[i][j]=f[i][j]+g[i][j]*3ll;
			f[i][j]=f[i][j]-p[i][j];
		}
		for(int j=0;j<=y;j++){
			if(f[i][j]<0ll){
				printf("No\n");
				return;
			}
		}
		if(i>0){
			for(int j=0;j<=y;j++){
				sx[i-1][j]=f[i][j];
				f[i-1][j]=f[i][j]*2;
			}
		}else{
			for(int j=0;j<=y;j++){
				if(f[i][j]!=0){
					printf("No\n");
					return;
				}
			}
		}
	}
	for(int i=0;i<=x;i++){
		for(int j=0;j<=y;j++){
			while(sx[i][j]){
				sx[i][j]--;
				cnt++;
				ans[cnt][0]=2;
				ans[cnt][1]=gettop(i,j);
				ans[cnt][2]=gettop(i,j);
				if(ans[cnt][1]>ans[cnt][2])swap(ans[cnt][1],ans[cnt][2]);
				q[i+1][j].push(ans[cnt][1]);
			}
			while(sy[i][j]){
				sy[i][j]--;
				cnt++;
				ans[cnt][0]=3;
				ans[cnt][1]=gettop(i,j);
				ans[cnt][2]=gettop(i,j);
				ans[cnt][3]=gettop(i,j);
				if(ans[cnt][1]>ans[cnt][2])swap(ans[cnt][1],ans[cnt][2]);
				if(ans[cnt][1]>ans[cnt][3])swap(ans[cnt][1],ans[cnt][3]);
				if(ans[cnt][2]>ans[cnt][3])swap(ans[cnt][2],ans[cnt][3]);
				q[i][j+1].push(ans[cnt][1]);
			}
		}
	}
	printf("Yes\n");
	printf("%d\n",cnt);
	for(int i=1;i<=cnt;i++){
		if(ans[i][0]==2)printf("%d %d %d\n",ans[i][0],ans[i][1],ans[i][2]);
		else printf("%d %d %d %d\n",ans[i][0],ans[i][1],ans[i][2],ans[i][3]);
	}
}
void clean(){
	cnt=0;
	for(int i=0;i<=x;i++){
		for(int j=0;j<=y;j++){
			f[i][j]=0;
			p[i][j]=0;
			g[i][j]=0;
			sx[i][j]=0;
			sy[i][j]=0;
			vclean(q[i][j]);
		}
	}
}
int main(){
	scanf("%d",&w);
	while(w){
		w--;
		solve();
		clean();
	}
}