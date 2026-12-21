#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,ax1,ay1,bx1,by1,cx1,cy1,ax2,ay2,bx2,by2,cx2,cy2,u,v,w;
signed main(){
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>t;
	while(t--){
		cin>>ax1>>ay1>>bx1>>by1>>cx1>>cy1>>ax2>>ay2>>bx2>>by2>>cx2>>cy2;
		if(abs((bx1-ax1)*(cy1-ay1)-(by1-ay1)*(cx1-ax1))!=abs((bx2-ax2)*(cy2-ay2)-(by2-ay2)*(cx2-ax2))){
			cout<<"No\n";
			continue;
		}
		u=(cy1-ay1)*(ax2-ax1)-(cx1-ax1)*(ay2-ay1);
		v=(by1-ay1)*(ax2-ax1)-(bx1-ax1)*(ay2-ay1);
		w=(cy1-ay1)*(bx1-ax1)-(cx1-ax1)*(by1-ay1);
		if(u%w!=0||v%w!=0||(u/w+v/w)%3!=0){
			cout<<"No\n";
			continue;
		}
		u=(cy1-ay1)*(bx2-bx1)-(cx1-ax1)*(by2-by1);
		v=(by1-ay1)*(bx2-bx1)-(bx1-ax1)*(by2-by1);
		w=(cy1-ay1)*(bx1-ax1)-(cx1-ax1)*(by1-ay1);
		if(u%w!=0||v%w!=0||(u/w+v/w)%3!=0){
			cout<<"No\n";
			continue;
		}
		u=(cy1-ay1)*(cx2-cx1)-(cx1-ax1)*(cy2-cy1);
		v=(by1-ay1)*(cx2-cx1)-(bx1-ax1)*(cy2-cy1);
		w=(cy1-ay1)*(bx1-ax1)-(cx1-ax1)*(by1-ay1);
		if(u%w!=0||v%w!=0||(u/w+v/w)%3!=0){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
	}
	return 0;
}