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
const int maxn=1e5+5;
char res[maxn];

int find(int n){
	println((n+1)/2);
	for(int i=1;i<=(n+1)/2;i++)
		printsp(i),println(i+(n+1)/2-1);
	cin>>(res+1);
	int flag=1;
	for(int i=1;i<=(n+1)/2;i++)
		if(res[i]=='1') flag=0;
	if(flag==1) return -1;
	if(res[1]=='1'){
		int pos=1;
		while(res[pos]=='1') pos++;
		return pos-1;
	}
	for(int i=2;i<=(n+1)/2;i++)
		if(res[i]=='1')
			return (i+(n+1)/2-1);
//	cout<<"???\n";
}
signed main(){
	int n=read();
	if(n%2==0){
		int ans=find(n-1);
		if(ans==-1) println(n);
		else println(ans);
	}else{
		int ans=find(n);
		println(ans);
	}
	return 0;
}