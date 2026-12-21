#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5,K=65;
vector<int> ve[K][K];
pair<int,int> p[N];
int n,sum,a[N],x[K],lim[K][K];
pair<pair<int,int>,int> get(int x) {
	int a=0,b=0;
	while(x%2==0) a++,x/=2;
	while(x%3==0) b++,x/=3;
	return make_pair(make_pair(a,b),x);
}
bool solve0() {
	for(int i=1; i<=n; i++) if(p[i].first==p[0].first) return false;
	int cnt=0;
	for(int i=1; i<=n; i++) x[++cnt]=p[i].first;
	sort(x+1,x+cnt+1);
	int len=unique(x+1,x+cnt+1)-x-1;x[len+1]=p[0].first;
    for(int i=1; i<=len+1; i++) for(int j=0; j<=p[0].second; j++) ve[i][j].clear();
	for(int i=1; i<=n; i++) ve[lower_bound(x+1,x+len+1,p[i].first)-x][p[i].second].push_back(i);
	vector<vector<int>> ans;
	for(int i=1; i<=len; i++) {
		lim[i][p[0].second]=0;
		for(int j=p[0].second; j>=1; j--) {
			if(ve[i][j].empty()) lim[i][j-1]=lim[i][j]*3; 
			else {
                int tmp=(int)ve[i][j].size()-lim[i][j];
                if(tmp<0) lim[i][j-1]=-tmp*3;
                else lim[i][j-1]=(2-tmp%2)%2*3;
            }
		}
		for(int j=0; j<=p[0].second; j++) {
			sort(ve[i][j].begin(),ve[i][j].end());
			int num=(int)ve[i][j].size()-lim[i][j];
			if(num<0) return false;
			vector<int> tmp;
			for(int k=0; k<num; k++) tmp.push_back(ve[i][j][k]);
			ve[i][j].erase(ve[i][j].begin(),ve[i][j].begin()+num);
			for(int k=1; k<=x[i+1]-x[i]; k++) {
				vector<int> ttmp;
				if(tmp.size()%2) return false;
				for(int z=0; z<tmp.size(); z+=2) ttmp.push_back(tmp[z]),ans.push_back({tmp[z],tmp[z+1]});
				tmp.swap(ttmp);
			}
			for(int k:tmp) ve[i+1][j].push_back(k);
			if(ve[i][j].size()%3) return false;
			for(int k=0; k<ve[i][j].size(); k+=3) ve[i][j+1].push_back(ve[i][j][k]),ans.push_back({ve[i][j][k],ve[i][j][k+1],ve[i][j][k+2]});
		}
	}
    for(int j=0; j<p[0].second; j++) {
        if(ve[len+1][j].size()%3) return false;
        sort(ve[len+1][j].begin(),ve[len+1][j].end());
        for(int k=0; k<ve[len+1][j].size(); k+=3) ve[len+1][j+1].push_back(ve[len+1][j][k]),ans.push_back({ve[len+1][j][k],ve[len+1][j][k+1],ve[len+1][j][k+2]});
    }
    cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto ve:ans) {
		cout<<ve.size()<<" ";
		for(int x:ve) cout<<x<<" ";cout<<"\n";
	}
	return true;
}
bool solve1() {
	for(int i=1; i<=n; i++) if(p[i].second==p[0].second) return false;
	int cnt=0;
	for(int i=1; i<=n; i++) x[++cnt]=p[i].second;
	sort(x+1,x+cnt+1);
	int len=unique(x+1,x+cnt+1)-x-1;x[len+1]=p[0].second;
    for(int i=1; i<=len+1; i++) for(int j=0; j<=p[0].first; j++) ve[i][j].clear();
	for(int i=1; i<=n; i++) ve[lower_bound(x+1,x+len+1,p[i].second)-x][p[i].first].push_back(i);
	vector<vector<int>> ans;
	for(int i=1; i<=len; i++) {
		lim[i][p[0].first]=0;
		for(int j=p[0].first; j>=1; j--) {
			if(ve[i][j].empty()) lim[i][j-1]=lim[i][j]*2; 
			else {
                int tmp=(int)ve[i][j].size()-lim[i][j];
                if(tmp<0) lim[i][j-1]=-tmp*2;
                else lim[i][j-1]=(3-tmp%3)%3*2;
            }
		}
		for(int j=0; j<=p[0].first; j++) {
			sort(ve[i][j].begin(),ve[i][j].end());
			int num=(int)ve[i][j].size()-lim[i][j];
			if(num<0) return false;
			vector<int> tmp;
			for(int k=0; k<num; k++) tmp.push_back(ve[i][j][k]);
			ve[i][j].erase(ve[i][j].begin(),ve[i][j].begin()+num);
			for(int k=1; k<=x[i+1]-x[i]; k++) {
				vector<int> ttmp;
				if(tmp.size()%3) return false;
				for(int z=0; z<tmp.size(); z+=3) ttmp.push_back(tmp[z]),ans.push_back({tmp[z],tmp[z+1],tmp[z+2]});
				tmp.swap(ttmp);
			}
			for(int k:tmp) ve[i+1][j].push_back(k);
			if(ve[i][j].size()%2) return false;
			for(int k=0; k<ve[i][j].size(); k+=2) ve[i][j+1].push_back(ve[i][j][k]),ans.push_back({ve[i][j][k],ve[i][j][k+1]});
		}
	}
    for(int j=0; j<p[0].first; j++) {
        if(ve[len+1][j].size()%2) return false;
        sort(ve[len+1][j].begin(),ve[len+1][j].end());
        for(int k=0; k<ve[len+1][j].size(); k+=2) ve[len+1][j+1].push_back(ve[len+1][j][k]),ans.push_back({ve[len+1][j][k],ve[len+1][j][k+1]});
    }
    cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto ve:ans) {
		cout<<ve.size()<<" ";
		for(int x:ve) cout<<x<<" ";cout<<"\n";
	}
	return true;
}
void work() {
	cin>>n,sum=0;
	for(int i=1; i<=n; i++) cin>>a[i],sum+=a[i];
	int d=get(sum).second;
	for(int i=1; i<=n; i++) {
		if(a[i]%d) return cout<<"No\n",void();
		a[i]/=d;
	}
	sum/=d;
	for(int i=1; i<=n; i++) if(get(a[i]).second>1) return cout<<"No\n",void();
	p[0]=get(sum).first;
	for(int i=1; i<=n; i++) p[i]=get(a[i]).first;
	if(!solve0()&&!solve1()) cout<<"No\n";
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int T=1;
	cin>>T;
	while(T--) work();
	return 0;
}