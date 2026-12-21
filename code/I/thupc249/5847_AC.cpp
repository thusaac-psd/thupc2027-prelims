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
	int ope(){
		return x*x+y*y;
	}
}a[10], b[10];
int p[10], q[10];
uct fan(uct x, uct y, uct z){
	return (uct){y.x+z.x-x.x, y.y+z.y-x.y};
}
bool check(uct u, uct v, uct w){
	if((w.x*v.y-w.y*v.x)%(u.x*v.y-u.y*v.x)) return true;
	if((w.x*u.y-w.y*u.x)%(v.x*u.y-v.y*u.x)) return true;
//	cout << (w.x*v.y-w.y*v.x)/(u.x*v.y-u.y*v.x) << "&" << (w.x*u.y-w.y*u.x)/(v.x*u.y-v.y*u.x) << '\n';
	if(((w.x*v.y-w.y*v.x)/(u.x*v.y-u.y*v.x)+(w.x*u.y-w.y*u.x)/(v.x*u.y-v.y*u.x))%3) return true;
	return false;
}
bool chork(){
	for(int i = 1; i <= 3; i++) p[i] = (a[i%3+1]-a[i]).ope();
	for(int i = 1; i <= 3; i++) q[i] = (b[i%3+1]-b[i]).ope();
	sort(p+1, p+4); sort(q+1, q+4);
	for(int i = 1; i <= 3; i++) if(p[i] != q[i]) return true;
	return false;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> T;
	while(T--){
		for(int i = 1; i <= 3; i++) cin >> a[i].x >> a[i].y;
		for(int i = 1; i <= 3; i++) cin >> b[i].x >> b[i].y;
		bool ans = false;
		for(int i = 1; i <= 3; i++){
			int j = i%3+1;
			int k = 6-i-j;
			if(check((a[j]-a[i]), (a[k]-a[j]), b[i]-a[i])){
//				cout << i << "??\n";
				ans = true;
				break;
			}
		}
		if(ans || chork()) cout << "No\n";
		else cout << "Yes\n"; 
	}
	return 0;
}
