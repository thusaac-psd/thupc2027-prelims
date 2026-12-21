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
	int fi=p[0].first,se=p[0].second;
    for(int i=0; i<=fi; i++) for(int j=0; j<=se; j++) ve[i][j].clear();
	for(int i=1; i<=n; i++) ve[p[i].first][p[i].second].push_back(i);
	vector<vector<int>> ans;
	for(int i=0; i<fi; i++) {
		lim[i][se]=0;
		for(int j=se; j>=1; j--) {
            int tmp=(int)ve[i][j].size()-lim[i][j];
            if(tmp<0) lim[i][j-1]=-tmp*3;
            else lim[i][j-1]=(2-tmp%2)%2*3;
		}
		for(int j=0; j<=se; j++) {
			sort(ve[i][j].begin(),ve[i][j].end());
			int num=(int)ve[i][j].size()-lim[i][j];
			if(num<0) return cout<<"No\n",void();
			vector<int> ta,tb;
			for(int k=0; k<ve[i][j].size(); k++) (k<lim[i][j]?ta:tb).push_back(ve[i][j][k]);
			if(ta.size()%3) return cout<<"No\n",void();
			for(int k=0; k<ta.size(); k+=3) ve[i][j+1].push_back(ta[k]),ans.push_back({ta[k],ta[k+1],ta[k+2]});
			if(tb.size()%2) return cout<<"No\n",void();
			for(int k=0; k<tb.size(); k+=2) ve[i+1][j].push_back(tb[k]),ans.push_back({tb[k],tb[k+1]});
		}
	}
    for(int j=0; j<se; j++) {
        sort(ve[fi][j].begin(),ve[fi][j].end());
        if(ve[fi][j].size()%3) return cout<<"No\n",void();
        for(int k=0; k<ve[fi][j].size(); k+=3) ve[fi][j+1].push_back(ve[fi][j][k]),ans.push_back({ve[fi][j][k],ve[fi][j][k+1],ve[fi][j][k+2]});
    }
    cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto ve:ans) {
		cout<<ve.size()<<" ";
		for(int x:ve) cout<<x<<" ";cout<<"\n";
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int T=1;
	cin>>T;
	while(T--) work();
	return 0;
}