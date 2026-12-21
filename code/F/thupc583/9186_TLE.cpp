#include<bits/stdc++.h>
using namespace std;
#define int long long
inline int rd(){
  int x=0,f=1;char ch=getchar();
  while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
  while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
  return x*f;
}
int T,n,mx,my;
long long a[200100],gd,sum;
inline long long sl(long long x){
	while(x%6==0) x/=6;
	while(x%2==0) x/=2;
	while(x%3==0) x/=3;
	return x;
}
int cx[200100],cy[200100],nd[70],ct;
vector<int> ve[70][70];
array<int,3> ans[210000];
inline void cln(){
	for(int i=0;i<=cx[0];i++) for(int j=0;j<=cy[0];j++) ve[i][j].clear();
}
inline void solve(){
	cln();
	n=rd();
	a[1]=rd();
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
		a[i]=rd();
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
		printf("No\n");
		return;
	}
	for(int i=1;i<=n;i++) if(sum%a[i]!=0){
		printf("No\n");
		return;
	}
	cx[0]=cy[0]=0;
	while(sum%2==0) cx[0]++,sum>>=1;
	while(sum%3==0) cy[0]++,sum/=3;
	cx[0]-=mx;cy[0]-=my;
	for(int i=1;i<=n;i++){
		cx[i]-=mx;cy[i]-=my;
		ve[cx[i]][cy[i]].push_back(i);
	}
	for(int i=0;i<cx[0];i++){
		for(int j=0;j<=cy[0];j++) nd[j]=0;
		for(int j=cy[0];j>=0;j--){
			int sz=ve[i][j].size();
			if(nd[j]<=sz){
				sz-=nd[j];
				if(sz&1){
					if(j==0){
						printf("No\n");
						return;
					}
					nd[j-1]=3;
				}
			}
			else {
				if(j==0){
					printf("No\n");
					return;
				}
				nd[j-1]=(nd[j]-sz)*3;
			}
		}
		for(int j=0;j<=cy[0];j++){
			for(int k=0;k<nd[j];k+=3){
				ans[++ct]={ve[i][j][k],ve[i][j][k+1],ve[i][j][k+2]};
				ve[i][j+1].push_back(min({ve[i][j][k],ve[i][j][k+1],ve[i][j][k+2]}));
			}
			for(int k=nd[j];k<ve[i][j].size();k+=2){
				ans[++ct]={ve[i][j][k],ve[i][j][k+1],-1};
				ve[i+1][j].push_back(min(ve[i][j][k],ve[i][j][k+1]));
			}
		}
	}
	for(int j=0;j<=cy[0];j++) nd[j]=0;
	nd[cy[0]]=1; 
	for(int j=cy[0];j>=0;j--){
		int sz=ve[cx[0]][j].size();
		if(nd[j]<=sz){
			sz-=nd[j];
			if(sz%3!=0){
				if(j==0){
					printf("No\n");
					return;
				}
				nd[j-1]=(3-(sz%3))*3;
			}
		}
		else {
			if(j==0){
				printf("No\n");
				return;
			}
			nd[j-1]=(nd[j]-sz)*3;
		}
	}
	for(int j=0;j<cy[0];j++)
		for(int k=0;k<nd[j];k+=3){
			ans[++ct]={ve[cx[0]][j][k],ve[cx[0]][j][k+1],ve[cx[0]][j][k+2]};
			ve[cx[0]][j+1].push_back(min({ve[cx[0]][j][k],ve[cx[0]][j][k+1],ve[cx[0]][j][k+2]}));
		}
	if(ve[cx[0]][cy[0]].size()!=1){
		printf("No\n");
		return;
	}
	printf("Yes\n");
	printf("%d\n",ct);
	for(int i=1;i<=ct;i++){
		auto it=ans[i];
		if(it[2]==-1) printf("2 %d %d\n",min(it[0],it[1]),max(it[0],it[1]));
		else {
			int mn=min({it[0],it[1],it[2]}),mx=max({it[0],it[1],it[2]});
			printf("3 %d %d %d\n",mn,it[0]+it[1]+it[2]-mn-mx,mx);
		}
	}
} 
signed main(){
	T=rd();
	while(T--) solve();
	return 0;
}
/*
1
8
1 1 1 2 2 2 3 6
*/