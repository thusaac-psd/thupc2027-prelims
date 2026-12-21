#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=200005;
int n,i,j,tot,len,m1,m2;
ll a[N],s,pw[100],rq[100],cnt[100][100],tl[100][100];
vector<int> G[100][100];
int ans[N][4];
int mian()
{
	for(int j=0;j<=m1;j++)
		for(int k=0;k<=m2;k++)
			G[j][k].clear(),cnt[j][k]=0;
	s=0;
	memset(rq,0,sizeof(rq));
	scanf("%d",&n);
	for(i=1;i<=n;i++) scanf("%lld",&a[i]),s+=a[i];
	tot=m1=m2=0;
	for(ll i=1,k=0;i<=s;i*=3,k++) pw[k]=i,tot++;
	for(i=1;i<=n;i++){
		if(s%a[i]) return puts("No"),0;
		a[i]=s/a[i];
		int x=__lg(-a[i]&a[i]);
		a[i]>>=x;
		int y=lower_bound(pw,pw+tot,a[i])-pw;
		if(pw[y]^a[i]) return puts("No"),0;
		cnt[x][y]++;
		m1=max(m1,x),m2=max(m2,y);
		G[x][y].emplace_back(i);
	}
/*	for(int j=0;j<=2;puts(""),j++)
		for(int k=0;k<=2;k++)
			printf("%d ",cnt[j][k]);*/
	rq[0]=1;
	for(i=0;i<=m1;i++){
		for(int j=m2;~j;j--)
		if(cnt[i][j]>=rq[j]){
		//	if(i==1&&j==2) printf("r12 %d %d %d %d\n",i,j,cnt[i][j],rq[j]);
			cnt[i][j]-=rq[j];
			if(j){
				tl[i][j]=rq[j]>>1;
				rq[j]=(3-cnt[i][j]%3)%3*2;
				cnt[i][j-1]=cnt[i][j-1]+(cnt[i][j]+rq[j])/3;
			}
			else{
				rq[j]=(2-cnt[i][j]%2)%2*2;//possible?
			}
		}
		else{
			tl[i][j]=rq[j]>>1;
			rq[j]=rq[j]-cnt[i][j]<<1;
		}
		//for(int j=0;j<=m2;j++) printf("%d ",rq[j]);
	}
	for(int i=0;i<=m2;i++) if(rq[i]) return puts("No"),0;
	puts("Yes");
	len=0;
	for(int i=m1;~i;i--)
		for(int j=m2;~j;j--){
			if(i==0&&j==0) continue;
			for(int k=0;!G[i][j].empty()&&(!j||k<tl[i][j]);k++){
				ans[++len][1]=G[i][j].back();G[i][j].pop_back();
				ans[len][2]=G[i][j].back();G[i][j].pop_back();
				ans[len][0]=2;
				sort(ans[len]+1,ans[len]+3);
				G[i-1][j].emplace_back(ans[len][1]);
			}
			while(!G[i][j].empty()){
				ans[++len][1]=G[i][j].back();G[i][j].pop_back();
				ans[len][2]=G[i][j].back();G[i][j].pop_back();
				ans[len][3]=G[i][j].back();G[i][j].pop_back();
				ans[len][0]=3;
				sort(ans[len]+1,ans[len]+4);
				G[i][j-1].emplace_back(ans[len][1]);
			}
		}
	printf("%d\n",len);
	for(int j=1;j<=len;puts(""),j++){
		for(int k=0;k<=ans[j][0];k++)
			printf("%d ",ans[j][k]);
	}
	return 0;
}
int main()
{
	int t;scanf("%d",&t);while(t--) mian();
	return 0;
}
