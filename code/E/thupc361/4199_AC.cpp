#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define mkp make_pair
#define ll long long
const int N=1e5+5,inf=1e9;
int n,p[N],m;
char s[N];
vector<pair<int,int> >ans;
ll cc[N];
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++)p[++m]=i;
	if(m&1)p[++m]=n;ans.clear();
	for(int i=1;i<=m/2;i++)ans.pb(mkp(p[i]+1,p[i+m/2]));
	printf("%d\n",(int)ans.size());
	for(auto [l,r]:ans)printf("%d %d\n",l,r);
	fflush(stdout);
	scanf("%s",s);
	for(int i=0;i<ans.size();i++){
		auto [l,r]=ans[i];
		if(s[i]=='1')cc[l]++,cc[r+1]--;
		else cc[l]-=inf,cc[r+1]+=inf;
	}
	for(int i=1;i<=n;i++)cc[i]+=cc[i-1];
	ll mx=-1,p=0;
	for(int i=1;i<=n;i++)
		if(mx<cc[i])mx=cc[i],p=i;
	printf("%lld\n",p);fflush(stdout);
	// for(int p=1;p<=n;p++){
	// 	for(int c=1;c<=n;c++)cc[c]=0;
	// 	for(auto [l,r]:ans)
	// 		if(l<=p&&p<=r)for(int i=l;i<=r;i++)cc[i]++;
	// 		else{
	// 			for(int i=l;i<=r;i++)cc[i]=-inf;
	// 		}
	// 	int mx=-1,flg=0;
	// 	for(int i=1;i<=n;i++)
	// 		if(mx<cc[i])mx=cc[i],flg=1;
	// 		else if(mx==cc[i])flg=0;
	// 	if(!flg){
	// 		cout<<p<<"\n";
	// 		for(int i=1;i<=n;i++)cout<<cc[i]<<' ';cout<<"\n";
	// 	}
	// 	// i/f(!flg)puts("fuckyou");
	// }
}