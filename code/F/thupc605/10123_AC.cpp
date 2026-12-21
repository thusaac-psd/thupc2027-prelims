#include<bits/stdc++.h>
using namespace std;
struct node{
	int x,y,idx;
}d[200005];
struct operate{
	int x,y,s;
}e[200005];
int t,n,num[40],cnt;
long long a[200005],sum;
vector<int> g[60][40];
inline node calc(long long x,int k){
	int a=__builtin_ctzll(x),b=0;
	x>>=a;
	while(x%3==0) x/=3,b++;
	if(x>1) return node{-1,-1,k};
	return node{a,b,k};
}
inline void solve(){
	scanf("%d",&n),sum=0;
	for(int i=1;i<=n;i++) scanf("%lld",&a[i]),sum+=a[i];
	for(int i=1;i<=n;i++) d[i]=sum%a[i]?node{-1,-1,i}:calc(sum/a[i],i);
	sort(d+1,d+1+n,[](node x,node y)->bool{return x.x<y.x;});
	if(d[1].x==-1) return printf("No\n"),void();
	num[0]=1,cnt=0;
	for(int i=1;i<40;i++) num[i]=0;
	for(int i=0,j=1;j<=n;i++){
		while(j<=n&&d[j].x==i){
			for(int k=d[j].y;;k--){
				if(num[k]){
					num[k]--;
					for(int l=k+1;l<=d[j].y;l++){
						if((++cnt)>=n) return printf("No\n"),void();
						e[cnt]=operate{i,l,3},num[l]+=2;
					}
					break;
				}
				if(!k) return printf("No\n"),void();
			}
			j++;
		}
		for(int k=0;k<40;k++){
			for(int l=1;l<=num[k];l++){
				if((++cnt)>=n) return printf("No\n"),void();
				e[cnt]=operate{i+1,k,2};
			}
			num[k]<<=1;
		}
	}
	printf("Yes\n%d\n",cnt);
	for(int i=1;i<=n;i++) g[d[i].x][d[i].y].emplace_back(d[i].idx);
	for(int i=cnt;i;i--){
		printf("%d ",e[i].s);
		int minx=0x3f3f3f3f;
		for(int j=1;j<=e[i].s;j++){
			int tmp=g[e[i].x][e[i].y].back();
			printf("%d ",tmp),minx=min(minx,tmp),g[e[i].x][e[i].y].pop_back();
		}
		g[e[i].x-(e[i].s==2)][e[i].y-(e[i].s==3)].emplace_back(minx);
		printf("\n");
	}
}
int main(){
	cin>>t;
	while(t--) solve();
	return 0;
}