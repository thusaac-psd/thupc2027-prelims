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
inline void out(int x){
	printf("%d",x);
	cout<<endl;
}
void sol(){
	scanf("%d",&n);
	int k=(n+1)/2;
	printf("%d",k);
	cout<<endl;
	for(int i=1;i<=k;i++){
		printf("%d %d",i,i+k-1);
		cout<<endl;
	}
	scanf("%s",s+1);
	if(s[1]=='1'&&s[k]=='1') return out(k);
	if(s[k]=='0'){
		for(int i=k;i;i--){
			if(s[i]=='1') return out(i);
		}	
	}
	if(s[1]=='0'){
		for(int i=1;i<=k;i++){
			if(s[i]=='1') return out(i+k-1);
		}
	}
	out(n);
}
int main(){
	//freopen("hub.in","r",stdin);
    //freopen("hub.out","w",stdout);
	int T=1;
	//scanf("%d",&T);
	while(T--) sol();
	return 0;
}
