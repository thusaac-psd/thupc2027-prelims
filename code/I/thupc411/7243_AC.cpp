#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int long long
int n;
struct node{ int x,y; };
node operator + (node a,node b){
	return (node){a.x + b.x,a.y + b.y};
}
node operator - (node a,node b){
	return (node){a.x - b.x,a.y - b.y};
}
int qwq(node x,node y){
	if(x.x == y.x && x.y == y.y) return 1;
	if(x.x == -y.x && x.y == -y.y) return -1;
	return 0;
}
bool uwu(node x,node y,node z,node a,node b,node c){
	int p = qwq(x - y,a - b),q = qwq(y - z,b - c),r = qwq(z - x,c - a);
	return p && q && r && p == q && q == r;
}
bool ok(node d,node a,node b){
	int q = b.x * a.y - b.y * a.x;
	int A = d.y * b.x - d.x * b.y;
	int B = d.x * a.y - d.y * a.x;
	// cout<<"D=("<<d.x<<" "<<d.y<<")"<<" A=("<<a.x<<" "<<a.y<<") B=("<<b.x<<" "<<b.y<<")"<<endl;
	if(!q) return !A && !B;
	if(A % q || B % q) return 0;
	A /= q; B /= q;
	// cout<<A<<" "<<B<<endl;
	return (A % 3 + 3) % 3 == (B % 3 + 3) % 3;
}
signed main(){
	// freopen("qwq.in","r",stdin);
	cin.tie(0); cout.tie(0);
	ios::sync_with_stdio(0);
	// cout<<ok((node){43,40},(node){2,5},(node){7,4})<<endl;
	int T;
	cin>>T;
	while(T--){
		node p[4],q[4]; int z[4];
		cin>>p[1].x>>p[1].y>>p[2].x>>p[2].y>>p[3].x>>p[3].y;
		cin>>q[1].x>>q[1].y>>q[2].x>>q[2].y>>q[3].x>>q[3].y;
		int ans1 = 0,ans2 = 1;
		ans1 |= uwu(p[1],p[2],p[3],q[1],q[2],q[3]);
		ans1 |= uwu(p[1],p[2],p[3],q[1],q[3],q[2]);
		ans1 |= uwu(p[1],p[2],p[3],q[2],q[1],q[3]);
		ans1 |= uwu(p[1],p[2],p[3],q[2],q[3],q[1]);
		ans1 |= uwu(p[1],p[2],p[3],q[3],q[1],q[2]);
		ans1 |= uwu(p[1],p[2],p[3],q[3],q[2],q[1]);
		ans2 &= ok(p[1] - q[1],p[1] - p[2],p[1] - p[3]);
		ans2 &= ok(p[2] - q[2],p[2] - p[1],p[2] - p[3]);
		ans2 &= ok(p[3] - q[3],p[3] - p[1],p[3] - p[2]);
		// cout<<ans1<<" "<<ans2<<endl;
		cout<<(ans1 && ans2 ? "Yes" : "No")<<endl;
	}
}