#include<map>
#include<set>
#include<ctime>
#include<cmath>
#include<queue>
#include<bitset>
#include<cstdio>
#include<vector>
#include<random>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#define ll long long
using namespace std;
#define I ll
#define her1 20081214
#define IV void
#define cht 998244353
#define ld long double
#define Aestas16 392699
#define ull unsigned long long
#define cp(x,y)memcpy(x,y,sizeof y)
#define mem(x,val)memset(x,val,sizeof x)
#define D(i,j,n)for(register int i=j;i>=n;i--)
#define E(i,now)for(register int i=first[now];i;i=e[i].nxt)
#define F(i,j,n)for(register int i=j;i<=n;i++)
#define DL(i,j,n)for(register i64 i=j;i>=n;i--)
#define EL(i,now)for(register i64 i=first[now];i;i=e[i].nxt)
#define FL(i,j,n)for(register i64 i=j;i<=n;i++)
//#define D(i,j,n)for(int i=j;i>=n;i--)
//#define E(i,now)for(int i=first[now];i;i=e[i].nxt)
//#define F(i,j,n)for(int i=j;i<=n;i++)
//#define DL(i,j,n)for(register ll i=j;i>=n;i--)
//#define EL(i,now)for(register ll i=first[now];i;i=e[i].nxt)
//#define FL(i,j,n)for(register ll i=j;i<=n;i++)
ll read(){
	ll ans=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')ans=ans*10+c-'0',c=getchar();
	return ans*f;
}
#undef ll
#include "assert.h"
mt19937_64 rnd(her1);
#include "functional"
using i64 = long long;
const int maxn = 1e6+5;
#define vi vector<i64>
i64 n;string s;
// vi solve(string s){
	
// 	return a;
// }
IV solve(){
	n=read();cin>>s;
	vector<i64>a,b;
	auto work=[&](i64 m,i64 x,i64 d){
		for(int i=0;i<m;){
			i64 p=x+i*d,q=x+(n-1)*d;
			if(s[p]=='0'){
				i++;
				continue;
			}
			if(n-i==2){
				a.push_back(q);
				break;
			}
			if(n-i==4&&s[p+d]=='1'){
				a.insert(a.end(),{q,p+d});
				if(s[q]=='0')a.push_back(q);
				break;
			}
			a.push_back(p+d);
			if(i+1==m||s[p+d]=='0')a.push_back(p+2*d),i+=2;
			else{
				if(i+2==m||s[p+2*d]=='0')
					a.insert(a.end(),{q,q-d});
				i+=3;
			}
		}
	};
	if(s[n-1]==s[n-2])work(n,0,1);
	else if(s[0]==s[1])work(n,n-1,-1);
	else{
		i64 k=0;
		while(k+2<n&&(s[k]!=s[k+1]||s[k]!=s[k+2]))
			k++;
		if(k+2>=n){
			puts("-1");
			return;
		}
		if(s[k]=='1')b.push_back(k+1);
		i64 l=k-1,r=k+3;
		while(1){
			while(l>=0&&s[l]=='0')l--;
			while(r<n&&s[r]=='0')r++;
			if(l<0||r>=n){
				if(l>=0)work(l+1,0,1);
				if(r<n)work(n-r,n-1,-1);
				break;
			}
			if(l>=2&&s[l-1]=='1'&&s[l-2]=='1')b.push_back(l-1),l-=3;
			else if(r+2<n&&s[r+1]=='1'&&s[r+2]=='1')b.push_back(r+1),r+=3;
			else if(l&&s[l-1]=='1')b.insert(b.end(),{r-2,r-1,l}),l-=2,r++;
			else if(r+1<n&&s[r+1]=='1')b.insert(b.end(),{l+2,l+1,r}),l--,r+=2;
			else{
				i64 i=l-1,j=r+1;
				while(i>=0&&s[i]=='0')i--;
				while(j<n&&s[j]=='0')j++;
				if(i>=0)b.insert(b.end(),{l+2,l+1,i+2,i+1,r-1}),l=i-1,r++;
				else if(j<n)b.insert(b.end(),{r-2,r-1,j-2,j-1,l+1}),r=j+1,l--;
				else{
					if(!l)a={0,r-1,r-2};
					else if(r==n-1)a={r,l+1,l+2};
					else a={0,r-1,1,2,3};
					break;
				}
			}
		}
	}
	a.insert(a.end(),b.rbegin(),b.rend());	
	printf("%lld\n",(i64)a.size());
	for(auto x:a)printf("%lld ",x+1);puts("");
}
int main(){
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);

	i64 T=read();
	while(T--)solve();
	return 0;
}