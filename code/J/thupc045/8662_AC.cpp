#include<bits/stdc++.h>
using namespace std;
const int N=300005;
int T,n,s[N],ss[N];
int ans,pos[N];
void upd(int l,int x,int r)
{
	ans++;
	pos[ans]=x;
	s[l]^=1,s[r]^=1,s[x]^=1;
	assert(ans<=n);
}
void work(int x)
{
	if(s[x]==1) upd(x,x+1,x+2);
	int l=x,r=x+2;
	while(l!=1||r!=n)
	{
//		printf("%d %d:\n",l,r);
//		for(int i=1;i<=n;i++) printf("%d",s[i]);
//		printf("\n");
		if(l>1&&s[l-1]==0){l--;continue;}
		if(r<n&&s[r+1]==0){r++;continue;}
		if(l>3&&s[l-1]==1&&s[l-2]==1&&s[l-3]==1){upd(l-3,l-2,l-1);continue;}
		if(r<n-2&&s[r+1]==1&&s[r+2]==1&&s[r+3]==1){upd(r+1,r+2,r+3);continue;}
		if(l>2&&s[l-1]==1&&s[l-2]==1)
		{
			if(l==3) upd(0,1,2);
			else if(r==n) upd(l,r-1,r),upd(r-1,r,n+1),upd(l-2,l-1,l);
			else upd(l,r-1,r),upd(l-2,l-1,l),upd(r-1,r,r+1);
			continue;
		}
		if(r<n-1&&s[r+1]==1&&s[r+2]==1)
		{
			if(r==n-2) upd(n-1,n,n+1);
			else if(l==1) upd(l,l+1,r),upd(0,l,l+1),upd(r,r+1,r+2);
			else upd(l,l+1,r),upd(r,r+1,r+2),upd(l-1,l,l+1);
			continue;
		}
		if(l>1&&s[l-1]==1&&r<n&&s[r+1]==1)
		{
			if(l!=2){upd(l,l+1,r),r--,upd(l-1,l,l+1);continue;}
			if(r!=n-1){upd(l,r-1,r),l++,upd(r-1,r,r+1);continue;}
		}
		if(l>1&&s[l-1]==1)
		{
			if(r==n) upd(l,l+1,n+1),upd(l-1,l,l+1);
			else upd(l,l+1,r),r--,upd(l-1,l,l+1);
			continue;
		}
		if(r<n&&s[r+1]==1)
		{
			if(l==1) upd(0,r-1,r),upd(r-1,r,r+1);
			else upd(l,r-1,r),l++,upd(r-1,r,r+1);
			continue;
		}
	}
}
void workkk(int x)
{
	if(s[x]==1&&n>4)
	{
		if(x==1&&s[4]==1) x=2;
		if(x==n-2&&s[n-3]==1) x=n-3;
	}
	if(s[x]==1) upd(x,x+1,x+2);
	int l=x,r=x+2;
	while(l!=1||r!=n)
	{
//		printf("%d %d:\n",l,r);
//		for(int i=1;i<=n;i++) printf("%d",s[i]);
//		printf("\n");
		if(l>1&&s[l-1]==0){l--;continue;}
		if(r<n&&s[r+1]==0){r++;continue;}
		if(l>3&&s[l-1]==1&&s[l-2]==1&&s[l-3]==1){upd(l-3,l-2,l-1);continue;}
		if(r<n-2&&s[r+1]==1&&s[r+2]==1&&s[r+3]==1){upd(r+1,r+2,r+3);continue;}
		if(l>2&&s[l-1]==1&&s[l-2]==1)
		{
			if(l==3) upd(0,1,2);
			else if(r==n) upd(l,r-1,r),upd(r-1,r,n+1),upd(l-2,l-1,l);
			else upd(l,r-1,r),upd(l-2,l-1,l),upd(r-1,r,r+1);
			continue;
		}
		if(r<n-1&&s[r+1]==1&&s[r+2]==1)
		{
			if(r==n-2) upd(n-1,n,n+1);
			else if(l==1) upd(l,l+1,r),upd(0,l,l+1),upd(r,r+1,r+2);
			else upd(l,l+1,r),upd(r,r+1,r+2),upd(l-1,l,l+1);
			continue;
		}
		if(l>1&&s[l-1]==1&&r<n&&s[r+1]==1)
		{
			if(l!=2){upd(l,l+1,r),r--,upd(l-1,l,l+1);continue;}
			if(r!=n-1){upd(l,r-1,r),l++,upd(r-1,r,r+1);continue;}
		}
		if(l>1&&s[l-1]==1)
		{
			if(r==n) upd(l,l+1,n+1),upd(l-1,l,l+1);
			else upd(l,l+1,r),r--,upd(l-1,l,l+1);
			continue;
		}
		if(r<n&&s[r+1]==1)
		{
			if(l==1) upd(0,r-1,r),upd(r-1,r,r+1);
			else upd(l,r-1,r),l++,upd(r-1,r,r+1);
			continue;
		}
	}
}
void work2(int p)
{
	int l=p-1,r=p+1;
	while(l>=1&&s[l]!=s[p]) l--;
	while(r<=n&&s[r]!=s[p]) r++;
	s[l]^=1,s[p]^=1,s[r]^=1;
}
bool check()
{
	for(int i=ans;i>=1;i--) work2(pos[i]);
	for(int i=1;i<=n;i++) if(ss[i]!=s[i]) return false;
	return true;
}
int main()
{
	// freopen("J.in","r",stdin);
	scanf("%d",&T);
	while(T--)
	{
		ans=0;
		scanf("%d",&n);
		for(int i=1;i<=n;i++) scanf("%1d",&s[i]);
		for(int i=1;i<=n;i++) ss[i]=s[i];
//		for(int i=1;i<=n;i++) printf("%d",s[i]),ss[i]=s[i];
//		printf("\n");
		bool flg=0;
		for(int i=1;i<=n-2;i++) if(s[i]==s[i+1]&&s[i+1]==s[i+2]){flg=1;work(i);break;}
		if(!flg&&s[1]==s[2]&&s[1]==1) flg=1,upd(0,1,2),work(1);
		if(!flg&&s[n]==s[n-1]&&s[n]==1) flg=1,upd(n-1,n,n+1),work(n-2);
		if(!flg&&s[1]==s[2]) flg=1,upd(0,1,2),work(1);
		if(!flg&&s[n]==s[n-1]) flg=1,upd(n-1,n,n+1),work(n-2);
		if(flg&&ans==n)
		{
			flg=0;ans=0;
			for(int i=1;i<=n;i++) s[i]=ss[i];
			if(!flg&&s[1]==s[2]) flg=1,upd(0,1,2),workkk(1);
			if(!flg&&s[n]==s[n-1]) flg=1,upd(n-1,n,n+1),workkk(n-2);
		}
		if(flg&&ans==n)
		{
			for(int i=1;i<=n;i++) printf("%d",ss[i]);
			printf("\n");
			assert(0);
		}
		if(!flg||ans>=n){printf("-1\n");continue;}
		printf("%d\n",ans);
		for(int i=ans;i>=1;i--) printf("%d ",pos[i]);
		printf("\n");
//		assert(check());
	}
}
/*
3
3
000
3
010
5
10100
*/