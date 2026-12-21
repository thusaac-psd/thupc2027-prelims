#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e5+5;
int t,n,s1,s2,c1[N],c2[N];
vector<int> w[65][40];
ll a[N],s;
struct node{
	int a,b,c,d;
};
vector<node> re;
void solve(){
	cin>>n;
	s1=s2=s=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		s+=a[i];
		c1[i]=c2[i]=0;
		while(a[i]%2==0) a[i]/=2,c1[i]++;
		while(a[i]%3==0) a[i]/=3,c2[i]++;
	}
	while(s%2==0) s/=2,s1++;
	while(s%3==0) s/=3,s2++;
	for(int i=0;i<=s1;i++){
		for(int j=0;j<=s2;j++){
			w[i][j].clear();
		}
	}
	re.clear(); 
	for(int i=1;i<=n;i++){
		if(a[i]!=s||c1[i]>s1||c2[i]>s2){
			cout<<"aNo\n";
			return ; 
		}
		w[c1[i]][c2[i]].push_back(i);
	}
	for(int i=0;i<=s1+s2;i++){
		for(int x=0;x<=min(s1,i);x++){
			int y=i-x,len=w[x][y].size();
			if(y<0||y>s2||x==s1&&y==s2) continue;
			int q=len%2;
			if(y==s2) q=0;
			if(x==s1) q=len/3;
			int p=(len-3*q)/2;
			if(2*p+3*q!=len){
				cout<<"No\n";
				return ;
			}
			for(int j=0;j<2*p;j+=2){
				re.push_back({2,w[x][y][j],w[x][y][j+1],0});
				w[x+1][y].push_back(w[x][y][j]);
			}
			for(int j=2*p;j<len;j+=3){
				re.push_back({3,w[x][y][j],w[x][y][j+1],w[x][y][j+2]});
				w[x][y+1].push_back(w[x][y][j]);
			}
		}
	}
	cout<<"Yes\n"<<re.size()<<'\n';
	for(int i=0;i<re.size();i++){
		cout<<re[i].a<<' '<<re[i].b<<' '<<re[i].c;
		if(re[i].a==2) cout<<'\n';
		else cout<<' '<<re[i].d<<'\n';
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--) solve();
}