#include<bits/stdc++.h>
#include<algorithm>
#define sz size
#define pb push_back
#define bg begin
#define ed end
#define pc putchar
#define ft first
#define sc second
#define mkp make_pair
#define pii pair<int,int>
#define dbg(x) cerr<<#x<<"="<<x<<'\n';
//#define int long long
//#define getchar getchar_unlocked
//#define putchar putchar_unlocked
typedef long long lli;
typedef double lf;
using namespace std;
inline int read()
{
	int x=0,f=1;char ch=getchar();
	while (!isdigit(ch)){if (ch=='-') f=-1;ch=getchar();}
	while (isdigit(ch)){x=x*10+ch-48;ch=getchar();}
	return x*f;
}
inline void write(int x)
{
	if(x<0){x=~(x-1);putchar('-');}
	if(x>9)write(x/10);
	putchar(x%10+48);
}
const int N=1e5+5;
pii q[N];
bool hv[N];
bool sum[N];
string v;
int cnt=0;
signed main()
{
    ios::sync_with_stdio(0);
 	cin.tie(0),cout.tie(0);
 	int n;
 	cin>>n;
 	int len=n/2+1;
 	for(int i=1;i+len-1<=n;i++)
 		q[++cnt].ft=i,q[cnt].sc=i+len-1;
 	cout<<cnt<<endl;
 	for(int i=1;i<=cnt;i++)
 		cout<<q[i].ft<<" "<<q[i].sc<<endl;
 	cin>>v;
 	for(int i=0;i<cnt;i++)
 		hv[i+1]=v[i]-'0';
 	for(int i=cnt;i>=1;i--)
 		sum[i]=sum[i+1]|hv[i];
 	for(int i=1;i<=cnt;i++)
 		if(sum[i+1]==0&&i+1!=cnt+1)cout<<i,exit(0);
	for(int i=cnt;i<=n;i++)
		if(hv[i-cnt])cout<<i,exit(0);
	return 0;
}
/*
8

*/
