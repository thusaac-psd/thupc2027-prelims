#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e5+10;
int n;
ll a[N],tot,cnt2,cnt3;
pair<int,int>b[N];
struct state{
	int x,y,idx;
	bool operator<(const state& other) const{
		if(x!=other.x) return x>other.x;
		else if(y!=other.y) return y>other.y;
		else return idx>other.idx;
	}
};
priority_queue<state>q;
vector<int>vec[30];
struct ANS{
	int d,x,y,z;
};
vector<ANS>ans;
int add(int x,int y,int z=0){
	if(z==0){
		if(x>y) swap(x,y);
		ans.push_back({2,x,y,0});
		return x;
	}
	else{
		if(x>y) swap(x,y);
		if(x>z) swap(x,z);
		if(y>z) swap(y,z);
		ans.push_back({3,x,y,z});
		return x;
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		tot+=a[i];
	}
	ll p=tot;
	while(p%2==0){
		p/=2;
		cnt2++;
	}
	while(p%3==0){
		p/=3;
		cnt3++;
	}
	tot/=p;
	for(int i=1;i<=n;i++){
		if(a[i]%p){
			cout<<"NO\n";
			return;
		}
		a[i]/=p;
		int tmp2=0,tmp3=0;
		while(a[i]%2==0){
			a[i]/=2;
			tmp2++;
		}
		while(a[i]%3==0){
			a[i]/=3;
			tmp3++;
		}
		if(a[i]!=1){
			cout<<"NO\n";
			return;
		}
		b[i]=make_pair(tmp2,tmp3);
		q.push({tmp2,tmp3,i});
	}
	while(q.size()){
		int x=q.top().x;
		for(int i=0;i<=cnt3;i++){
			vec[i].clear();
		}
		while(q.size()&&q.top().x==x){
			vec[q.top().y].push_back(q.top().idx);
			q.pop();
		}
		if(x==cnt2) break;
		for(int i=cnt3;i>=0;i--){
			int len=vec[i].size();
			if(!len) continue;
			for(int j=0;j<(len>>1);j++){
//				ans.push_back({2,vec[i][j],vec[i][j+(len>>1)],0});
//				q.push({x+1,i,vec[i][j]});
				q.push({x+1,i,add(vec[i][j],vec[i][j+(len>>1)])});
			}
			if(len&1){
				int j=i-1,cnt=3;
				for(;j>=0&&(int)vec[j].size()<cnt;j--){
					cnt-=vec[j].size();
					cnt*=3;
				}
				if(j==-1){
					cout<<"NO\n";
					return;
				}
				for(;j<i;j++){
					int lenj=vec[j].size();
					if(cnt){
						for(int k=lenj-cnt;k<lenj;){
//							vec[j+1].push_back(vec[j][k]);
//							ans.push_back({3,vec[j][k],vec[j][k+1],vec[j][k+2]});
							vec[j+1].push_back(add(vec[j][k],vec[j][k+1],vec[j][k+2]));
							k+=3;
						}
						while(cnt--) vec[j].pop_back();
					}
					else{
						for(int k=0;k<lenj;){
//							vec[j+1].push_back(vec[j][k]);
//							ans.push_back({3,vec[j][k],vec[j][k+1],vec[j][k+2]});
							vec[j+1].push_back(add(vec[j][k],vec[j][k+1],vec[j][k+2]));
							k+=3;
						}
						vec[j].clear();
					}
				}
//				ans.push_back({2,vec[i][len-1],vec[i][len],0});
//				q.push({x+1,i,vec[i][len-1]});
				q.push({x+1,i,add(vec[i][len-1],vec[i][len])});
			}
		}
	}
	for(int i=0;i<cnt3;i++){
		int len=vec[i].size();
		if(len%3){
			cout<<"NO\n";
			return;
		}
		for(int j=0;j<len;j+=3){
//			vec[i+1].push_back(vec[i][j]);
//			ans.push_back({3,vec[i][j],vec[i][j+1],vec[i][j+2]});
			vec[i+1].push_back(add(vec[i][j],vec[i][j+1],vec[i][j+2]));
		}
	}
	cout<<"YES\n";
	cout<<ans.size()<<'\n';
	for(auto tmp:ans){
		cout<<tmp.d<<' '<<tmp.x<<' '<<tmp.y;
		if(tmp.d==3) cout<<' '<<tmp.z;
		cout<<'\n';
	}
}
void Clear(){
	tot=cnt2=cnt3=0;
	while(q.size()) q.pop();
	ans.clear();
}
int main(){
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int T; cin>>T;
	while(T--){
		solve();
		Clear();
	}
	return 0;
}
/*
2
3
1 2 3
8
1 1 1 2 2 2 3 6
*/