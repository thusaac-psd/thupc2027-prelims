//#include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
using namespace std;
typedef long long ll;
constexpr const int N=2e5,M=60;
ll a[N+1];
int p[M+1],ans[N+1][4],top;
vector<int>id[M+1][M+1];
ll split(ll v,int &x,int &y){
	x=y=0;
	while(v%2==0){
		v/=2;
		x++;
	}
	while(v%3==0){
		v/=3;
		y++;
	}
	return v;
}
void merge(vector<int> &s,vector<int> &t,int d){
	ans[++top][0]=d;
	int id=s.back();
	for(int i=1;i<=d;i++){
		ans[top][i]=s.back();
		id=min(id,s.back());
		s.pop_back();
	}
	t.push_back(id);
}
bool solve(int n,ll S){
	int A,B;
	ll g=split(S,A,B);
	top=0;
	for(int y=0;y<=B;y++){
		for(int x=0;x<=A;x++){
			id[y][x].resize(0);
		}
	}
	for(int i=1;i<=n;i++){
		int x,y;
		ll h=split(a[i],x,y);
		if(h!=g||x>A||y>B){
			return false;
		}
		id[y][x].push_back(i);
	}
	for(int y=0;y<B;y++){
		p[A]=0;
		for(int x=A;1<=x;x--){
			int cnt=id[y][x].size();
			int r=2*p[x]-cnt;
			p[x-1]=r>=0?r:(r%3+3)%3;
			if(p[x-1]>n){
				return false;
			}
		}
		for(int x=0;x<=A;x++){
			auto &s=id[y][x];
			int cnt=s.size();
			int rem=cnt-2*p[x];
			if(rem<0||rem%3){
				return false;
			}
			for(int i=1;i<=p[x];i++){
				merge(s,id[y][x+1],2);
			}
			while(s.size()){
				merge(s,id[y+1][x],3);
			}
		}
	}
	for(int x=0;x<A;x++){
		auto &s=id[B][x];
		if(s.size()%2){
			return false;
		}
		while(s.size()){
			merge(s,id[B][x+1],2);
		}
	}
	return id[B][A].size()==1;
}
int main(){
	/*freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);*/
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		int n;
		ll S=0;
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			S+=a[i];
		}
		if(!solve(n,S)){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n"<<top<<'\n';
		for(int i=1;i<=top;i++){
			cout<<ans[i][0]<<' ';
			for(int j=1;j<=ans[i][0];j++){
				cout<<ans[i][j]<<' ';
			}
			cout<<'\n';
		}
	}
	cout.flush();
	
	/*fclose(stdin);
	fclose(stdout);*/
	return 0;
}