#include<bits/stdc++.h>
using namespace std;
#define ll long long
mt19937 gen(time(0));
bool b1;
const int N=150005,M=1.5e7+5,K=1<<23,p1=1e9+7,p2=1e9+123;
int n,i,len[N],hsh[M][2],hsh2[M][2],bs1,bs2,id[N],cnt,cnt2;
int bin[K+1],bin2[K+1],bb[K+1],bb2[K+1],buf[M],buf2[M],st[N],top;
bool b2;
char c[M];
bool vis[N],vis2[N];
bool cmp(int x,int y){return len[x]-len[x-1]>len[y]-len[y-1];}
inline void expa(int x,int j){
	int S=hsh[len[x-1]+j][0],T=hsh[len[x-1]+j][1],v=T&K-1,w=bin2[v];
//	printf("::%d %d %d %d %d\n",x,j,v,bin[v],bb[v]);
	for(int k=bin2[v]+1;k<=bb2[v];k++){
		int y=buf2[k];if(vis[y]) continue;
	//	printf("$R@! %d\n",y);
		if(len[y]-len[y-1]>=j&&hsh2[len[y]-j+1][0]==S&&hsh2[len[y]-j+1][1]==T) vis[st[++top]=y]=1,cnt++;
		else buf2[++w]=y;
	}
	bb2[v]=w;
}
inline void expa2(int x,int j){
	int S=hsh2[len[x]-j+1][0],T=hsh2[len[x]-j+1][1],v=T&K-1,w=bin[v];
	for(int k=bin[v]+1;k<=bb[v];k++){
		int y=buf[k];if(vis2[y]) continue;
		if(len[y]-len[y-1]>=j&&hsh[len[y-1]+j][0]==S&&hsh[len[y-1]+j][1]==T) vis2[st[++top]=y]=1,cnt2++;
		else buf[++w]=y;
	}
	bb[v]=w;
}
int main()
{
	scanf("%d",&n);
	bs1=gen()%15652456+15659987;
	bs2=gen()%15652456+15659987;
	for(i=1;i<=n;i++){
		scanf("%s",c+1);
		id[i]=i;
		len[i]=len[i-1]+strlen(c+1);
		hsh[len[i-1]+1][0]=hsh[len[i-1]+1][1]=c[1];
		bin[c[1]]++;
		for(int j=len[i-1]+2;j<=len[i];j++){
			hsh[j][0]=(1ll*hsh[j-1][0]*bs1+c[j-len[i-1]])%p1;
			hsh[j][1]=(1ll*hsh[j-1][1]*bs2+c[j-len[i-1]])%p2;
			bin[hsh[j][1]&K-1]++;
		}
		hsh2[len[i]][0]=hsh2[len[i]][1]=c[len[i]-len[i-1]];
		bin2[c[len[i]-len[i-1]]]++;
		int s1=1,s2=1;
		for(int j=len[i]-1;j>len[i-1];j--){
			s1=1ll*s1*bs1%p1;
			s2=1ll*s2*bs2%p2;
			hsh2[j][0]=(hsh2[j+1][0]+1ll*s1*c[j-len[i-1]])%p1;
			hsh2[j][1]=(hsh2[j+1][1]+1ll*s2*c[j-len[i-1]])%p2;
			bin2[hsh2[j][1]&K-1]++;
		}
	}
//	printf("%d %d\n",hsh[2][0],hsh2[len[2]-1][0]);
	for(i=1;i<K;i++) bin[i]+=bin[i-1],bin2[i]+=bin2[i-1];
	memcpy(bb,bin,sizeof(bb));
	memcpy(bb2,bin2,sizeof(bb2));
	for(i=1;i<=n;i++)
		for(int j=len[i-1]+1;j<=len[i];j++)
			buf[bin[hsh[j][1]&K-1]--]=buf2[bin2[hsh2[j][1]&K-1]--]=i;
	sort(id+1,id+n+1,cmp);
	vis[1]=vis2[1]=cnt=cnt2=1;
	for(i=len[id[1]]-len[id[1]-1];i;i--){
		for(int j=1;j<=n&&len[id[j]]-len[id[j]-1]>=i;j++){
			if(vis[id[j]]){
				expa(id[j],i);
				while(top){
					int w=st[top--];
					for(int k=len[w]-len[w-1];k>=i;k--) expa(w,k);
				}
			}
			if(vis2[id[j]]){
				expa2(id[j],i);
				while(top){
					int w=st[top--];
					for(int k=len[w]-len[w-1];k>=i;k--) expa2(w,k);
				}
			}
		}
	//	printf("!@$ %d %d %d\n",i,cnt,cnt2);
		if(cnt==n&&cnt2==n) break;
	}
	printf("%d",i);
	return 0;
}

