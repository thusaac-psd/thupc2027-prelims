#include<bits/stdc++.h>
using namespace std;
int T,n,l,r,p,m;
string s,t,x;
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
	if(!l&&(g[r+1]!=g[r]+1||r==m-2||g[r]<=3)){
		operate(0,g[r]-2,g[r]-1);
		operate(g[r]-2,g[r]-1,g[r]);
		r=min(r+1,m-1);return;
	}
	if(r==m-1&&(g[l]!=g[l-1]+1||l==1||g[l]>=n-2)){
		operate(g[l]+1,g[l]+2,n+1);
		operate(g[l],g[l]+1,g[l]+2);
		l=max(l-1,0);return;
	}
	bool flg1=(l-1>=0&&g[l-1]==g[l]-1),flg2=(r+1<m&&g[r+1]==g[r]+1);
	if(flg1&&(!flg2||r==m-2)){
		operate(g[l]+1,g[r]-2,g[r]-1);
		operate(g[l]-1,g[l],g[l]+1);
		operate(g[r]-2,g[r]-1,g[r]);
		l=max(l-2,0);r=min(r+1,m-1);return;
	}
	if(flg2){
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

//bool check(){
//	if(ans.size()>n-1)return 0;
//	x=" ";t=" "+t;
//	for(int i=0;i<n;i++)x+='0';
//	for(int i=0;i<ans.size();i++){
//		p=ans[i];
//		for(int j=p-1;j>=1;j--){
//			if(x[j]==x[p]){
//				x[j]^=1;
//				break;
//			}
//		}
//		for(int j=p+1;j<=n;j++){
//			if(x[j]==x[p]){
//				x[j]^=1;
//				break;
//			}
//		}x[p]^=1;
//	}return x==t;
//}

int main(){
	//freopen("make.in","r",stdin);
	//freopen("res.out","w",stdout);
	cin>>T;
	while(T--){
		cin>>n>>s;/*t=s;*/s="?"+s+"?";
		g.clear();ans.clear();p=0;
		if(n>=6){
			if(s[1]=='0'&&s[2]=='0'&&s[3]=='1'&&s[4]=='1'&&s[5]=='0'&&s[6]=='1'){operate(0,1,2);operate(2,3,4);}
			if(s[n]=='0'&&s[n-1]=='0'&&s[n-2]=='1'&&s[n-3]=='1'&&s[n-4]=='0'&&s[n-5]=='1'){operate(n-1,n,n+1);operate(n-3,n-2,n-1);}
		}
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
		//if(!check())cerr<<t<<"\n";
	}
}/*
1
9
001101101
*/