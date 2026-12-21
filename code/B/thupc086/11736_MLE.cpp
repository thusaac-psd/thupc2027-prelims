#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mxn=1.5e7+10;
bool aaa;
int n,id;
unsigned short ch[mxn][26];
vector<unsigned short> G[mxn];
string s[150010];
unsigned short fail[mxn];
unsigned short len[mxn];
unsigned short pi[150010];
void ins(string s,int x){
	int p=0;
	for(int i=0;i<s.size();i++){
		int j=s[i]-'a';
		if(!ch[p][j])ch[p][j]=++id;
//		cout<<p<<" "<<ch[p][j]<<'\n';
		p=ch[p][j];
		len[p]=i+1;
	}
	pi[x]=p;
}
unsigned short q[mxn];
void build(){
	int l=1,r=0;
	for(int i=0;i<26;i++)if(ch[0][i])q[++r]=ch[0][i];
	while(l<=r){
		int x=q[l++];
		for(int i=0;i<26;i++){
			unsigned short &y=ch[x][i];
			if(!y)y=ch[fail[x]][i];
			else fail[y]=ch[fail[x]][i],q[++r]=y;
		}
	}
}
unsigned short dfn[mxn],low[mxn],tsp,cnt;
bitset<mxn> vis;
int stk[mxn],sti;
void tarjan(int x){
	dfn[x]=low[x]=++tsp;
	vis[x]=1;
	stk[++sti]=x;
	for(int y:G[x]){
		if(!dfn[y]){
			tarjan(y);
			low[x]=min(low[x],low[y]);
		}
		else if(vis[y])low[x]=min(low[x],dfn[y]);
	}
	if(dfn[x]==low[x]){
		cnt++;
		int p=-1;
		while(p!=x){
			p=stk[sti--];
			low[p]=cnt;
			vis[p]=0;
		}
	}
}
unsigned short gl[150010];
bool check(int v){
	for(int i=1;i<=n;i++)gl[i]=G[pi[i]].size(); 
	for(int i=1;i<=n;i++){
		int p=pi[i];
//		cout<<len[p]<<'\n';
		p=fail[p];
		while(len[p]>=v){
			G[pi[i]].push_back(p);
//			cout<<i<<" "<<pi[i]<<" "<<p<<" "<<len[p]<<'\n';
			if(!p)break;
			p=fail[p];
		}
	}
	tsp=cnt=0;
	for(int i=0;i<=id;i++)dfn[i]=0; 
	sti=0;
	for(int i=0;i<=id;i++)if(!dfn[i])tarjan(i);
	int fl=1;
	for(int i=2;i<=n;i++){
		if(low[pi[i]]!=low[pi[i-1]])fl=0;
	}
	for(int i=1;i<=n;i++)while(G[pi[i]].size()>gl[i])G[pi[i]].pop_back();
//	cout<<v<<" "<<fl<<'\n';
//	for(int i=1;i<=n;i++){
//		cout<<scc[pi[i]]<<" \n"[i==n];
//	}
	return fl;
}
bool bbb;
int main(){
//	cout<<(&bbb-&aaa)/1048576.0;
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>s[i];
		ins(s[i],i);
	}
	for(int i=0;i<=id;i++)for(int j=0;j<26;j++)if(ch[i][j]){
//		cout<<"e:"<<i<<" "<<ch[i][j]<<" "<<j<<'\n';
		G[i].push_back(ch[i][j]);
	}
	build();
	int l=0,r=n;
	while(l<r){
		int mid=(l+r+1)>>1;
		if(check(mid))l=mid;
		else r=mid-1;
	}
	cout<<l;
	return 0;
}
