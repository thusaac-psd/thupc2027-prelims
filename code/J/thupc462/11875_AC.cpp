#include <bits/stdc++.h>
#define pii pair <int , int>
#define pb push_back
#define fi first
#define se second
#define fastio std::ios::sync_with_stdio(false) , std::cin.tie(0) , std::cout.tie(0);
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using namespace std;

const int MAXN = 3e5 + 10;
int TCNT , n , a[MAXN];
string s;

vector <int> ans;

void solve(){
	cin >> n;
	cin >> s;
	for(int i = 1 ; i <= n ; i++) a[i] = s[i - 1] - '0';
	
	ans.clear();
	int pos = -1 , l = -1 , r = -1;
	for(int i = 1 ; i <= n - 2 ; i++){
		if(a[i] == a[i + 1] && a[i + 1] == a[i + 2]){
			pos = i;
			break;
		}
	}

	if(pos == -1){
		if(a[1] == a[2]){
			l = 1 , r = 2;
			if(a[1] == 1){
				a[1] ^= 1 , a[2] ^= 1;
				ans.pb(1);
			} 
		}
		else if(a[n - 1] == a[n]){
			l = n - 1 , r = n;
			if(a[n] == 1){
				a[n - 1] ^= 1 , a[n] ^= 1;
				ans.pb(n);
			}
		}
		else{
			cout << -1 << '\n';
			return;
		}
	}
	else{
		l = pos , r = pos + 2;
		if(a[l] == 1){
			a[l] ^= 1 , a[l + 1] ^= 1 , a[l + 2] ^= 1;
			ans.pb(l + 1);
		}
	}

	while(l - 1 >= 1 && a[l - 1] == 0) l--;
	while(r + 1 <= n && a[r + 1] == 0) r++;

	while(!(l == 1 && r == n)){
		if(l == 1){
			int cnt = 1;
			while(cnt + 1 <= 3 && r + (cnt + 1) <= n && a[r + (cnt + 1)] == 1) cnt++;
			if(cnt == 3){
				a[r + 1] = a[r + 2] = a[r + 3] = 0;
				ans.pb(r + 2);
			}
			if(cnt == 2){
				if(r + 2 == n){
					a[r + 1] = a[r + 2] = 0;
					ans.pb(n);
				}
				else if(r == 2){
					a[r + 1] = a[r + 2] = 0;
					ans.pb(1) , ans.pb(3) , ans.pb(1);
				}
				else{
					a[r + 1] = a[r + 2] = 0;
					ans.pb(2) , ans.pb(r + 1) , ans.pb(1);
				}
			}
			if(cnt == 1){
				a[r + 1] = 0;
				ans.pb(r - 1) , ans.pb(r);
			}

			while(l - 1 >= 1 && a[l - 1] == 0) l--;
			while(r + 1 <= n && a[r + 1] == 0) r++;
			continue;
		}
		if(r == n){
			int cnt = 1;
			while(cnt + 1 <= 3 && l - (cnt + 1) >= 1 && a[l - (cnt + 1)] == 1) cnt++;
			
			if(cnt == 3){
				a[l - 1] = a[l - 2] = a[l - 3] = 0;
				ans.pb(l - 2);
			}
			if(cnt == 2){
				if(l - 2 == 1){
					a[l - 1] = a[l - 2] = 0;
					ans.pb(1);
				}
				else if(l == n - 1){
					a[l - 1] = a[l - 2] = 0;
					ans.pb(n) , ans.pb(n - 2) , ans.pb(n);
				}
				else{
					a[l - 1] = a[l - 2] = 0;
					ans.pb(n - 1) , ans.pb(l - 1) , ans.pb(n);
				}
			}
			if(cnt == 1){
				a[l - 1] = 0;
				ans.pb(l + 1) , ans.pb(l);
			}

			while(l - 1 >= 1 && a[l - 1] == 0) l--;
			while(r + 1 <= n && a[r + 1] == 0) r++;
			
			continue;
		}

		int cntl = 1 , cntr = 1;
		while(cntl + 1 <= 3 && l - (cntl + 1) >= 1 && a[l - (cntl + 1)] == 1) cntl++;
		while(cntr + 1 <= 3 && r + (cntr + 1) <= n && a[r + (cntr + 1)] == 1) cntr++;

		if(cntl == 3){
			a[l - 3] ^= 1 , a[l - 2] ^= 1 , a[l - 1] ^= 1;
			ans.pb(l - 2);

			while(l - 1 >= 1 && a[l - 1] == 0) l--;
			while(r + 1 <= n && a[r + 1] == 0) r++;
			continue;
		}
		if(cntr == 3){
			a[r + 1] ^= 1 , a[r + 2] ^= 1 , a[r + 3] ^= 1;
			ans.pb(r + 2);

			while(l - 1 >= 1 && a[l - 1] == 0) l--;
			while(r + 1 <= n && a[r + 1] == 0) r++;
			continue;
		}

		if(cntr == 2 && r + 2 == n){
			a[r + 1] = a[r + 2] = 0;
			ans.pb(n);

			while(l - 1 >= 1 && a[l - 1] == 0) l--;
			while(r + 1 <= n && a[r + 1] == 0) r++;
			continue;
		}
		if(cntl == 2 && l - 2 == 1){
			a[l - 1] = a[l - 2] = 0;
			ans.pb(1);

			while(l - 1 >= 1 && a[l - 1] == 0) l--;
			while(r + 1 <= n && a[r + 1] == 0) r++;
			continue;
		}

		if(cntl == 2 && cntr == 2){
			ans.pb(l + 1) , ans.pb(r + 1) , ans.pb(l);
			a[r + 1] = a[r + 2] = a[l - 1] = 0;
		}
		if(cntl == 1 && cntr == 2){
			ans.pb(l + 1) , ans.pb(r + 1) , ans.pb(l);
			a[r + 1] = a[r + 2] = a[l - 1] = 0;
		}
		if(cntl == 2 && cntr == 1){
			ans.pb(r - 1) , ans.pb(l - 1) , ans.pb(r);
			a[l - 1] = a[l - 2] = a[r + 1] = 0;
		}
		if(cntl == 1 && cntr == 1){
			if(l == 2){
				ans.pb(r - 1) , ans.pb(r);
				a[l] = 1 , a[r + 1] = 0;
				l++; //右 1 往左挪
			}
			else if(r == n - 1){
				ans.pb(l + 1) , ans.pb(l);
				a[r] = 1 , a[l - 1] = 0;
				r--; //左 1 往右挪
			}
			else{
				ans.pb(r - 1) , ans.pb(r);
				a[l] = 1 , a[r + 1] = 0;
				l++; //右 1 往左挪
			}
		}

		while(l - 1 >= 1 && a[l - 1] == 0) l--;
		while(r + 1 <= n && a[r + 1] == 0) r++;
	}

	reverse(ans.begin() , ans.end());
	cout << ans.size() << '\n';
	for(int i : ans) cout << i << ' ';
	cout << '\n';
	return;
}

int main(){
	fastio;
	cin >> TCNT;
	while(TCNT--) solve();
	return 0;
}
/*
J
当最后一个 1 不在后两位，且 2 \times cnt_1 \le n-1 时，存在简单构造
感觉是很难无解的
你还有一个 \lfloor \dfrac{n}{3} \rfloor 的翻转成全 1 做的方案
11110000 能做吗？哦这个怎么只需要两次操作，绷
正难则反？因为倒着操作好像比较自由，就是每次选择一个位置以及其所在的同色连续段中，左侧至多一个元素与右侧至多一个元素进行翻转。
哦应该是一侧只要还有相反的颜色就必须在这侧选一个，否则才可能不选
等价于下面三种操作之一？
同色连续段任选三个，首尾段任选两个，以及如果整个同色任选一个。但感觉最后一个大概率没用


*/