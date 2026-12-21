#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=10;
int T;
struct node{
	ll x,y;
}pp[N],p[N],q[N];
inline bool chk(){
	bool ok=1;
	for(int i=1;i<=3;i++){
		for(int j=1;j<=3;j++){
			ok&=(p[j].x-p[i].x==q[j].x-q[i].x&&p[j].y-p[i].y==q[j].y-q[i].y);
		}
	}
	if(!ok)return 0;
	return (p[1].x%2==q[1].x%2&&p[1].y%2==q[1].y%2);
}
inline void cpy(){
	for(int i=1;i<=3;i++)p[i]=pp[i]; 
}
inline void op(int i,node *a){
	a[i].x=-a[i].x,a[i].y=-a[i].y;
	for(int j=1;j<=3;j++){
		if(j==i)continue;
		a[i].x+=a[j].x,a[i].y+=a[j].y;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		for(int i=1;i<=3;i++)cin>>pp[i].x>>pp[i].y;
		for(int i=1;i<=3;i++)cin>>q[i].x>>q[i].y;
		bool ans=0;
		cpy(),(ans|=chk());
		cpy(),op(1,p),(ans|=chk());
		cpy(),op(2,p),(ans|=chk());
		cpy(),op(3,p),(ans|=chk());
		for(int i=1;i<=3;i++){
			for(int j=i+1;j<=3;j++){
				cpy(),op(i,p),op(j,p),(ans|=chk());
			}
		}
		if(ans)cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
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