#include<bits/stdc++.h>
using namespace std;
const int N=100005;
int n,m,ans;
int chk[N];
int main()
{
	scanf("%d",&n);
	printf("%d\n",(n+1)/2);
	for(int i=1;i<=(n+1)/2;i++)
	{
		printf("%d %d",i,i+(n+1)/2-1);
		if(i!=(n+1)/2) printf("\n");
	}
	cout<<endl;
	for(int i=1;i<=(n+1)/2;i++) scanf("%1d",&chk[i]);
	if(chk[1]==1){for(int i=1;i<=n;i++) if(chk[i]==0){ans=i-1;break;}}
	else for(int i=1;i<=n;i++) if(chk[i]==1){ans=i+(n+1)/2-1;break;}
	if(ans==0) ans=n;
	printf("%d\n",ans);
}