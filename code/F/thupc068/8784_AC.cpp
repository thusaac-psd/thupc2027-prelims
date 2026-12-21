#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i(a);i<=(b);++i)
#define req(i,a,b) for(int i(a);i>=(b);--i)
using namespace std;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin>>T;
	while(T--){
		int n;
		cin>>n;
		vector<int> a(n+5);
		bool flag=true;
		int sum=0;
		rep(i,1,n){
			cin>>a[i];
			sum+=a[i];
		}
		int base=sum,c2=0,c3=0;
		while(base%2==0) base/=2,c2++;
		while(base%3==0) base/=3,c3++;
		vector<vector<int>> cnt(c2+5,vector<int>(c3+5));
		rep(i,1,n){
			if(a[i]%base){
				flag=false;
				break;
			}
		}
		if(!flag){
			cout<<"No\n";
			continue;
		}
		rep(i,1,n){
			int oai=a[i];
			a[i]/=base;
			int cc2=0,cc3=0;
			while(a[i]%2==0) a[i]/=2,cc2++;
			while(a[i]%3==0) a[i]/=3,cc3++;
			if(a[i]!=1||cc2>c2||cc3>c3){
				flag=false;
				break;
			}
			a[i]=oai;
			cnt[cc2][cc3]++;
		}
		if(!flag){
			cout<<"No\n";
			continue;
		}
		vector<array<int,4>> evt;
		rep(x,0,c2-1){
			int req=0;
			vector<array<int,4>> nevt;
			req(y,c3,0){
				int v=cnt[x][y]-req*3;
				int nreq=0;
				if(v<0) nreq=-v;
				else if(v%2==1) nreq=1;
				int add=(v+nreq)/2;
				if(add){
					nevt.push_back({x,y,2,add});
					cnt[x+1][y]+=add;
				}
				if(req) nevt.push_back({x,y,3,req});
				req=nreq;
			}
			if(req){
				flag=false;
				break;
			}
			reverse(nevt.begin(),nevt.end());
			evt.insert(evt.end(),nevt.begin(),nevt.end());
		}
		if(!flag){
			cout<<"No\n";
			continue;
		}
		rep(y,0,c3-1){
			if(!cnt[c2][y]) continue;
			evt.push_back({c2,y,3,cnt[c2][y]/3});
			cnt[c2][y+1]+=cnt[c2][y]/3;
		}
		cout<<"Yes\n";
		int tot=0;
		for(auto [x,y,tp,cntt]:evt) tot+=cntt;
		cout<<tot<<'\n';
		map<int,set<int>> cur;
		rep(i,1,n) cur[a[i]].insert(i);
		vector<int> pw2(c2+5),pw3(c3+5);
		pw2[0]=pw3[0]=1;
		rep(i,1,c2) pw2[i]=pw2[i-1]*2;
		rep(i,1,c3) pw3[i]=pw3[i-1]*3;
		for(auto [xx,yy,tp,cntt]:evt){
			int val=base*pw2[xx]*pw3[yy];
			rep(i,1,cntt){
				if(tp==2){
					int x=*cur[val].begin();
					int y=*next(cur[val].begin());
					cout<<"2 "<<x<<' '<<y<<'\n';
					cur[val].erase(x);
					cur[val].erase(y);
					cur[val*2].insert(x);
				}
				else{
					int x=*cur[val].begin();
					int y=*next(cur[val].begin());
					int z=*next(next(cur[val].begin()));
					cout<<"3 "<<x<<' '<<y<<' '<<z<<'\n';
					cur[val].erase(x);
					cur[val].erase(y);
					cur[val].erase(z);
					cur[val*3].insert(x);
				}
			}
		}
	}
	return 0;
}
