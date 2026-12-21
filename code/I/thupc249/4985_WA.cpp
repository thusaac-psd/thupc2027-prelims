#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5+7;
int T;
struct uct{
	int x, y;
	bool operator ==(const uct v)const{ return x == v.x && y == v.y;}
	bool operator !=(const uct v)const{ return x != v.x || y != v.y;}
	uct operator *(const int v)const{ return (uct){x*v, y*v};}
	uct operator -(const uct v)const{ return (uct){x-v.x, y-v.y};}
}a[10], b[10];
uct fan(uct x, uct y, uct z){
	return (uct){y.x+z.x-x.x, y.y+z.y-x.y};
}
bool check(uct u, uct v, uct w){
	if((w.x*v.y-w.y*v.x)%(u.x*v.y-u.y*v.x)) return true;
	if((w.x*u.y-w.y*u.x)%(v.x*u.y-v.y*u.x)) return true;
	if(((w.x*v.y-w.y*v.x)/(u.x*v.y-u.y*v.x)+(w.x*u.y-w.y*u.x)/(v.x*u.y-v.y*u.x))&1) return true;
	return false;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while(T--){
		for(int i = 1; i <= 3; i++) cin >> a[i].x >> a[i].y;
		for(int i = 1; i <= 3; i++) cin >> b[i].x >> b[i].y;
		for(int i = 1; i <= 3; i++){
			if((a[i]-a[i%3+1]) == (b[i]-b[i%3+1])){
				int j = 6-i-(i%3+1);
				if((a[i]-a[j]) != (b[i]-b[j])) a[j] = fan(a[j], a[i], a[i%3+1]);
				break;
			}
		}
		bool ans = false;
		for(int i = 1; i <= 3; i++){
			if((a[i]-a[i%3+1]) != (b[i]-b[i%3+1])){
				ans = true;
				break;
			}
		}
		if(ans || check((a[1]-a[2]), (a[1]-a[3]), a[1]-b[1])) cout << "No\n";
		else cout << "Yes\n"; 
	}
	return 0;
}
