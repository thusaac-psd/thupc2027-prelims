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
	f1[x]=0; f2[x]=0; int m1=0,m2=0; int flag1=1,flag2=1;
	for(int i=0;i<s[x].size();i++){
		int to=s[x][i]; 
		if(to==fa) continue;
		dfs(to,x); 
		m1=max(m1,f1[to]);
		m2=max(m2,f2[to]);
	}
	for(int i=0;i<s[x].size();i++){
		int to=s[x][i]; 
		if(to==fa) continue;
		if(flag1==0||m1!=f1[to]) f1[x]=max(f1[x],f1[to]);
		if(flag2==0||m2!=f2[to]) f2[x]=max(f2[x],f2[to]);
		if(m1==f1[to]) flag1=0; if(m2==f2[to]) flag2=0;
	}
	m1=m1-f1[x]; m2=m2-f2[x]; 
	ans+=m1+m2;
	int res=a[x]-f1[x]+f2[x];
	if(res>0){
		f1[x]+=res;
		ans-=min(m1,res);
	} else{
		f2[x]-=res;
		ans-=min(m2,-res);
	}
//	cout<<"!"<<x<<" "<<f1[x]<<" "<<f2[x]<<endl;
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
		write(ans+f1[1]+f2[1]);
		putchar('\n');
	}
	
	
	return 0;
}
