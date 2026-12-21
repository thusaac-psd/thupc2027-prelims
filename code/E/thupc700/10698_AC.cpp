#include<bits/stdc++.h>
#define fin freopen(".in","r",stdin);
#define fon freopen(".out","w",stdout);
#define intl long long
#define cha char
#define con const int
#define endl '\n'
#define ULL unsigned long long
using namespace std;
inline int input();
inline void write(int x);
con N=2e5+5;
void solve() {
	int n;
	cin >> n;
	int m = (n + 1) / 2;
	cout << m << endl;
	for (int i = 1; i <= m; ++i) {
		cout <<i+1<<" "<<min(n,i+m)<<endl;
	}
	cout.flush();
	string s;
	cin>>s;

	int p=-1;
	int First=s.find('1');

	if (s[0]=='0'&&s.back()=='0'){
		p=1;
	}else{
		int Last=s.rfind('1');
		if(s.back()=='0') {
			p=Last+2;
		} else {
			p=m+First+1;
		}
	}
	cout<<p<<endl;
	cout.flush();
}
signed main() {
//	fin;fon;
//	ios::sync_with_stdio(0);
//	cin.tie(0);cout.tie(0);
	int _=1;
//	_=input();
	while(_--)solve();
	return 0;
}
inline int input() {
	int x=0;
	int vis=1;
	char s=getchar();
	while(s<'0'||s>'9') {
		if(s=='-')vis=-1;
		s=getchar();
	}
	while(s>='0'&&s<='9') {
		x=x*10+s-'0';
		s=getchar();
	}
	return x*vis;
}
inline void write(int x) {
	if(x<0) {
		putchar('-');
		x=-x;
	}
	if(x>9)write(x/10);
	putchar(x%10+'0');
}


