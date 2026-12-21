#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef vector<int> vi;
#define mp make_pair
#define pb push_back
#define fi first
#define se second
inline int read()
{
	int x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c^48);c=getchar();}
	return x*f;
}
const int N=1e6+10;
char a[N],b[N];
int cnt[N];
vector<int> ans;
void sol()
{
	for(int i=0;i<26;i++)cnt[i]=0;
	scanf("%s%s",a+1,b+1);
	int n=strlen(a+1),m=strlen(b+1);
	for(int i=1;i<=n;i++)cnt[a[i]-'a']^=1;
	for(int i=1;i<=m;i++)cnt[b[i]-'a']^=1;
	for(int i=0;i<26;i++)if(cnt[i]){ans.pb(0);return;}
	ans.pb(1);
}
int main()
{
	int T=read();
	while(T--)sol();
	for(auto x:ans)printf("%d",x); 
	return 0;
}