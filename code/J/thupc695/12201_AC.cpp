#include<bits/stdc++.h>
#define int long long
#define N 300010
//#define OI
#define lowbit(x) (x&(-x))
int n,k,a[N];
using namespace std;
char s[N];
void add(int x,int y=0,int z=0,int u=0,int v=0){
	a[++k]=x;
	if(y)a[++k]=y;
	if(z)a[++k]=z;
	if(u)a[++k]=u;
	if(v)a[++k]=v;
}
void sv(){
	scanf("%lld%s",&n,s+1);
	k=0;
	int p=(s[1]==s[2]?1:(s[n-1]==s[n]?n:0));
	for(int i=2;i<n;i++){
		if(s[i-1]==s[i]&&s[i-1]==s[i+1]){
			p=i;break;
		}
	}if(!p){
		printf("-1\n");return;
	}
	if(s[p]=='1')add(p);
	int l=max(1ll,p-1),r=min(n,p+1);
	while(1){
		while(l>1&&s[l-1]=='0')l--;
		while(r<n&&s[r+1]=='0')r++;
		if(l==1||r==n)break;
		--l,++r;
		if(s[r+1]=='1')add(l+2,l+1,r),r++;
		else if(s[l-1]=='1')add(r-2,r-1,l),l--;
		else if(r==n)add(l+2,l+1,r);
		else if(l==1)add(r-2,r-1,l);
		else{
			int x=l-1,y=r+1;
			while(s[x]=='0')x--;
			while(s[y]=='0')y++;
			if(x)add(l+2,l+1,x+2,x+1,r-1),l=x;
			else if(y<=n)add(r-2,r-1,y-2,y-1,l+1),r=y;
			else add(l+2,l+1,2,r-1,1),r=n,l=1;
		}
	}
	int m=k;
	if(l>1)reverse(s+1,s+n+1),r=n-l+1;
	while(r<n){
		if(s[r+1]=='0')r++;
		else if(s[r+2]!='1')add(r-1,r),r++;
		else if(s[r+3]!='1')add((r==2?1:2),r+1,1),r+=2;
		else add(r+2),r+=3;
	}
	if(l>1){
		for(int i=m+1;i<=k;i++){
			a[i]=n+1-a[i];
		}
	}printf("%lld\n",k);
	for(int i=k;i;i--)printf("%lld%c",a[i],i==1?'\n':' ');
	if(!k)printf("\n");
}
signed main(){
	int T;scanf("%lld",&T);
	while(T--){
		sv();
	}
	return 0;
}