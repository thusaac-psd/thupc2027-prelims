#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N = 2e5 + 9;
const ll mod = 1e9 + 7;
const ll inf = 2e15;
const ll NEG = -(1ll << 60);
int a[N];
int main(){
	int n;
	cin >> n;	
	int m = (n + 1) / 2;
	int sz = n / 2;
	cout << m << endl; 
	for(int i = 1;i <= m;i++) cout << i << ' ' << i + sz - 1 << endl;
	string s;
	cin >> s;
	for(int i = 1;i <= m;i++){
		a[i] = s[i-1] - '0';
	}
	
	if(a[1] == 1){
		for(int i = 2;i <= sz;i++){
			if(a[i] == 0){
				cout << i-1 << endl;
				return 0;
			}
		}
		cout << sz << endl;
		return 0;
	}
	
	for(int i = 2;i <= m;i++){
		if(a[i] == 1){
			cout << sz + i - 1 << endl;
			return 0;
		}	
	}
	cout << n << endl;
	return 0;
}


