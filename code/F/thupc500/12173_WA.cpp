#include<cstdio>
#include<vector>
using namespace std;
#define N 100005
int t,n;
long long a[N],sum;
long long gcd(long long a,long long b){
	return b==0?a:gcd(b,a%b);
}
vector<int>num[60][40];
int main(){
	scanf("%d",&t);
	while(t--){
		sum=0;
		long long g=0;
		scanf("%d",&n);
		for(int c=0;c<n;c++) scanf("%lld",a+c),sum+=a[c],g=gcd(g,a[c]);
	}
}//能往左或者往下就直接走。有可能分叉。显然是假的所以没有写。