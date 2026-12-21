#include<bits/stdc++.h>
using namespace std;
#define mod 1000000007
#define int long long
int read(){
	int a=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-'){
			f=-1;
		}
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		a=(a<<1)+(a<<3)+(c-'0');
		c=getchar();
	}
	return a*f;
}
void write(int x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9){
		write(x/10);
	}
	putchar(x%10+'0');
}

int n,ans;
int a[2000005];
vector<int> s[2000005];
int f1[2000005],f2[2000005]; 

void dfs(int x,int fa){
	ans+=abs(a[x]);
	for(int i=0;i<s[x].size();i++){
		int to=s[x][i]; 
		if(to==fa) continue;
		dfs(to,x); 
		if(a[x]*a[to]>0){
			ans-=min(abs(a[x]),abs(a[to]));
		}
	}
	
}

signed main(){
	int T=read(); 
	while(T--){
		n=read(); ans=0;
		for(int i=1;i<=n;i++) a[i]=read(),s[i].clear();
		for(int i=1;i<n;i++){
			int x=read(); int y=read();
			s[x].push_back(y);
			s[y].push_back(x);
		}
		dfs(1,0);
		write(ans);
		putchar('\n');
	}
	
	
	return 0;
}
