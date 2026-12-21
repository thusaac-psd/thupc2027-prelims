#include<bits/stdc++.h>
#define pb push_back
#define popcnt __builtin_popcountll
#define debug printf("Passed line %d\n", __LINE__)

using namespace std;
typedef long long ll;
typedef vector<int> vint;
typedef pair<int, int> PII;

template<typename T> inline void read(T &x){
	x = 0; bool F = 0; char c = getchar();
	for (;!isdigit(c);c = getchar()) if (c == '-') F = 1;
	for (;isdigit(c);c = getchar()) x = x*10+(c^48);
	if (F) x = -x;
}

template<typename T1, typename ...T2> inline void read(T1 &x, T2 &...y){read(x), read(y...);}

template<typename T> inline void checkmax(T &x, const T &y){if (x<y) x = y;}

template<typename T> inline void checkmin(T &x, const T &y){if (x>y) x = y;}

const int N = 4;

struct Data{

	__int128 x, y;

	inline void f(){read(x, y);}

};

Data b[4];
int ans;

Data operator + (const Data &x, const Data &y){return (Data){x.x+y.x, x.y+y.y};}

Data operator - (const Data &x, const Data &y){return (Data){x.x-y.x, x.y-y.y};}

bool operator == (const Data &x, const Data &y){return x.x == y.x && x.y == y.y;}

bool operator != (const Data &x, const Data &y){return !(x == y);}

inline bool make(Data c, Data a, Data b){
	// printf("%lld %lld %lld %lld %lld %lld\n", c.x, c.y, a.x, a.y, b.x, b.y);
	__int128 t, up, d;
	up = c.x*a.y - c.y*a.x, d = b.x*a.y-a.x*b.y;
	if (up%d) return 0;
	t = up/d;
	if (a.x){
		up = c.x - t*b.x;
		if (up%a.x) return 0;
		return 1;
	}
	up = c.y - t*b.y;
	if (up%a.y) return 0;
	return 1;
}

void dfs(int step, Data a[4]){
	if (ans) return;
	if ((a[1]-b[1])!=(a[2]-b[2]) || (a[1]-b[1])!=(a[3]-b[3]));
	else{
		Data y = a[1]-b[1];
		if (make(y, (a[2]-a[1])+(a[3]-a[1]), (a[3]-a[2])+(a[1]-a[2]))) ans = 1;
	}
	if (step == 4){
		return;
	}
	Data tmp[4]; Data sum = a[1]+a[2]+a[3];
	for (int i = 1;i<=3;i++){
		for (int j = 1;j<=3;j++) tmp[j] = a[j];
		tmp[i] = (sum-a[i])-a[i];
		dfs(step+1, tmp);
	}
}

inline void solve(){
	Data a[4]; ans = 0;
	a[1].f(); a[2].f(); a[3].f();
	b[1].f(); b[2].f(); b[3].f();
	dfs(0, a);
	if (ans) printf("Yes\n");
	else printf("No\n");
}

int main(){
	int t; read(t); while (t--) solve();
	return 0;
}