#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
#define pii pair<int,int>
#define fr first
#define sc second
#define mkp make_pair
#define gtc getchar
#define ptc putchar
#define dbug puts("owo");
#define lsrt rt<<1
#define rsrt rt<<1|1
#define root 1,1,n
ll read(){
	ll x=0,f=1;char ch=gtc();
	while(ch<48||ch>57) {if(ch=='-') f=-1; ch=gtc();}
	while(ch>=48&&ch<=57) x=x*10+ch-48,ch=gtc();
	return x*f;
}
void write(ll x){
	if(x<0) x=-x,ptc('-');
	if(x>9) write(x/10);
	ptc(x%10+'0');
}
inline void printsp(ll x){write(x),ptc(' ');}
inline void println(ll x){write(x),ptc('\n');}
const int maxn=2e5+5;


signed main(){
	puts("Mirror");
	
	return 0;
}