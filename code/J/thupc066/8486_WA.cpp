#include<bits/stdc++.h>
using namespace std;
int T,n,l,r,p,m;
string s;
vector<int>g,ans;
void operate(int a,int b,int c){
	if(a>b)swap(a,b);
	if(b>c)swap(b,c);
	if(a>b)swap(a,b);
	if(a>=1&&a<=n)s[a]^=1;
	if(b>=1&&b<=n)s[b]^=1;
	if(c>=1&&c<=n)s[c]^=1;
	ans.push_back(b);
}
void work(){
	//cout<<l<<" "<<r<<"\n";
	if(l-2>=0&&g[l-2]==g[l-1]-1&&g[l-1]==g[l]-1){operate(g[l]-2,g[l]-1,g[l]);l=max(l-3,0);return;}
	if(r+2<m&&g[r+2]==g[r+1]+1&&g[r+1]==g[r]+1){operate(g[r],g[r]+1,g[r]+2);r=min(r+3,m-1);return;}
	if(!l&&(g[r+1]!=g[r]+1||r==m-2)){
		operate(0,g[r]-2,g[r]-1);
		operate(g[r]-2,g[r]-1,g[r]);
		r=min(r+1,m-1);return;
	}
	if(r==m-1&&(g[l]!=g[l-1]+1||l==1)){
		operate(g[l]+1,g[l]+2,n+1);
		operate(g[l],g[l]+1,g[l]+2);
		l=max(l-1,0);return;
	}
	if(l-1>=0&&g[l-1]==g[l]-1){
		operate(g[l]+1,g[r]-2,g[r]-1);
		operate(g[l]-1,g[l],g[l]+1);
		operate(g[r]-2,g[r]-1,g[r]);
		l=max(l-2,0);r=min(r+1,m-1);return;
	}
	if(r+1<m&&g[r+1]==g[r]+1){
		operate(g[l]+1,g[l]+2,g[r]-1);
		operate(g[l],g[l]+1,g[l]+2);
		operate(g[r]-1,g[r],g[r]+1);
		l=max(l-1,0);r=min(r+2,m-1);return;
	}
	if(l-1>=0){
		operate(g[l]+1,g[l]+2,g[r]-1);
		operate(g[l],g[l]+1,g[l]+2);
		operate(g[l-1]+1,g[l-1]+2,g[r]-2);
		operate(g[l-1],g[l-1]+1,g[l-1]+2);
		operate(g[r]-2,g[r]-1,g[r]);
		l=max(l-2,0);r=min(r+1,m-1);return;
	}
	if(r+1<m){
		operate(g[l]+1,g[r]-2,g[r]-1);
		operate(g[r]-2,g[r]-1,g[r]);
		operate(g[l]+2,g[r+1]-2,g[r+1]-1);
		operate(g[r+1]-2,g[r+1]-1,g[r+1]);
		operate(g[l],g[l]+1,g[l]+2);
		l=max(l-1,0);r=min(r+2,m-1);return;
	}
}
int main(){
	cin>>T;
	while(T--){
		cin>>n>>s;s="?"+s+"?";
		g.clear();ans.clear();p=0;
		for(int i=1;i<=n;i++)if(s[i-1]!='1'&&s[i]!='1'&&s[i+1]!='1'&&!p)p=i;
		for(int i=2;i<=n;i++)if(s[i-1]!='0'&&s[i]!='0'&&s[i+1]!='0'&&!p){operate(i-1,i,i+1);p=i;}
		if(s[0]!='0'&&s[1]!='0'&&s[2]!='0'&&!p){operate(0,1,2);p=1;}
		if(!p){cout<<"-1\n";continue;}
		//cout<<p<<"\n";
		g.push_back(0);
		for(int i=1;i<=n;i++)if(s[i]=='1')g.push_back(i);
		g.push_back(n+1);
		l=-1;r=m=g.size();
		for(int i=0;i<m;i++)if(g[i]<p)l=i;
		for(int i=m-1;i>=0;i--)if(g[i]>p)r=i;
		while(l>=1||r<m-1)work();
		cout<<ans.size()<<"\n";
		reverse(ans.begin(),ans.end());
		for(int i=0;i<ans.size();i++)cout<<ans[i]<<" ";cout<<"\n";
		assert(ans.size()<=n-1);
	}
}