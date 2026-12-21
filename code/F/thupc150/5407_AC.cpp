#include<bits/stdc++.h>
using namespace std;
#define int long long
int f[69][69];
int n;
int aa[1000009];
pair<int,int> a[1000009];
pair<int,int> an[1000009];
int op[1000009];
int ans;
vector<int> cc[69][69];
void _main(){
	memset(f,0,sizeof(f));
	ans=0;
	cin>>n;
	int g;
	g=0;
	for(int i=1;i<=n;i++){
		cin>>aa[i];
		g=__gcd(g,aa[i]);
	}
	int sum;
	sum=0;
	for(int i=1;i<=n;i++){
		aa[i]/=g;
		sum+=aa[i];
	}
	for(int i=1;i<=n;i++){
		if(sum%aa[i]){
			cout<<"No"<<endl;
			return;
		}
	}
	for(int i=1;i<=n;i++){
		pair<int,int> t;
		t={0,0};
		while(aa[i]!=1){
			if(aa[i]%2==0){
				t.first++;
				aa[i]/=2;
				continue;
			}
			if(aa[i]%3==0){
				t.second++;
				aa[i]/=3;
				continue;
			}
			cout<<"No"<<endl;
			return;
		}
		a[i]=t;
		f[t.first][t.second]++;
	}
	pair<int,int> m;
	m={0,0};
	while(sum!=1){
		if(sum%2==0){
			sum/=2;
			m.first++;
			continue;
		}
		if(sum%3==0){
			sum/=3;
			m.second++;
			continue;
		}
		cout<<"No"<<endl;
		return;
	}
	for(int i=0;i<m.first;i++){
		int l;
		l=ans;
		for(int j=m.second;j>0;j--){
			while(f[i][j]%2||f[i][j]<0){
				an[++ans]={i,j-1};
				op[ans]=3;
				if(ans>n){
					cout<<"No"<<endl;
					return;
				}
				f[i][j]++;
				f[i][j-1]-=3;
			}
		}
		for(int i=l+1;i<=(l+1+ans)/2;i++){
			swap(an[i],an[l+1+ans-i]);
		}
		for(int j=0;j<=m.second;j++){
			if(f[i][j]%2||f[i][j]<0){
				cout<<"No"<<endl;
				return;
			}
		}
		for(int j=0;j<=m.second;j++){
			f[i+1][j]+=f[i][j]/2;
			while(f[i][j]){
				f[i][j]-=2;
				an[++ans]={i,j};
				op[ans]=2;
			}
		}
	}
	for(int j=0;j<m.second;j++){
		if(f[m.first][j]%3){
			cout<<"No"<<endl;
			return;
		}
		f[m.first][j+1]+=f[m.first][j]/3;
		while(f[m.first][j]){
			f[m.first][j]-=3;
			an[++ans]={m.first,j};
			op[ans]=3;
		}
	}
	cout<<"Yes"<<endl;
	for(int i=0;i<=m.first;i++){
		for(int j=0;j<=m.second;j++){
			cc[i][j].clear();
		}
	}
	for(int i=1;i<=n;i++){
		cc[a[i].first][a[i].second].push_back(i);
	}
	cout<<ans<<endl;
	for(int i=1;i<=ans;i++){
		cout<<op[i]<<" ";
		if(op[i]==2){
			int x,y;
			x=cc[an[i].first][an[i].second][cc[an[i].first][an[i].second].size()-1];
			cc[an[i].first][an[i].second].pop_back();
			y=cc[an[i].first][an[i].second][cc[an[i].first][an[i].second].size()-1];
			cc[an[i].first][an[i].second].pop_back();
			if(x>y){
				swap(x,y);
			}
			cout<<x<<" "<<y<<endl;
			cc[an[i].first+1][an[i].second].push_back(x);
		}else{
			int x,y,z;
			x=cc[an[i].first][an[i].second][cc[an[i].first][an[i].second].size()-1];
			cc[an[i].first][an[i].second].pop_back();
			y=cc[an[i].first][an[i].second][cc[an[i].first][an[i].second].size()-1];
			cc[an[i].first][an[i].second].pop_back();
			z=cc[an[i].first][an[i].second][cc[an[i].first][an[i].second].size()-1];
			cc[an[i].first][an[i].second].pop_back();
			if(x>y){
				swap(x,y);
			}
			if(x>z){
				swap(x,z);
			}
			if(y>z){
				swap(y,z);
			}
			cout<<x<<" "<<y<<" "<<z<<endl;
			cc[an[i].first][an[i].second+1].push_back(x);
		}
	}
}
signed main(){
	int t;
	cin>>t;
	while(t--){
		_main();
	}
	return 0;
}