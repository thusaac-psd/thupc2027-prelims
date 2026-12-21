#include<bits/stdc++.h>
#define ci const int
#define ll long long
using namespace std;
ll read(){
	char ch=getchar();ll res=0,fl=1;
	while(ch<'0'||ch>'9')fl=ch=='-'?-1:1,ch=getchar();
	while(ch>='0'&&ch<='9')res=(res<<1)+(res<<3)+(ch^48),ch=getchar();
	return res*fl;
}
void out(const long long x){
	if(x<0)putchar('-'),out(-x);
	else{
		if(x>9)out(x/10);
		putchar(x%10+48);
	}
}
const int maxn=200020;
int n,u[maxn],v[maxn];ll a[maxn],tb[100][100];
int tox[100][100],toy[100][100];
vector<int> ta[100][100];
void solve(){
	n=read();
	int x=0,y=0;ll t=0;
	for(int i=1;i<=n;i++){
		a[i]=read();
		t+=a[i];
	}
	while(t%2==0){x++;t/=2;}
	while(t%3==0){y++;t/=3;}
	for(int i=1;i<=n;i++){
		if(a[i]%t!=0){
			puts("No");
			return;
		}
		a[i]/=t;
	}
	for(int i=0;i<=x;i++)
		for(int j=0;j<=y;j++){
			tb[i][j]=0;
			tox[i][j]=toy[i][j]=0;
			ta[i][j].clear();
		}
	for(int i=1;i<=n;i++){
		u[i]=v[i]=0;ll z=a[i];
		while(z%2==0){u[i]++;z/=2;}
		while(z%3==0){v[i]++;z/=3;}
		if(z!=1||u[i]>x||v[i]>y){
			puts("NO");
			return;
		}
		tb[u[i]][v[i]]++;
	}
	int cnt=0;
	for(int j=y;j>=0;j--){
		for(int i=0;i<x;i++){
			int tmp=tb[i][j]/2;
			if(tmp<0)tmp=0;
			tox[i][j]+=tmp;
			tb[i][j]-=tmp*2;
			tb[i+1][j]+=tmp;
			cnt+=tmp;
			if(tb[i][j]==1){
				if(j==0){
					puts("nO");
					return;
				}
				toy[i][j-1]++;
				tox[i][j]++;
				tb[i][j-1]-=3;
				tb[i][j]--;
				tb[i+1][j]++;
				cnt+=2;
			}
			if(tb[i][j]<0){
				if(j==0){
					puts("nO");
					return;
				}
				tmp=-tb[i][j];
				toy[i][j-1]+=tmp;
				tb[i][j-1]-=tmp*3;
				tb[i][j]+=tmp;
				cnt+=tmp;
				if(cnt>=n){
					puts("no");
					return;
				}
			}
		}
	}
	for(int j=0;j<y;j++){
		int tmp=tb[x][j]/3;
		toy[x][j]+=tmp;
		tb[x][j]-=3*tmp;
		tb[x][j+1]+=tmp;
		cnt+=tmp;
		if(tb[x][j]!=0){
			puts("nO");
			return;
		}
	}
	printf("yEs\n%d\n",cnt);
	for(int i=1;i<=n;i++)
		ta[u[i]][v[i]].push_back(i);
	for(int i=0;i<=x;i++)
		for(int j=0;j<=y;j++){
			while(tox[i][j]){
				int a=ta[i][j].back();ta[i][j].pop_back();
				int b=ta[i][j].back();ta[i][j].pop_back();
				if(a>b)swap(a,b);
				tox[i][j]--;
				ta[i+1][j].push_back(a);
				printf("2 %d %d\n",a,b);
			}
			while(toy[i][j]){
				int a=ta[i][j].back();ta[i][j].pop_back();
				int b=ta[i][j].back();ta[i][j].pop_back();
				int c=ta[i][j].back();ta[i][j].pop_back();
				if(a>b)swap(a,b);
				if(a>c)swap(a,c);
				if(b>c)swap(b,c);
				toy[i][j]--;
				ta[i][j+1].push_back(a);
				printf("3 %d %d %d\n",a,b,c);
			}
		}
}
int main(){
	int T=read();
	while(T--)solve();
}