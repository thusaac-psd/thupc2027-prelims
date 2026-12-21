#include <iostream>
#include <algorithm>
#include<cmath>
#include<cstring>
#include<cstdio>
#include<cstdlib>
#include<vector>
#include<cassert>
#include<set>
#define sqr(x) ((x)*(x))
#define fz1(i,n) for ((i)=1;(i)<=(n);(i)++)
#define fd1(i,n) for ((i)=(n);(i)>=1;(i)--)
#define fz0g(i,n) for ((i)=0;(i)<=(n);(i)++)
#define fd0g(i,n) for ((i)=(n);(i)>=0;(i)--)
#define fz0k(i,n) for ((i)=0;(i)<(n);(i)++)
#define fd0k(i,n) for ((i)=(((long long)(n))-1);(i)>=0;(i)--)
#define fz(i,x,y) for ((i)=(x);(i)<=(y);(i)++)
#define fd(i,y,x) for ((i)=(y);(i)>=(x);(i)--)
#define fzin fz1(i,n)
#define fzim fz1(i,m)
#define fzjn fz1(j,n)
#define fzjm fz1(j,m)
#define ff(c,itr) for (__typeof((c).begin()) itr=(c).begin();itr!=(c).end();++itr)
#define pb push_back
#define mk make_pair
#define rdst(st,len){static char ss[len];scanf(" %s",ss);(st)=ss;}
#define spln(i,n) (i==n?'\n':' ')
#define fac_init(n){fac[0]=fac[1]=inv[1]=fi[0]=fi[1]=1;fz(i,2,n){fac[i]=1ll*fac[i-1]*i%mod;inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;fi[i]=1ll*fi[i-1]*inv[i]%mod;}}
using namespace std;
typedef long long i64;
typedef long double f80;
typedef unsigned int u32;
typedef unsigned long long u64;
inline void read(int &x)
{
	char c;int f=1;
	while(!isdigit(c=getchar()))if(c=='-')f=-1;
	x=(c&15);while(isdigit(c=getchar()))x=(x<<1)+(x<<3)+(c&15);
	x*=f;
}
int n,m,i,j,rv;
int a[300005],b[300005];
set<int> s[2];
vector<int> ans;
int prev(int x)
{
	return *(--s[a[x]].lower_bound(x));
}
int succ(int x)
{
	return *(s[a[x]].upper_bound(x));
}
void rev()
{
	rv^=1;int i;
	reverse(a+1,a+n+1);
	s[0].clear();s[1].clear();
	s[0].insert(0);s[1].insert(0);
	s[0].insert(n+1);s[1].insert(n+1);
	fz1(i,n)s[a[i]].insert(i);
	fz0k(i,ans.size())ans[i]=n+1-ans[i];
}
void flip(int x)
{
	s[a[x]].erase(x);
	a[x]^=1;
	s[a[x]].insert(x);
}
void flip(int x,int y,int z)
{
	ans.push_back(y);
	if(1<=x&&x<=n)flip(x);
	if(1<=y&&y<=n)flip(y);else assert(1064==822);
	if(1<=z&&z<=n)flip(z);
}
void solve(int l,int r)
{
	while(l>1&&a[l-1]==a[l])l--;
	while(r<n&&a[r+1]==a[r])r++;
	if(l==1&&r==n&&a[l]==0){
		puts("0");puts("");return;
	}
	if(a[l]==1){
		if(r==l+1){
			if(l==1) flip(0,l,l+1),r=l+1; 
			else assert(r==n),flip(r-1,r,n+1),l=r-1;
		}
		else flip(l,l+1,l+2),r=l+2;
		
	}
	while(l>1||r<n){
		while(l>1&&a[l-1]==0)l--;
		while(r<n&&a[r+1]==0)r++;
		if(l==1&&r==n)break;
		if(l>=3){
			if(l==3&&a[l-1]==1&&a[l-2]==1){
				flip(0,1,2);l=1;continue;
			}
			if(a[l-1]==1&&a[l-2]==1&&a[l-3]==1){
				flip(l-3,l-2,l-1);l-=3;continue;
			}
		}
		if(r<=n-2){
			if(r==n-2&&a[r+1]==1&&a[r+2]==1){
				flip(n-1,n,n+1);r=n;continue;
			}
			if(a[r+1]==1&&a[r+2]==1&&a[r+3]==1){
				flip(r+1,r+2,r+3);r+=3;continue;
			}
		}
		if(l!=1&&r==n) rev(),l=n-l+1,r=n-r+1,swap(l,r);
		if(l>1){
			if(l>n+1-r){
				if(l==2||a[l-2]!=1){
					flip(l,l+1,r);
					l+=2;r--;
				}
				else{
					flip(l,r-1,r);
					l++;r-=2;
				}
			}
			else{
				if(r==n-1||a[r+2]!=1){
					flip(l,r-1,r);
					l++;r-=2;
				}
				else{
					flip(l,l+1,r);
					l+=2;r--;
				}
			}
		}
		else{
			if(r==n-1||a[r+2]==0) flip(0,r-1,r),r-=2;
			else{
				flip(0,1,r);
				flip(r,r+1,r+2);
				l++;r+=2;
			}
		}
	}
	if(rv)rev();
	fz1(i,n)assert(a[i]==0);
	printf("%d\n",(int)ans.size());
	reverse(ans.begin(),ans.end());
	fz0k(i,ans.size())printf("%d ",ans[i]);puts("");
	
	assert(ans.size()<n);
	fz0k(i,ans.size()){
		int x=prev(ans[i]),y=ans[i],z=succ(ans[i]);
		if(1<=x&&x<=n)flip(x);
		if(1<=y&&y<=n)flip(y);else assert(1064==822);
		if(1<=z&&z<=n)flip(z);
	}
	fz1(i,n)assert(a[i]==b[i]);
}
void solve()
{
	read(n);rv=0;ans.clear();
	fz1(i,n){
		char c;while(!isdigit(c=getchar()));
		b[i]=a[i]=(c&1);
	}
	
	s[0].clear();s[1].clear();
	s[0].insert(0);s[1].insert(0);
	s[0].insert(n+1);s[1].insert(n+1);
	fz1(i,n)s[a[i]].insert(i);
	
	if(a[1]==a[2]){solve(1,2);return;}
	if(a[n-1]==a[n]){solve(n-1,n);return;}
	fz(i,2,n-3)if(a[i]==a[i+1]&&a[i+1]==a[i+2]){
		solve(i,i+2);return;
	}
	puts("-1");
}
int main()
{
	int t=1;read(t);
	while(t--)solve();
	return 0;
}