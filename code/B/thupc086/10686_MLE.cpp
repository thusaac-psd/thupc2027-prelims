#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
bool aaa;
int n,id;

int ch[10000010][26];
vector<int> G[15000010];
string s[150010];
int fail[15000010],len[15000010],pi[150010];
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
void build(){
	queue<int> q;
	for(int i=0;i<26;i++)if(ch[0][i])q.push(ch[0][i]);
	while(!q.empty()){
		int x=q.front();
		q.pop();
		for(int i=0;i<26;i++){
			int &y=ch[x][i];
			if(!y)y=ch[fail[x]][i];
			else fail[y]=ch[fail[x]][i],q.push(y);
		}
	}
}
int dfn[15000010],low[15000010],scc[15000010],tsp,cnt,vis[15000010];
int stk[15000010],sti;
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
			scc[p]=cnt;
			vis[p]=0;
		}
	}
}
int gl[15000010];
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
		if(scc[pi[i]]!=scc[pi[i-1]])fl=0;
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
//	cout<<0;
	cout<<(&bbb-&aaa)/1048576.0;
	cin>>n;
	memset(ch,0,sizeof(ch));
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
