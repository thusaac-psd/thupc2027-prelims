#include<bits/stdc++.h>
#define int long long
#define N 200005
#define mod 1000000007
#define B 13331
#define pii pair<int,int>
#define x first
#define y second
#define pct __builtin_popcount
#define mpi make_pair
#define inf 1e9
#define eps 1e-10
using namespace std;
int Tc=1,n,a[N],cnt[65][65],idx;
vector<int>e[3605];
map<int,int>mp;
int h(int x){
	if(!mp.count(x)){
		idx++;
		mp[x]=idx;
	}
	return mp[x];
}
int find(int i,int j){
	int p=1;
	int ao=1e18;
	ao++;
	for(int t=1;t<i;t++){
		p*=2;
		if(p>1e18)return ao;
	}
	for(int t=1;t<j;t++){
		p*=3;
		if(p>1e18)return ao;
	}
	return p;
}
void solve(int cs){
	if(!cs)return;
	cin>>n;
	set<int>st;
	int sum=0,mx2=0,mx3=0;
	memset(cnt,0,sizeof cnt);
	for(int i=1;i<=n;i++){
		cin>>a[i];
		sum+=a[i];
		int x=a[i],c2=0,c3=0;
		while(x%2==0)x/=2,c2++;
		while(x%3==0)x/=3,c3++;
		st.insert(x);
		mx2=max(mx2,c2);
		mx3=max(mx3,c3);
		cnt[c2+1][c3+1]++;
	}
	int c2=0,c3=0;
	int ts=sum;
	while(ts%2==0)ts/=2,c2++;
	while(ts%3==0)ts/=3,c3++;
	if(st.size()!=1){
		cout<<"No\n";
		return;
	}
	if(ts!=*st.begin()){
		cout<<"No\n";
		return;
	}
	if(c2<mx2||c3<mx3){
		cout<<"No\n";
		return;
	}
	mp.clear();
	idx=0;
	for(int i=1;i<=3600;i++){
		e[i].clear();
	}
	for(int i=1;i<=n;i++){
		e[h(a[i])].push_back(i);
	}
	vector<vector<int>>res;
	for(int d=2;d<=60;d++){
		for(int i=1,j=d-1;i<d;i++,j--){
			int val=find(i,j);
			if(val>sum)continue;
			int cur=cnt[i][j];
			if(i-1==c2&&j-1==c3){
				if(cur==1){
					cout<<"Yes\n";
					cout<<res.size()<<'\n';
					for(auto it:res){
						for(auto itt:it){
							cout<<itt<<' ';
						}
						cout<<'\n';
					}
				}
				else cout<<"No\n";
				return;
			}
			if(cur==1){
				if(i-1!=c2||j-1!=c3){
					cout<<"No\n";
					return;
				}
			}
			if(i-1==c2){
				if(cur%3){
					cout<<"No\n";
					return;
				}
				for(int ao=1;ao<=cur/3;ao++){
					vector<int>nw;
					nw.push_back(3);
					int id=h(val);
					auto idc=e[id].back();e[id].pop_back();
					auto idb=e[id].back();e[id].pop_back();
					auto ida=e[id].back();e[id].pop_back();
					if(ida>idb)swap(ida,idb);
					if(ida>idc)swap(ida,idc);
					if(idb>idc)swap(idb,idc);
					e[h(val*3)].push_back(ida);
					nw.push_back(ida);nw.push_back(idb);nw.push_back(idc);
					res.push_back(nw);
				}
				cnt[i][j+1]+=cur/3;
			}
			else if(j-1==c3){
				if(cur%2){
					cout<<"No\n";
					return;
				}
				for(int ao=1;ao<=cur/2;ao++){
					vector<int>nw;
					nw.push_back(2);
					int id=h(val);
					auto idb=e[id].back();e[id].pop_back();
					auto ida=e[id].back();e[id].pop_back();
					if(ida>idb)swap(ida,idb);
					e[h(val*2)].push_back(ida);
					nw.push_back(ida);nw.push_back(idb);
					res.push_back(nw);
				}
				cnt[i+1][j]+=cur/2;
			}
			else{
				if(cur%2==0){
					cnt[i+1][j]+=cur/2;
					for(int ao=1;ao<=cur/2;ao++){
						vector<int>nw;
						nw.push_back(2);
						int id=h(val);
						auto idb=e[id].back();e[id].pop_back();
						auto ida=e[id].back();e[id].pop_back();
						if(ida>idb)swap(ida,idb);
						e[h(val*2)].push_back(ida);
						nw.push_back(ida);nw.push_back(idb);
						res.push_back(nw);
					}
				}
				else if(cur%3==0){
					cnt[i][j+1]+=cur/3;
					for(int ao=1;ao<=cur/3;ao++){
						vector<int>nw;
						nw.push_back(3);
						int id=h(val);
						auto idc=e[id].back();e[id].pop_back();
						auto idb=e[id].back();e[id].pop_back();
						auto ida=e[id].back();e[id].pop_back();
						if(ida>idb)swap(ida,idb);
						if(ida>idc)swap(ida,idc);
						if(idb>idc)swap(idb,idc);
						e[h(val*3)].push_back(ida);
						nw.push_back(ida);nw.push_back(idb);nw.push_back(idc);
						res.push_back(nw);
					}
				}
				else if(cur%6==1){
					cnt[i][j+1]++,cnt[i+1][j]+=(cur-3)/2;
					for(int ao=1;ao<=1;ao++){
						vector<int>nw;
						nw.push_back(3);
						int id=h(val);
						auto idc=e[id].back();e[id].pop_back();
						auto idb=e[id].back();e[id].pop_back();
						auto ida=e[id].back();e[id].pop_back();
						if(ida>idb)swap(ida,idb);
						if(ida>idc)swap(ida,idc);
						if(idb>idc)swap(idb,idc);
						e[h(val*3)].push_back(ida);
						nw.push_back(ida);nw.push_back(idb);nw.push_back(idc);
						res.push_back(nw);
					}
					for(int ao=1;ao<=(cur-3)/2;ao++){
						vector<int>nw;
						nw.push_back(2);
						int id=h(val);
						auto idb=e[id].back();e[id].pop_back();
						auto ida=e[id].back();e[id].pop_back();
						if(ida>idb)swap(ida,idb);
						e[h(val*2)].push_back(ida);
						nw.push_back(ida);nw.push_back(idb);
						res.push_back(nw);
					}
				}
				else{
					cnt[i+1][j]++,cnt[i][j+1]+=(cur-2)/3;
					for(int ao=1;ao<=1;ao++){
						vector<int>nw;
						nw.push_back(2);
						int id=h(val);
						auto idb=e[id].back();e[id].pop_back();
						auto ida=e[id].back();e[id].pop_back();
						if(ida>idb)swap(ida,idb);
						e[h(val*2)].push_back(ida);
						nw.push_back(ida);nw.push_back(idb);
						res.push_back(nw);
					}
					for(int ao=1;ao<=(cur-2)/3;ao++){
						vector<int>nw;
						nw.push_back(3);
						int id=h(val);
						auto idc=e[id].back();e[id].pop_back();
						auto idb=e[id].back();e[id].pop_back();
						auto ida=e[id].back();e[id].pop_back();
						if(ida>idb)swap(ida,idb);
						if(ida>idc)swap(ida,idc);
						if(idb>idc)swap(idb,idc);
						e[h(val*3)].push_back(ida);
						nw.push_back(ida);nw.push_back(idb);nw.push_back(idc);
						res.push_back(nw);
					}
				}
			}
		}
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	// init();
	cin>>Tc;
	for(int cs=1;cs<=Tc;cs++){
		solve(cs);
	}
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
	return 0;
}