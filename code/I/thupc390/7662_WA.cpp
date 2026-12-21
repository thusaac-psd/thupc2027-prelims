#include<bits/stdc++.h>
#define int long long 
using namespace std;
struct Node{
	int x,y;
}a1,a2,a3,b1,b2,b3;
int lens(Node p,Node q){
	return (p.x-q.x)*(p.x-q.x)+(p.y-q.y)*(p.y-q.y);
}
bool check(){
	if(lens(a1,a2)!=lens(b1,b2))return 0;
	if(lens(a1,a3)!=lens(b1,b3))return 0;
	if(lens(a3,a2)!=lens(b3,b2))return 0;
	return 1;
}
bool checkmove(Node A1,Node A2,Node A3,Node B1,Node B2,Node B3){
	Node p={A2.x-A1.x,A2.y-A1.y},q={A3.x-A1.x,A3.y-A1.y};
	int k1=0,k2=0; 
//	k1*q.x+k2*(q.x-p.x)=A1.x+q.x-B1.x
//	k1*q.y+k2*(q.y-p.y)=A1.y+q.y-B1.y
//	k2*(p.y*q.x-p.x*q.y)=A1.x*q.y-B1.x*q.y-A1.y*q.x+B1.y*q.x
	int ks=p.y*q.x-p.x*q.y,ks2=A1.x*q.y-B1.x*q.y-A1.y*q.x+B1.y*q.x;
	if(ks==0){
		if(ks2!=0){return 0;}
		else{
		//	k1=[A1.x+q.x-B1.x-k2*(q.x-p.x)]/q.x
			if((A1.x+q.x-B1.x)%(__gcd(abs(q.x-p.x),abs(q.x)))==0){return 1;}
			else {return 0;}
		}
	}
	else if(ks2%ks!=0){return 0;}
	else{
		k2=ks2/ks;
	//	k1*q.x=A1.x+q.x-B1.x-k2*(q.x-p.x)
		int ks3=A1.x+q.x-B1.x-k2*(q.x-p.x);
		if(q.x==0){
		//	k1*q.y=A1.y+q.y-B1.y-k2*(q.y-p.y)
			ks3=A1.y+q.y-B1.y-k2*(q.y-p.y);
			if(ks3%q.y!=0){return 0;}
			else{
				int k1=ks3/q.y,k3=1-k1-k2;
				if((k2-k3)%3==0)return 1;
				else return 0;
			}
		}
		else if(ks3%q.x!=0){return 0;}
		else{
			int k1=ks3/q.x,k3=1-k1-k2;
			if((k2-k3)%3==0)return 1;
			else return 0;
		}
	}
}
void solve(){
	cin>>a1.x>>a1.y>>a2.x>>a2.y>>a3.x>>a3.y;
	cin>>b1.x>>b1.y>>b2.x>>b2.y>>b3.x>>b3.y;
	if(!check()){cout<<"NO\n";return;}
	if(
	checkmove(a1,a2,a3,b1,b2,b3)&&
	checkmove(a1,a3,a2,b1,b3,b2)&&
	checkmove(a2,a1,a3,b2,b1,b3)&&
	checkmove(a2,a3,a1,b2,b3,b1)&&
	checkmove(a3,a1,a2,b3,b1,b2)&&
	checkmove(a3,a2,a1,b3,b2,b1))cout<<"YES\n";
	else cout<<"NO\n";
} 
signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int T=1;cin>>T; 
	while(T--){
		solve();
	} 
} 
/*
6
0 0 1 0 0 1
1 0 2 0 1 1

0 0 0 1 1 0
1 0 1 1 2 0

1 0 0 0 0 1
2 0 1 0 1 1

1 0 0 1 0 0
2 0 1 1 1 0

0 1 1 0 0 0
1 1 2 0 1 0

0 1 0 0 1 0
1 1 1 0 2 0

*/