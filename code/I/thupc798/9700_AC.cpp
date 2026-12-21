#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;
struct node{LL x, y;};

inline node jump(node now, node a, node b){
	LL x = a.x - now.x + b.x - now.x;
	LL y = a.y - now.y + b.y - now.y;
	return {now.x+x, now.y+y};
}
inline bool judge(node now, node a, node b, node t){
	node res = jump(now, a, b);
	node X = {res.x-now.x, res.y-now.y};
	b = jump(b, now, a); res = jump(now, a, b);
	// cout << "res = "<<res.x<<' '<<res.y<<endl;
	node Y = {res.x-now.x, res.y-now.y};

	// cout << "X=== "<<X.x<<' '<<X.y<<endl;
	// cout << "Y=== "<<Y.x<<' '<<Y.y<<endl;
	// t.x-now.x = L X.x + M Y.x
	// t.y-now.y = L X.y + M Y.y

	// X.y (t.x-a.x) = 
	// X.x ()

	LL left = X.y * (t.x-now.x) - X.x * (t.y-now.y);
	LL right = X.y * Y.x - X.x * Y.y;

	// cout << "left = "<<left<<endl;
	// cout << "right = "<<right<<endl;

	// left = right * M

	if(right==0&&left) return 0;

	if(left<0) left = -left;
	if(right<0) right = -right;
	if(left%right!=0) return 0;


	
	left = Y.y * (t.x-now.x) - Y.x * (t.y-now.y);
	right = Y.y * X.x - Y.x * X.y;
	
	
	if(right==0&&left) return 0;
	if(left<0) left = -left;
	if(right<0) right = -right;
	if(left%right!=0) return 0;

	return 1;
}
inline LL sq(LL x){return x*x;}
inline LL dis(node a, node b){
	return sq(a.x-b.x) + sq(a.y-b.y);
}
LL p[4], q[4];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	// freopen("a.in", "r", stdin);
	// freopen("a.out", "w", stdout);

	int T; cin >> T;
	while(T--){
		node a, b, c;
		node A, B, C;
		ll tx, ty;
		cin >> tx >> ty; a = {tx, ty};
		cin >> tx >> ty; b = {tx, ty};
		cin >> tx >> ty; c = {tx, ty};

		cin >> tx >> ty; A = {tx, ty};
		cin >> tx >> ty; B = {tx, ty};
		cin >> tx >> ty; C = {tx, ty};

		if(!judge(a, b, c, A)){ cout << "No\n"; continue;}
		if(!judge(b, a, c, B)){ cout << "No\n"; continue;}
		if(!judge(c, a, b, C)){ cout << "No\n"; continue;}
		
		// if(dis(a,b)!=dis(A,B)){ cout << "No\n"; continue;}
		// if(dis(a,c)!=dis(A,C)){ cout << "No\n"; continue;}
		// if(dis(b,c)!=dis(B,C)){ cout << "No\n"; continue;}

		p[1] = dis(a,b), p[2] = dis(a,c), p[3] = dis(b,c);
		q[1] = dis(A,B), q[2] = dis(A,C), q[3] = dis(B,C);
		sort(p+1, p+4); sort(q+1, q+4);
		
		bool flag = 1;
		for(int i=1; i<=3; ++i)
		if(p[i]!=q[i]) flag = 0;
		
		
		if(flag) cout << "Yes\n";
		else cout << "No\n";
	}
}