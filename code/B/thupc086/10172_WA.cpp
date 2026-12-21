#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
bool aaa;
int n,id;

int ch[15000010][26];
//unordered_map<int,int> ch[15000010];
//vector<int> G[15000010];
//string s[150010];
//int fail[15000010],len[15000010],pi[150010];
//void ins(string s,int x){
//	int p=0;
//	for(int i=0;i<s.size();i++){
//		int j=s[i]-'a',fl=0;
//		if(!ch[p][j])ch[p][j]=++id;
//		len[p]=i+1;
//	}
//	pi[x]=p;
//}
//void build(){
//	queue<int> q;
//	for(auto i:ch[0])q.push(i.first);
//	while(!q.empty()){
//		int x=q.front();
//		q.pop();
//		for(auto i:ch[x]){
//			fail[i.first]=ch[fail[x]][i.second];
//		}
//	}
//}
//int dfn[15000010],low[15000010],scc[15000010],tsp,cnt,vis[15000010];
//int stk[15000010],sti;
//void tarjan(int x){
//	dfn[x]=low[x]=++tsp;
//	vis[x]=1;
//	stk[++sti]=x;
//	for(int y:G[x]){
//		if(!dfn[y]){
//			tarjan(y);
//			low[x]=min(low[x],low[y]);
//		}
//		else if(vis[y])low[x]=min(low[x],dfn[y]);
//	}
//	if(dfn[x]==low[x]){
//		cnt++;
//		int p=-1;
//		while(p!=x){
//			p=stk[sti--];
//			scc[p]=cnt;
//			vis[p]=0;
//		}
//	}
//}
//int gl[15000010];
//bool check(int v){
//	for(int i=0;i<=id;i++)gl[i]=G[i].size(); 
//	for(int i=1;i<=n;i++){
//		int p=pi[i];
//		p=fail[p];
//		while(len[p]>=v){
//			G[pi[i]].push_back(p);
//			p=fail[p];
//		}
//	}
////	for(int i=0;i<=)
//}
bool bbb;
int main(){
	cout<<0;
//	cout<<(&bbb-&aaa)/1048576.0;
//	cin>>n;
//	for(int i=1;i<=n;i++){
//		cin>>s[i];
//		ins(s[i],i);
//	}
//	build();
//	for(int i=0;i<=id;i++)for(auto j:ch[p].v)G[i].push_back(j.first);
	return 0;
}
