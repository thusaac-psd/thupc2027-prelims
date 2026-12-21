#include<bits/stdc++.h>
#define int long long
#define lint __int128
#define double long double
#define pii pair<int,int>
#define pb push_back
#define mkp make_pair
#define fi first
#define se second

const int N=1e5+10;

using namespace std;

int T;

int n;

int f[N];

inline int read(){
	int ret=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')ret=ret*10+(ch&15),ch=getchar();
	return ret*f;
}

inline int read1(){
	char ch=getchar();
	while(ch!='0'&&ch!='1')ch=getchar();
	return ch=='1';
}

void _solve(){
	n=read();
	int m=(n+1)/2,len=n/2;
	printf("%lld\n",m);
	cout.flush();
	for(int i=1;i<=m;i++){
		printf("%lld %lld\n",i,i+len-1);
		cout.flush();
	}
	for(int i=1;i<=m;i++)f[i]=read1();
	if(f[1]){
		for(int i=2;i<=m;i++){
			if(!f[i]){
				printf("%lld\n",i-1);
				cout.flush();
				return;
			}
		}
	}else{
		for(int i=2;i<=m;i++){
			if(f[i]){
				printf("%lld\n",i+len-1);
				cout.flush();
				return;
			}
		}
	}
	if(f[1])printf("%lld\n",n/2);
	else printf("%lld\n",n);
	cout.flush();
}


signed main(){
	T=1;
	while(T--)_solve();
	return 0;
}


/*


*/