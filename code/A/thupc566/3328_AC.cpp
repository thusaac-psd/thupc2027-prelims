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

const int N = 2e6+5;
char s[N], t[N];
int cnt[N], n;

inline void solve(){
	scanf("%s%s", s+1, t+1);
	n = strlen(s+1);
	for (int i = 1;i<=200;i++) cnt[i] = 0;
	for (int i = 1;i<=n;i++) cnt[s[i]] ^= 1;
	n = strlen(t+1);
	for (int i = 1;i<=n;i++) cnt[t[i]] ^= 1;
	for (int i = 1;i<=200;i++) if (cnt[i]){printf("0"); return;}
	printf("1");
}

int main(){
	int t; scanf("%d", &t); while (t--) solve();
	return 0;
}