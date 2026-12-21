#include<iostream>
using namespace std;
typedef long long ll;
struct node{ll x, y;};
inline node mid(node a, node b){
	ll x = a.x + b.x >> 1;
	ll y = a.y + b.y >> 1;
	return {x,y};
}
inline node jump(node now, node a, node b){
	ll x = a.x - now.x + b.x - now.x;
	ll y = a.y - now.y + b.y - now.y;
	return {now.x+x, now.y+y};
}
inline bool judge(node now, node a, node b, node t){
	node res = jump(now, a, b);
	node X = {res.x-now.x, res.y-now.y};
	b = jump(b, now, a);
	res = jump(now, a, b);
	// cout << "res = "<<res.x<<' '<<res.y<<endl;
	node Y = {res.x-now.x, res.y-now.y};

	// cout << "X=== "<<X.x<<' '<<X.y<<endl;
	// cout << "Y=== "<<Y.x<<' '<<Y.y<<endl;
	// t.x-a.x = L X.x + M Y.x
	// t.y-a.y = L X.y + M Y.y
	// X.y (t.x-a.x) = 
	// X.x ()

	ll left = X.y * (t.x-now.x) - X.x * (t.y-now.y);
	ll right = X.y * Y.x - X.x * Y.y;

	// cout << "left = "<<left<<endl;
	// cout << "right = "<<right<<endl;

	// left = right * M

	if(right==0&&left) return 0;
	if(left%right!=0) return 0;


	
	left = Y.y * (t.x-now.x) - Y.x * (t.y-now.y);
	right = Y.y * X.x - Y.x * X.y;
	
	
	if(right==0&&left) return 0;
	if(left%right!=0) return 0;

	return 1;
}
inline ll sq(ll x){return x*x;}
inline ll dis(node a, node b){
	return sq(a.x-b.x) + sq(a.y-b.y);
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int T; cin >> T;
	while(T--){
		node a, b, c;
		node A, B, C;
		cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
		cin >> A.x >> A.y >> B.x >> B.y >> C.x >> C.y;
		if(!judge(a, b, c, A)){ cout << "No\n"; continue;}
		if(!judge(b, a, c, B)){ cout << "No\n"; continue;}
		if(!judge(c, a, b, C)){ cout << "No\n"; continue;}
		
		if(dis(a,b)!=dis(A,B)){ cout << "No\n"; continue;}
		if(dis(a,c)!=dis(A,C)){ cout << "No\n"; continue;}
		if(dis(b,c)!=dis(B,C)){ cout << "No\n"; continue;}
		
		cout << "Yes\n";
	}
}