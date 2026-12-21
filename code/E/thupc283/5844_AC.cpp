#include<bits/stdc++.h>
//#define int long long
#define fr for

using namespace std;
inline int read(){
	int x=0,f=0;char ch=getchar();
	while(ch<'0'||ch>'9'){
		f|=ch=='-';
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return f?-x:x;
}
const int N=2e5+7;
/*
似乎是，简单题

首先注意到 2^3=8

也就是极有可能 log 次询问

 二进制分组？
 
  似乎不彳亍
  
注意到 4=8/2

 
*/

int d[N];
char s[N];
void solve(){
	int n=read();
	cout<<((n+1)/2)<<'\n';
	fr(int i=1;i<=(n)/2+(n&1);i++)printf("%d %d\n",i+1,min(n,i+(n+1)/2));
	fflush(stdout);
	scanf("%s",s+1);
	int fis=0,las=0;
	fr(int i=1;i<=(n)/2+(n&1);i++){
		
		if(s[i]=='1'){
			las=i;
		}
	}
	fr(int i=(n)/2+(n&1);i>=1;i--){
		if(s[i]=='1'){
			fis=i;
		}
	}
	cerr<<fis<<' '<<las<<"!!!\n";
	if(!fis){
		cout<<1<<endl;
		return;
	}
	
	if(s[1]=='1'){
		int cur=1;
		while(s[cur]=='1'&&cur<=(n+1)/2)cur++;
		cout<<cur<<endl;
	}
	else{
		int cur=1;
		while(s[cur]=='0'&&cur<=(n+1)/2)cur++;
		cout<<cur+(n+1)/2<<endl;
	}
}
signed main(){
	solve();

	return 0;
}

