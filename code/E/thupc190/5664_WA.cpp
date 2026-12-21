#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;++i)
using namespace std;
const int N=1e6+100;
int T,sum[N],vis[N];
char s[N];
void mian()
{
	int x;scanf("%d",&x);fflush(stdout);
	rep(i,1,x)sum[i]=vis[i]=0;
	int m=log2(x)+1,ln=x-m+1;
	printf("%d\n",m);fflush(stdout);
	rep(i,1,m)printf("%d %d\n",i,i+ln-1);fflush(stdout);
	scanf("%s",s+1);fflush(stdout);int cnt=0;
	int lst=0;
	rep(i,1,m)
	{
		if(s[i]=='1')sum[i]++,sum[i+ln]--,++cnt;
		else 
		{
			rep(j,max(lst+1,i),i+ln-1)vis[j]=1;
			lst=i+ln-1;
		}
	}
	rep(i,1,x)sum[i]=sum[i-1]+sum[i];
	//rep(i,1,x)printf("%d ",sum[i]);puts("");
	//rep(i,1,x)printf("%d ",vis[i]);puts("");
	rep(i,1,x)if(sum[i]==cnt&&!vis[i])
	{
		printf("%d\n",i);fflush(stdout);
		return ;
	}
}
int main(){
	T=1;
	while(T--)mian();


	return 0;
}
