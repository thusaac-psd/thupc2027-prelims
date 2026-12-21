#include<bits/stdc++.h>
using namespace std;
namespace T9{
	int T;
	struct Point{
		int x,y;
		friend Point operator - (Point a,Point b){
			return {a.x-b.x,a.y-b.y};
		}
		friend bool operator == (Point a,Point b){
			return ((a.x==b.x)&&(a.y==b.y));
		}
		friend bool operator < (Point a,Point b){
			return a.x!=b.x ? a.x<b.x : a.y<b.y;
		}
	}p1[3],p2[3],d1[3],d2[3];
	long long cross(Point a,Point b){
		return 1ll*a.x*b.y-1ll*b.x*a.y;
	}
	void solve(istream &cin=std::cin,ostream &cout=std::cout){
		cin >> T;
		while(T--){
			for(int i=0;i<3;i++) cin >> p1[i].x >> p1[i].y;
			for(int i=0;i<3;i++) cin >> p2[i].x >> p2[i].y;
			for(int i=0;i<3;i++) d1[i]=p1[i]-p1[(i+1)%3];
			for(int i=0;i<3;i++) d2[i]=p2[i]-p2[(i+1)%3];
			sort(d1,d1+3);
			sort(d2,d2+3);
			bool ans=1;
			for(int i=0;i<3;i++) if(!(d1[i]==d2[i])) ans=0;
			if(ans){
				Point a=d1[0]-d1[1],b=d1[1]-d1[2],c=p2[0]-p1[0];
				ans=(!(cross(c,b)%cross(a,b)) && !(cross(c,a)%cross(b,a)));
			}
			cout << (ans?"Yes\n":"No\n");
		}
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	T9::solve();
	return 0;
}