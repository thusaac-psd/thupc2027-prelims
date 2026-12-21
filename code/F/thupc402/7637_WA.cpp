#include<bits/stdc++.h>
using namespace std;
#define ll long long 
#define vec vector<int>
const int N=2e5+5,M=80;
int n,cnt[M][M];
ll a[N],sum;
vector<int>pos[M][M];
vector<vec>rec;
void work(){
	for(int i=0;i<M;i++)
		for(int j=0;j<M;j++) cnt[i][j]=0;
	for(int i=0;i<M;i++)
		for(int j=0;j<M;j++) pos[i][j].clear();
	scanf("%d",&n),sum=0;
	for(int i=1;i<=n;i++) scanf("%lld",&a[i]),sum+=a[i];
	int mx=0;
	rec.clear();
	for(int i=1;i<=n;i++){
		if(sum%a[i]){
			printf("No\n");
			return;
		}
		ll val=sum/a[i];
		int x=0,y=0;
		while(val%2==0) x++,val/=2;
		while(val%3==0) y++,val/=3;
		if(val!=1){
			printf("No\n");
			return;
		}
		mx=max(mx,x+y);
		cnt[x][y]++;
		pos[x][y].push_back(i);
	}
	for(int i=mx;i>0;i--){
		for(int j=0,k=i;j<=i;j++,k--){
			if(cnt[j][k]==1){
				printf("No\n");
				return;
			}
			if(cnt[j][k]&1){
				if(k==0){
					printf("No\n");
					return;
				}
				cnt[j][k-1]++,cnt[j][k]-=3;
				vec cur;
				for(int p=1;p<=3;p++){
					cur.push_back(pos[j][k].back());
					pos[j][k].pop_back();
				}
				rec.push_back(cur);
				sort(cur.begin(),cur.end());
				pos[j][k-1].push_back(cur[0]);
			}
			if(!cnt[j][k]) continue;
			if(j==0){
				printf("No\n");
				return;
			}
			cnt[j-1][k]+=cnt[j][k]/2;
			while(!pos[j][k].empty()){
				vec cur;
				for(int p=1;p<=2;p++){
					cur.push_back(pos[j][k].back());
					pos[j][k].pop_back();
				}
				rec.push_back(cur);
				sort(cur.begin(),cur.end());
				pos[j-1][k].push_back(cur[0]);
			}
		}
	}
	if(cnt[0][0]!=1){
		printf("No\n");
		return;
	}
	printf("Yes\n");
	printf("%d\n",(int)rec.size());
	for(vec x:rec){
		printf("%d ",(int)x.size());
		for(int y:x) printf("%d ",y);
		putchar('\n');
	}
}
int main(){
	int _;
	scanf("%d",&_);
	while(_--) work();
}