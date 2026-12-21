#include<bits/stdc++.h>
#define ll long long
using namespace std;
struct node{
	ll x,y;
	void read(){
		scanf("%lld%lld",&x,&y);
	}
}a[3],b[3];
node operator+(node a,node b){
	return (node){a.x+b.x,a.y+b.y};
}
node operator-(node a,node b){
	return (node){a.x-b.x,a.y-b.y};
}
node operator*(ll a,node b){
	return (node){a*b.x,a*b.y};
}
bool operator!=(node a,node b){
	return a.x!=b.x||a.y!=b.y;
}
#define NO {puts("No");return;}
ll det(node a,node b){
	return a.x*b.y-a.y*b.x;
}
ll area(node a,node b,node c){
	ll x=det(b-a,c-a);
	return max(x,-x);
}
void solve(){
	for(int i=0;i<3;i++)a[i].read();
	for(int i=0;i<3;i++)b[i].read();
	for(int i=0;i<3;i++){
		node a0=a[i];
		int j=(i+1)%3,k=(j+1)%3;
		node a1=(a[j]+a[k])-a[i];
		node a2=(((a[i]+a[j])-a[k])+a[j])-a[i];
		node v1=a1-a0;
		node v2=a2-a0;
		node t=b[i]-a0;
		ll t1=det(t,v2)/det(v1,v2);
		ll t2=det(t,v1)/det(v2,v1);
		if((t1*v1)+(t2*v2)!=t)NO;
	}
	if(area(a[0],a[1],a[2])!=area(b[0],b[1],b[2]))NO;
	puts("Yes");
}
signed main(){
	int T;
	scanf("%d",&T);
	for(;T--;)solve();
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
*/