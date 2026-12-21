#include<bits/stdc++.h>
using namespace std;
const int N = 1000010;
namespace cza{
	int T;
	int n;
	char a[N];
	struct Range{
		int l, r;
	};
	Range st[N];
	int top;
	int ans[N], acnt;
	void caozuo(int x){
		ans[++acnt] = x;
	}
	void solvepre(int l, int r){
		if(r - l + 1 == 1){
			caozuo(l - 2);
			caozuo(l - 1);
		}else{
			if(l == 3){
				caozuo(1);
				caozuo(2);
				solvepre(r, r);
			}else{
				caozuo(2);
				caozuo(1);
				caozuo(l);
			}
		}
	}
	void solvesuf(int l, int r){
		if(r - l + 1 == 1){
			caozuo(r + 2);
			caozuo(r + 1);
		}else{
			if(r == n - 2){
				caozuo(n);
				caozuo(n - 1);
				solvesuf(l, l);
			}else{
				caozuo(n - 1);
				caozuo(n);
				caozuo(r);
			}
		}
	}
	int main(){
//		freopen("in.in", "r", stdin);
//		freopen("out.out", "w", stdout);
		ios::sync_with_stdio(0), cin. tie(0), cout. tie(0);
		cin >> T;
		while(T--){
			cin >> n;
			cin >> (a + 1);
			int f = 0;
			for(int i = 1; i <= n; i++){
				int cc = 1;
				if(i == 1 or a[i - 1] == a[i]) cc++;
				if(i == n or a[i + 1] == a[i]) cc++;
				if(cc >= 3){
					f = 1;
					break;
				}
			}
//			cout << n << '\n';
//			cout << (a + 1) << '\n';
			if(!f){
				cout << -1 << '\n';
				continue;
			}
			top = 0;
			acnt = 0;
			for(int i = 1; i <= n; i++){
				if(a[i] == '1'){
					if(!top){
						st[++top] = {i, i};
					}else{
						if(st[top]. r == i - 1) st[top]. r++;
						else st[++top] = {i, i};
					}
				}
				if(st[top]. r - st[top]. l + 1 == 3){
					caozuo(st[top]. l + 1);
					top--;
				}
				if(a[i] == '0'){
					while(top > 1 and st[top]. l - st[top - 1]. r - 1 >= 3){
						if(st[top]. l == n){
							int len = st[top - 1]. r - st[top - 1]. l + 1;
							if(len == 1){
								caozuo(st[top - 1]. r + 2);
								caozuo(st[top - 1]. r + 1);
								caozuo(n);
								top -= 2;
							}else{
								caozuo(n - 2);
								caozuo(st[top - 1]. r);
								caozuo(n - 1);
								top -= 2;
							}
						}else{
							int len = st[top]. r - st[top]. l + 1;
							if(len == 1){
								caozuo(st[top]. l - 2);
								caozuo(st[top]. l - 1);
								top--;
								st[top]. r++;
							}else{
								caozuo(st[top - 1]. r + 2);
								caozuo(st[top]. l);
								top--;
								st[top]. r += 2;
							}
							if(st[top]. r - st[top]. l + 1 >= 3) caozuo(st[top]. r - 1), st[top]. r -= 3;
							if(st[top]. r - st[top]. l + 1 == 0) top--;
						}
					}
				}
			}
			while(top > 1 and st[top]. l - st[top - 1]. r - 1 >= 3){
				if(st[top]. l == n){
					int len = st[top - 1]. r - st[top - 1]. l + 1;
					if(len == 1){
						caozuo(st[top - 1]. r + 2);
						caozuo(st[top - 1]. r + 1);
						caozuo(n);
						top -= 2;
					}else{
						caozuo(n - 2);
						caozuo(st[top - 1]. r);
						caozuo(n - 1);
						top -= 2;
					}
				}else{
					int len = st[top]. r - st[top]. l + 1;
					if(len == 1){
						caozuo(st[top]. l - 2);
						caozuo(st[top]. l - 1);
						top--;
						st[top]. r++;
					}else{
						caozuo(st[top - 1]. r + 2);
						caozuo(st[top]. l);
						top--;
						st[top]. r += 2;
					}
					if(st[top]. r - st[top]. l + 1 >= 3) caozuo(st[top]. r - 1), st[top]. r -= 3;
					if(st[top]. r - st[top]. l + 1 == 0) top--;
				}
			}
//			for(int i = 1; i <= top; i++){
//				cout << st[i]. l << ' ' << st[i]. r << '\n';
//			}
			if(top){
				if(st[1]. l == 1 and st[1]. r == 2){
					caozuo(1);
					for(int i = 1; i < top; i++) st[i] = st[i + 1];
					top--;
				}
				if(st[top]. l == n - 1 and st[top]. r == n){
					caozuo(n);
					top--;
				}
				if(top){
					if(st[1]. l == 3 and st[1]. r == 4){
						caozuo(1);
						caozuo(3);
						st[1]. l = st[1]. r = 1;
						for(int i = 1; i <= n; i++){
							a[i] = '0';
						}
						for(int i = 1; i <= top; i++){
							for(int j = st[i]. l; j <= st[i]. r; j++){
								a[j] = '1';
							}
						}
						top = 0;
						for(int i = 1; i <= n; i++){
							if(a[i] == '1'){
								if(!top){
									st[++top] = {i, i};
								}else{
									if(st[top]. r == i - 1) st[top]. r++;
									else st[++top] = {i, i};
								}
							}
							if(st[top]. r - st[top]. l + 1 == 3){
								caozuo(st[top]. l + 1);
								top--;
							}
							while(top > 1 and st[top]. l - st[top - 1]. r - 1 >= 3){
								if(st[top]. l == n){
									int len = st[top - 1]. r - st[top - 1]. l + 1;
									if(len == 1){
										caozuo(st[top - 1]. r + 2);
										caozuo(st[top - 1]. r + 1);
										caozuo(n);
										top -= 2;
									}else{
										caozuo(n - 2);
										caozuo(st[top - 1]. r);
										caozuo(n - 1);
										top -= 2;
									}
								}else{
									int len = st[top]. r - st[top]. l + 1;
									if(len == 1){
										caozuo(st[top]. l - 2);
										caozuo(st[top]. l - 1);
										top--;
										st[top]. r++;
									}else{
										caozuo(st[top - 1]. r + 2);
										caozuo(st[top]. l);
										top--;
										st[top]. r += 2;
									}
									if(st[top]. r - st[top]. l + 1 >= 3) caozuo(st[top]. r - 1), st[top]. r -= 3;
									if(st[top]. r - st[top]. l + 1 == 0) top--;
								}
							}
						}
					}else if(st[top]. l == n - 3 and st[top]. r == n - 2){
						caozuo(n);
						caozuo(n - 2);
						st[top]. l = st[top]. r = n;
//						for(int i = 1; i <= top; i++){
//							cout << st[i]. l << ' ' << st[i]. r << '\n';
//						}
						while(top > 1 and st[top]. l - st[top - 1]. r - 1 >= 3){
							if(st[top]. l == n){
								int len = st[top - 1]. r - st[top - 1]. l + 1;
								if(len == 1){
									caozuo(st[top - 1]. r + 2);
									caozuo(st[top - 1]. r + 1);
									caozuo(n);
									top -= 2;
								}else{
									caozuo(n - 2);
									caozuo(st[top - 1]. r);
									caozuo(n - 1);
									top -= 2;
								}
							}else{
								int len = st[top]. r - st[top]. l + 1;
								if(len == 1){
									caozuo(st[top]. l - 2);
									caozuo(st[top]. l - 1);
									top--;
									st[top]. r++;
								}else{
									caozuo(st[top - 1]. r + 2);
									caozuo(st[top]. l);
									top--;
									st[top]. r += 2;
								}
								if(st[top]. r - st[top]. l + 1 >= 3) caozuo(st[top]. r - 1), st[top]. r -= 3;
								if(st[top]. r - st[top]. l + 1 == 0) top--;
							}
						}
					}
				
					if(top){
						if(st[1]. l == 1 and st[1]. r == 2){
							caozuo(1);
							for(int i = 1; i < top; i++) st[i] = st[i + 1];
							top--;
						}
						if(st[top]. l == n - 1 and st[top]. r == n){
							caozuo(n);
							top--;
						}
						if(top){
							if(st[1]. l > 2){
								for(int i = 1; i <= top; i++){
									solvepre(st[i]. l, st[i]. r);
								}
							}else if(st[top]. r < n - 1){
								for(int i = top; i >= 1; i--){
									solvesuf(st[i]. l, st[i]. r);
								}
							}else assert(0);
						}
					}
				}
			}
			cout << acnt << '\n';
			for(int i = acnt; i >= 1; i--){
				cout << ans[i] << ' ';
			}
			cout << '\n';
		}
		return 0;
	}
}
signed main(){
	return cza::main();
}