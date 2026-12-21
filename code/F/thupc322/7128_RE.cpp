#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=4e5+5;
int read(){
	int ret=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-f;ch=getchar();}
	while(ch>='0'&&ch<='9')ret=ret*10+ch-'0',ch=getchar();
	return ret*f;
}
void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar(x%10+'0');
}
int n;
int a[N];
int vis[N];
vector<int> p;
vector<int> vec[N];
struct node{
	int x,y;
}b[N];
int dx,dy;
int X,Y;
const int NN=100;
vector<int> pos[NN][NN];
struct query{
	int cnt;
	vector<int> rt;
};
vector<query> Q;
int merge(vector<int> V){
	sort(V.begin(),V.end());
	query z;z.cnt=(int)V.size();z.rt=V;
	Q.push_back(z);
	return V[0];
}
int flg;
int cnt[NN][NN];
int U[NN][NN];//to y+1
int numb;
void dfs(int x,int y){
	numb++;
	if(numb>=1000000)return;
	if(flg==1)return;
	if(y==Y){//all to x+1
		if(x==X){flg=1;return;}
		if(cnt[x][y]%2!=0)return;
		U[x][y]=0;
		cnt[x+1][y]+=cnt[x][y]/2;
		dfs(x+1,1);
		cnt[x+1][y]-=cnt[x][y]/2;
		return;
	}
	if(x==X){//all to y+1
		if(cnt[x][y]%3!=0)return;
		U[x][y]=cnt[x][y]/3;
		cnt[x][y+1]+=U[x][y];
		dfs(x,y+1);
		cnt[x][y+1]-=U[x][y];
		return;
	}
	for(int i=0;i<=cnt[x][y]/3;i++){
		if((cnt[x][y]-3*i)%2!=0)continue;
		U[x][y]=i;int t=(cnt[x][y]-3*i)/2;
		cnt[x][y+1]+=i;
		cnt[x+1][y]+=t;
		dfs(x,y+1);
		cnt[x][y+1]-=i;
		cnt[x+1][y]-=t;
		if(flg==1)return;
	}
}
void calc(int x,int y){
	if(x==X && y==Y)return;
	int t1=U[x][y];//to y+1
	int t2=((int)pos[x][y].size()-U[x][y]*3)/2;//to x+1
	int i=0;
	while(t1--){
		pos[x][y+1].push_back(merge({pos[x][y][i],pos[x][y][i+1],pos[x][y][i+2]}));
		i+=3;
	}
	while(t2--){
		pos[x+1][y].push_back(merge({pos[x][y][i],pos[x][y][i+1]}));
		i+=2;
	}
	if(y==Y)calc(x+1,1);
	else calc(x,y+1);
}
int solve(){	
	n=read();p.clear();int bas=1;
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=n;i++)vis[i]=0;
	for(int i=2;i<=n;i++){
		if(vis[i])continue;
		p.push_back(i);
		for(int j=2*i;j<=n;j+=i)vis[j]=1;
	}
	for(int i=1;i<=n;i++)vec[i].clear();
	for(int i=1;i<=n;i++){
		int now=a[i];
		for(int x:p){
			if(x>sqrt(now))break;
			int tot=0;
			while(now%x==0)tot++,now/=x;
			vec[x].push_back(tot);
		}
		if(now!=1)vec[now].push_back(1);
	}
	for(int x:p){
		if(x==2 || x==3)continue;
		if(vec[x].size()==0)continue;
		if(vec[x].size()!=n)return -1;
		for(int i=1;i<n;i++)if(vec[x][i]==vec[x][i-1])return -1;
		while(vec[x][0]--)bas=bas*x;
	}
	if((int)vec[2].size()==n){
		int mn=vec[2][0];
		for(int i=1;i<vec[2].size();i++)mn=min(mn,vec[2][i]);
		while(mn--)bas*=2;
	}
	if((int)vec[3].size()==n){
		int mn=vec[3][0];
		for(int i=1;i<vec[2].size();i++)mn=min(mn,vec[3][i]);
		while(mn--)bas*=3;
	}
	for(int i=1;i<=n;i++)a[i]/=bas;
	//2^a 3^b
	int Sum=0;
	for(int i=1;i<=n;i++)Sum+=a[i];
	dx=1;while(Sum%2==0)dx++,Sum/=2;
	dy=1;while(Sum%3==0)dy++,Sum/=3;
	if(Sum!=1)return -1;
	X=dx,Y=dy;
	for(int i=1;i<=X;i++)for(int j=1;j<=Y;j++)pos[i][j].clear(),cnt[i][j]=0;
	for(int i=1;i<=n;i++){
		int now=a[i];
		b[i].x=1;while(now%2==0)b[i].x++,now/=2;
		b[i].y=1;while(now%3==0)b[i].y++,now/=3;
		pos[b[i].x][b[i].y].push_back(i);
		cnt[b[i].x][b[i].y]++;
	}
	numb=0;
	Q.clear();flg=0;dfs(1,1);
	if(flg==0)return -1;
	printf("Yes\n");
	calc(1,1);
	write((int)Q.size());putchar('\n');
	for(int i=0;i<Q.size();i++){
		write(Q[i].cnt);putchar(' ');
		for(int x:Q[i].rt)write(x),putchar(' ');
		putchar('\n');
	}
}
signed main(){
	int T=read();
	while(T--){
		int t=solve();
		if(t==-1){printf("No\n");continue;}
	}
	return 0;
}