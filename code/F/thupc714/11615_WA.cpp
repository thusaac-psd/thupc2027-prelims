#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int len=2e5+5;
struct node{
	ll v,x;
	bool operator<(const node t)const{
		if(v!=t.v) return v>t.v;
		else return x>t.x;
	} 
};
int T,n,m;
bool f;
ll tmp[len],ans[len][4];
unordered_map<ll,ll> cnt,op;
priority_queue<node> q;
void insert(ll l,ll v,ll b){
	q.push({v*l,tmp[b]});
	ans[++m][0]=l;
	cnt[l*v]++;
	for(int i=1;i<=l;i++) ans[m][i]=tmp[b+i-1];
	return;
}
int main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--){
		f=1;
		m=0;
		cin>>n;
		while(q.size()) q.pop();
		for(int i=1;i<=n;i++){
			ll t;
			cin>>t;
			if(op[t]!=T) cnt[t]=0;
			cnt[t]++;
			op[t]=T;
			q.push({t,i});
		}
		while(q.size()>1){
			ll v=q.top().v,c=0;
			while(q.size()&&q.top().v==v){
				tmp[++c]=q.top().x;
				q.pop();
			}
			if(c==1){
				f=0;
				break;
			}
			ll b=1;
			for(int i=1;c-i+1>=6;i+=6){
				b=i;
				if(cnt[v*3]==1){
					insert(3,v,i);
					insert(3,v,i+3);
				}
				else{
					insert(2,v,i);
					insert(2,v,i+2);
					insert(2,v,i+4);
				}
			}
			if(c%6==2) insert(2,v,b);
			if(c%6==3) insert(3,v,b);
			if(c%6==4){
				insert(2,v,b);
				insert(2,v,b+2);
			}
			if(c%6==5){
				insert(2,v,b);
				insert(3,v,b+2); 
			}
		}
		if(f==0){
			cout<<"No"<<'\n';
			continue;
		}
		cout<<"Yes"<<'\n';
		for(int i=1;i<=m;i++){
			for(int j=0;j<=ans[i][0];j++) cout<<ans[i][j]<<' ';
			cout<<'\n'; 
		}
	}
	return 0;
}
