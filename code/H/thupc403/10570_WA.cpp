#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,n,lnum,s[2000010],head[2000010],dp[2000010],mn[2000010],pl[2000010];
struct line{
	int to,nxt;
}l[4000010];
void link(int from,int to){
	l[++lnum]={to,head[from]};
	head[from]=lnum;
}
void dfs(int now,int pre){
	if((now!=1&&!l[head[now]].nxt)||(now==1&&!head[now])){
		dp[now]=abs(s[now]);
		if(s[now]>=0){
			mn[now]=s[now];
			pl[now]=0;
		}
		else{
			mn[now]=0;
			pl[now]=-s[now];
		}
//	printf("a %lld dp %lld mn %lld pl %lld\n",now,dp[now],mn[now],pl[now]);
		return;
	}
	dp[now]=mn[now]=pl[now]=0;
	int secmn=0,secpl=0;
	for(int i=head[now];i;i=l[i].nxt){
		if(l[i].to==pre){
			continue;
		}
		dfs(l[i].to,now);
		dp[now]+=dp[l[i].to]-mn[l[i].to]-pl[l[i].to];
		if(mn[l[i].to]>=mn[now]){
			secmn=mn[now];
			mn[now]=mn[l[i].to];
		}
		else{
			if(mn[l[i].to]>=secmn){
				secmn=mn[l[i].to];
			}
		}
		if(pl[l[i].to]>=pl[now]){
			secpl=pl[now];
			pl[now]=pl[l[i].to];
		}
		else{
			if(pl[l[i].to]>=secpl){
				secpl=pl[l[i].to];
			}
		}
	}
	dp[now]+=mn[now]+pl[now];
	s[now]+=secpl-secmn;
	mn[now]-=secmn;
	pl[now]-=secpl;
	if(s[now]>=0){
		if(mn[now]<s[now]){
			dp[now]+=s[now]-mn[now];
			mn[now]=s[now];
		}
		mn[now]=max(min(mn[now],s[now]+pl[now]),0ll);
		pl[now]=max(min(pl[now],mn[now]-s[now]),0ll);
	}
	else{
		if(pl[now]<-s[now]){
			dp[now]+=-s[now]-pl[now];
			pl[now]=-s[now];
		}
		pl[now]=max(min(pl[now],-s[now]+mn[now]),0ll);
		mn[now]=max(min(mn[now],pl[now]+s[now]),0ll);
	}
	mn[now]+=secmn;
	pl[now]+=secpl;
//	printf("%lld dp %lld mn %lld pl %lld\n",now,dp[now],mn[now],pl[now]);
}
signed main(){
	scanf("%lld",&t);
	while(t--){
		lnum=0;
		scanf("%lld",&n);
		for(int i=1;i<=n;i++){
			head[i]=0;
		}
		for(int i=1;i<=n;i++){
			scanf("%lld",&s[i]);
		}
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%lld %lld",&u,&v);
			link(u,v);
			link(v,u);
		}
		dfs(1,0);
		printf("%lld\n",dp[1]);
	}
	return 0;
}