//#pragma GCC optimize(3)
#include<bits/stdc++.h>
using namespace std;
typedef double db;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
#define bcnt __builtin_popcount
const int inf=1e9+7;
const int N=1e6+5;
const int mod=998244353;
//const int mod=1e9+7;
int n,m,a[N];
char s[N];
vector<int> g[N];
void sol(){
	scanf("%d%d",&n,&m);
	if(m==0){
		if(n==1){
			puts("0");
			return;
		}
		int k=(n+1)/2;
		printf("%d\n",k);
		for(int i=1;i<=k;i++){
			printf("%d %d\n",i,i+k-1);
		}
	}
}
int main(){
	//freopen("hub.in","r",stdin);
    //freopen("hub.out","w",stdout);
	int T=1;
	scanf("%d",&T);
	while(T--) sol();
	return 0;
}
 