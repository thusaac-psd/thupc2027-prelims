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
struct node{
	ll x,y;
}p[4],q[4];
node operator-(node a,node b){
	return {a.x-b.x,a.y-b.y};
}
node operator-(node a){
	return {-a.x,-a.y};
}
bool operator ==(node a,node b){
	return a.x==b.x&&a.y==b.y;
}
ll cross(node a,node b){
	return a.x*b.y-a.y*b.x;
}
bool check(node u,node v,node a,node b){
	return a==u&&b==v||a==v-u&&b==v||a==u&&b==u-v||a==-v&&b==u-v||a==v-u&&b==-u||a==-v&&b==-u;
}
int main(){
	/*freopen("test.in","r",stdin);
	freopen("test.out","w",stdout);*/
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	int T;
	cin>>T;
	while(T--){
		for(int i=1;i<=3;i++){
			cin>>p[i].x>>p[i].y;
		}
		for(int i=1;i<=3;i++){
			cin>>q[i].x>>q[i].y;
		}
		node u=p[1]-p[3],v=p[2]-p[3];
		node a=q[1]-q[3],b=q[2]-q[3];
		bool ans=check(u,v,a,b);
		ll d=cross(u,v);
		ll numA=cross(q[2]-p[2],v),numB=cross(u,q[2]-p[2]);
		if(d==0||numA%d!=0||numB%d!=0){
			ans=false;
		}else{
			ll A=numA/d,B=numB/d;
			A=(A%3+3)%3;
			B=(B%3+3)%3;
			if(A!=B){
				ans=false;
			}
		}
		cout<<(ans?"Yes":"No")<<'\n';
	}
	
	cout.flush();
	
	/*fclose(stdin);
	fclose(stdout);*/
	return 0;
}