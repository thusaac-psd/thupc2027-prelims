#include<bits/stdc++.h>
using namespace std;
#define int long long

char buf[1<<23],*p1=buf,*p2=buf,obuf[1<<23],*O=obuf;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<23,stdin),p1==p2)?EOF:*p1++)

inline void Read(int &x) {
	x=0;char c=getchar();
	while(!('0'<=c&&c<='9'))c=getchar();
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
}

void Write(int x) {
	if(x>9) Write(x/10);
	*O++=(x%10)^48;
}

const int MaxN=200100,MaxNode=1000000;

int T,n,mx,my;
long long a[200100],gd,sum;

inline long long sl(long long x){
	while(x%6==0) x/=6;
	while(x%2==0) x/=2;
	while(x%3==0) x/=3;
	return x;
}

int cx[200100],cy[200100],nd[70],ct;

int head[70][70],tail[70][70],siz[70][70];
int val[MaxNode],nxt[MaxNode],tot;

array<int,3> ans[210000];

inline void cln(){
	memset(head,0,sizeof(head));
	memset(tail,0,sizeof(tail));
	memset(siz,0,sizeof(siz));
	tot=0;
}

inline void push_back(int x,int y,int v){
	int p=++tot;
	val[p]=v;
	nxt[p]=0;
	if(!head[x][y]) head[x][y]=tail[x][y]=p;
	else nxt[tail[x][y]]=p,tail[x][y]=p;
	++siz[x][y];
}

inline int get(int x,int y,int k){
	int p=head[x][y];
	while(k--) p=nxt[p];
	return val[p];
}

inline void solve(){
	cln();
	Read(n);
	Read(a[1]);
	mx=my=70;ct=0;
	long long b=sl(a[1]);
	bool ok=1;
	gd=b;a[1]/=gd;
	b=a[1];
	cx[1]=cy[1]=0;
	while(b%2==0) cx[1]++,b>>=1;
	while(b%3==0) cy[1]++,b/=3;
	mx=min(mx,cx[1]);my=min(my,cy[1]);
	sum=a[1];
	for(int i=2;i<=n;i++){
		Read(a[i]);
		if(gd!=sl(a[i])) ok=0;
		a[i]/=gd;
		sum+=a[i];
		b=a[i];
		cx[i]=cy[i]=0;
		while(b%2==0) cx[i]++,b>>=1;
		while(b%3==0) cy[i]++,b/=3;
		mx=min(mx,cx[i]);my=min(my,cy[i]);
	}
	if(!ok||sl(sum)!=1){
		*O++='N',*O++='o',*O++='\n';
		return;
	}
	for(int i=1;i<=n;i++) if(sum%a[i]!=0){
		*O++='N',*O++='o',*O++='\n';
		return;
	}
	cx[0]=cy[0]=0;
	while(sum%2==0) cx[0]++,sum>>=1;
	while(sum%3==0) cy[0]++,sum/=3;
	cx[0]-=mx;cy[0]-=my;
	for(int i=1;i<=n;i++){
		cx[i]-=mx;cy[i]-=my;
		push_back(cx[i],cy[i],i);
	}
	for(int i=0;i<cx[0];i++){
		for(int j=0;j<=cy[0];j++) nd[j]=0;
		for(int j=cy[0];j>=0;j--){
			int s=siz[i][j];
			if(nd[j]<=s){
				s-=nd[j];
				if(s&1){
					if(j==0){
						*O++='N',*O++='o',*O++='\n';
						return;
					}
					nd[j-1]=3;
				}
			}
			else {
				if(j==0){
					*O++='N',*O++='o',*O++='\n';
					return;
				}
				nd[j-1]=(nd[j]-s)*3;
			}
		}
		for(int j=0;j<=cy[0];j++){
			for(int k=0;k<nd[j];k+=3){
				int x=get(i,j,k);
				int y=get(i,j,k+1);
				int z=get(i,j,k+2);
				ans[++ct]={x,y,z};
				push_back(i,j+1,min({x,y,z}));
			}
			for(int k=nd[j];k<siz[i][j];k+=2){
				int x=get(i,j,k);
				int y=get(i,j,k+1);
				ans[++ct]={x,y,-1};
				push_back(i+1,j,min(x,y));
			}
		}
	}
	for(int j=0;j<=cy[0];j++) nd[j]=0;
	nd[cy[0]]=1;
	for(int j=cy[0];j>=0;j--){
		int s=siz[cx[0]][j];
		if(nd[j]<=s){
			s-=nd[j];
			if(s%3!=0){
				if(j==0){
					*O++='N',*O++='o',*O++='\n';
					return;
				}
				nd[j-1]=(3-(s%3))*3;
			}
		}
		else {
			if(j==0){
				*O++='N',*O++='o',*O++='\n';
				return;
			}
			nd[j-1]=(nd[j]-s)*3;
		}
	}
	for(int j=0;j<cy[0];j++)
		for(int k=0;k<nd[j];k+=3){
			int x=get(cx[0],j,k);
			int y=get(cx[0],j,k+1);
			int z=get(cx[0],j,k+2);
			ans[++ct]={x,y,z};
			push_back(cx[0],j+1,min({x,y,z}));
		}
	if(siz[cx[0]][cy[0]]!=1){
		*O++='N',*O++='o',*O++='\n';
		return;
	}
	*O++='Y',*O++='e',*O++='s',*O++='\n';
	Write(ct),*O++='\n';
	for(int i=1;i<=ct;i++){
		auto it=ans[i];
		if(it[2]==-1){
			Write(2);
			*O++=' ';
			Write(min(it[0],it[1]));
			*O++=' ';
			Write(max(it[0],it[1]));
			*O++='\n';
		}
		else {
			int mn=min({it[0],it[1],it[2]}),mx=max({it[0],it[1],it[2]});
			Write(3);
			*O++=' ';
			Write(mn);
			*O++=' ';
			Write(it[0]+it[1]+it[2]-mn-mx);
			*O++=' ';
			Write(mx);
			*O++='\n';
		}
	}
}

signed main(){
	Read(T);
	while(T--) solve();
	fwrite(obuf,O-obuf,1,stdout);
	return 0;
}

/*
1
8
1 1 1 2 2 2 3 6
*/