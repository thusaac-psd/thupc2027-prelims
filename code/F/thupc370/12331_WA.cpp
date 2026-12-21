#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int T, n, cnt[100][100];
vector<int> who[100][100];
struct node{
	int x, y; 
}nd[N];
long long a[N], sum;
long long ag;
long long gcd(long long a, long long b){
	if (a == 0){
		return b;
	}
	return gcd(b % a, a);
}
void solve(){
	memset(cnt, 0, sizeof(cnt));
	ag = 0;
	sum = 0;
	cin >> n;
	for (int i = 1; i <= n; ++i){
		cin >> a[i];
		ag = gcd(ag, a[i]);
	}
	for (int i = 1; i <= n; ++i){
		nd[i].x = 0;
		nd[i].y = 0;
		a[i] /= ag;
		sum += a[i];
		while(a[i] % 2 == 0){
			a[i] /= 2;
			++nd[i].x;
		}
		while(a[i] % 3 == 0){
			a[i] /= 3;
			++nd[i].y;
		}
		if (a[i] != 1){
			cout << "No\n";
			return;
		}
		++cnt[nd[i].x][nd[i].y];
	}
	long long xx = 0, yy = 0;
	while(sum % 2 == 0){
		sum /= 2;
		++xx;
	}
	while(sum % 3 == 0){
		sum /= 3;
		++yy;
	}
	if (sum != 1){
		
		cout << "No\n";
		return;
	}
	for (int i = 0; i <= 70; ++i){
		for (int j = 0; j <= 70; ++j){
			if (cnt[i][j] % 6){
				if (cnt[i][j] % 6 == 1){
					if (i == xx && j == yy){
						cout << "Yes\n";
						return;
					}
					cout << "No\n";
					return;
				}
				else if (cnt[i][j] % 6 == 2){
					cnt[i][j] -= 2;
					++cnt[i + 1][j];
				}
				else if (cnt[i][j] % 6 == 3){
					cnt[i][j] -= 3;
					++cnt[i][j + 1];
				}
				else if (cnt[i][j] % 6 == 4){
					cnt[i][j] -= 4;
					cnt[i + 1][j] += 2;
				}
				else{
					cnt[i][j] -= 5;
					++cnt[i + 1][j];
					++cnt[i][j + 1];
				}
			}
		}
	}
	return;
}
int main(){
	ios::sync_with_stdio(0);
	//cin.tie(0);
	cin >> T;
	while(T--){
		solve();
	}
	return 0;
}

