#include <bits/stdc++.h>
#define zls rp++
#define ll long long
#define pii pair<ll,int>
using namespace std;
const ll inf=2e18;
const ll md=998244353;
int n,fa[200005];
struct node{
	int id;
	ll w;
}p[200005],op[200005];
bool operator<(node a,node b){
	return a.w>b.w;
}
struct oper{
	int k;
	int id[4];
}q[200005];
priority_queue<node>mp;
void work(){
	cin>>n;
	ll sum=0;
	int cnt=0;
	while(!mp.empty())mp.pop();
	for(int i=1;i<=n;i++){
		cin>>p[i].w;
		p[i].id=i;
		sum+=p[i].w;
		mp.push(p[i]);
	}
	if(n==2){
		if(p[1].w==p[2].w){
			cout<<"Yes\n";
			cout<<"1\n";
			cout<<"2 1 2\n";
		}
		else cout<<"No\n";
		return ;
	}
	if(sum%2!=0&&sum%3!=0){
		cout<<"No\n";
		return ;
	}
	for(int i=1;i<=n;i++)
		if(p[i].w*2>sum){
			cout<<"No\n";
			return ;
		}
	while(!mp.empty()){
		int t=0;
		while(!mp.empty()&&(!t||op[t].w==mp.top().w))
			op[++t]=mp.top(),mp.pop();
		if(t&1){
			if(t==1){
				if(mp.empty())break; 
				cout<<"No\n";
				return ;
			}
			q[++cnt].k=3;
			for(int l=1;l<=3;l++)
				q[cnt].id[l]=op[t-l+1].id;
			sort(q[cnt].id+1,q[cnt].id+4);
			mp.push({q[cnt].id[1],op[1].w*3});
			t-=3;
		}
		for(int i=1;i<=t;i+=2){
			q[++cnt].k=2;
			q[cnt].id[1]=op[i].id;
			q[cnt].id[2]=op[i+1].id;
			if(q[cnt].id[1]>q[cnt].id[2])swap(q[cnt].id[1],q[cnt].id[2]);
			mp.push({q[cnt].id[1],op[1].w*2});
		}
	}
	cout<<"Yes\n";
	cout<<cnt<<'\n';
	for(int i=1;i<=cnt;i++){
		cout<<q[i].k<<' ';
		for(int l=1;l<=q[i].k;l++)
			cout<<q[i].id[l]<<' ';
		cout<<'\n';
	}
}
int main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--)
		work();
	return 0;
}