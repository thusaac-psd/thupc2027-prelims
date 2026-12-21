#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
#define ls rt<<1
#define rs rt<<1|1
int cnt;
pair<int,int>ans[N];int ac;
void build(int l,int r,int lp,int ty){
	if(l==r)return;
	int mid=l+r>>1;
	if(!ty)++cnt,ans[++ac]={mid+1,lp};
	build(l,mid,(mid+1+r)>>1,0);
	build(mid+1,r,0,1);	
}
int vis[1<<20],cf1[N],cf2[N];
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int n;
	cin>>n;
	build(1,n,0,1);
	ans[++ac]={1,(n+1)>>1};
	cout<<ac<<endl;
	for(int i=1;i<=ac;i++)cout<<ans[i].first<<' '<<ans[i].second<<endl;
	string S;
	cin>>S;
	int cnt1=0;
	for(int i=1;i<=ac;i++){
		if(S[i-1]=='1')++cf1[ans[i].first],--cf1[ans[i].second+1],++cnt1;
		else ++cf2[ans[i].first],--cf2[ans[i].second+1];
	}	
	for(int i=1;i<=n;i++){
		cf1[i]+=cf1[i-1],cf2[i]+=cf2[i-1];
		if(cf1[i]==cnt1&&!cf2[i]){
			cout<<i<<endl;
			break;
		}
	}
	
	
//	for(int i=1;i<=n;i++){
//		int st=0;
//		for(int j=1;j<=ac;j++)st|=(ans[j].first<=i&&i<=ans[j].second)*(1<<(j-1));
//		++vis[st];
//		cout<<"st: "<<st<<' '<<vis[st]<<'\n';
//	}
	
	return 0;
} 