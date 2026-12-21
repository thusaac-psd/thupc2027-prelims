#include<bits/stdc++.h>
using namespace std;
#define int long long
#define inf 1e18
#define MOD 998244353
#define L(i,a,b) for(int i=a; i<=b; i++)
// #define MOD 1000000007
#define bint __int128

int p[3][2], q[3][2];

bool check1 () {
	L(i,0,2) {
		int num1 = i, num2 = (i+1)%3;
		int b1 = (p[num1][0]-p[num2][0])*(p[num1][0]-p[num2][0])+(p[num1][1]-p[num2][1])*(p[num1][1]-p[num2][1]);
		int b2 = (q[num1][0]-q[num2][0])*(q[num1][0]-q[num2][0])+(q[num1][1]-q[num2][1])*(q[num1][1]-q[num2][1]);
		if (b1 != b2) return false;
	}
	return true;
}

bool check2 (int num) {
	int num1 = (num-1+3)%3, num2 = (num+1)%3;
	int a1 = p[num1][0]+p[num2][0]-2*p[num][0];
	int a2 = p[num1][1]+p[num2][1]-2*p[num][1];
	int b1 = 2*p[num1][0]-p[num2][0]-p[num][0];
	int b2 = 2*p[num1][1]-p[num2][1]-p[num][1];
	int j1 = a1*(q[num][1]-p[num][1])-a2*(q[num][0]-p[num][0]);
	int j2 = a1*b2-a2*b1;
	if (j1/j2*j2 != j1) return false;
	int j = j1/j2;
	int i1 = q[num][0]-p[num][0]-j*b1;
	if (i1/a1*a1 != i1) return false;
	return true;
}

void solve()
{
	L(i,0,2) L(j,0,1) cin >> p[i][j];
	L(i,0,2) L(j,0,1) cin >> q[i][j];
	if (!check1()) {
		cout << "No\n";
		return;
	}
	L(i,0,2) {
		if (!check2(i)) {
			cout << "No\n";
			return;
		}
	}
	cout << "Yes\n";
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T=1;
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}