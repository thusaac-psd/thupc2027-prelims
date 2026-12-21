#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <cmath>
#include <vector>
#include <bitset>
#include <queue>
#include <set>
#include <map>
#define MOD 998244353
#define M 1000010
#define ll long long
#define fi first
#define se second
using namespace std;
ll n,a[200010],g,cnt2[200010],cnt3[200010],tab[40][61],s2,s3,ans,cnt[40];
//vector <int> ve[40];
vector <int> id[40][61],op[40][61],ve[40][61];
priority_queue <pair<int,int> >qu;
__int128 sum=0;
//3^40 2^61
void sol(){
	sum=0;s2=s3=0;ans=0;
	while(!qu.empty()){
		qu.pop();
	}
	for(int i=0;i<40;i++){
		cnt[i]=0;
		for(int j=0;j<61;j++){
			id[i][j].clear();
			op[i][j].clear();
			ve[i][j].clear();
		}
	}
	cin>>n;
	for(int i=1;i<=n;i++){
		cnt2[i]=cnt3[i]=0;
	}
	for(int i=1;i<=n;i++){
		cin>>a[i];sum+=a[i];
	}
	g=a[1];
	for(int i=1;i<=n;i++){
		g=__gcd(g,a[i]);
	}
	sum/=g;
	for(int i=1;i<=n;i++){
		a[i]/=g;
		while(!(a[i]&1)){
			cnt2[i]++;a[i]>>=1;
		}
		while(a[i]%3==0){
			cnt3[i]++;a[i]/=3;
		}
		if(a[i]>1){
			cout<<"No\n";
			return;
		}
		ve[cnt3[i]][cnt2[i]].push_back(1);
		id[cnt3[i]][cnt2[i]].push_back(i);
		cnt[cnt3[i]]++;
	}
	while(!(sum&1)){
		s2++;sum>>=1;
	}
	while(sum%3==0){
		s3++;sum/=3;
	}
	if(sum>1){
		cout<<"No\n";
		return;
	}
	tab[s3][s2]=1;
	qu.push({s3,70-s2});
	pair<int,int>t;
	while(!qu.empty()){
		t=qu.top();qu.pop();
		t.se=70-t.se;
		if(!ve[t.fi][t.se].empty()){
			cnt[t.fi]--;
			ve[t.fi][t.se].pop_back();continue;
		}
		if(cnt[t.fi]){
			if(t.se==0){
				cout<<"No\n";return;
			}
			t.se--;
			op[t.fi][t.se].push_back(1);ans++;
			qu.push({t.fi,70-t.se});
			qu.push({t.fi,70-t.se});
		}
		else{
			if(t.fi==0){
				cout<<"No\n";return;
			}
			t.fi--;
			op[t.fi][t.se].push_back(2);ans++;
			qu.push({t.fi,70-t.se});
			qu.push({t.fi,70-t.se});
			qu.push({t.fi,70-t.se});
		}
	}
	cout<<"Yes\n"<<ans<<'\n';
	int ope,o[3];
	for(int i=0;i<40;i++){
		for(int j=0;j<61;j++){
			while(!op[i][j].empty()){
				ope=op[i][j].back();
				op[i][j].pop_back();
				cout<<ope+1<<' ';
				if(ope==1){
					o[0]=id[i][j].back();
					id[i][j].pop_back();
					o[1]=id[i][j].back();
					id[i][j].pop_back();
					cout<<o[0]<<' '<<o[1]<<'\n';
					id[i][j+1].push_back(min(o[0],o[1]));
				}
				else{
					o[0]=id[i][j].back();
					id[i][j].pop_back();
					o[1]=id[i][j].back();
					id[i][j].pop_back();
					o[2]=id[i][j].back();
					id[i][j].pop_back();
					cout<<o[0]<<' '<<o[1]<<' '<<o[2]<<'\n';
					id[i+1][j].push_back(min({o[0],o[1],o[2]}));
				}
			}
		}
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	//init();
	int T=1;
	cin>>T;
	while(T--){
		sol();
	}
	return 0;
} 