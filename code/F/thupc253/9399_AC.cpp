//奇跡を信じて，願いを叶えて
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned long long
#define Air
namespace io{
	inline int read(){
		int f = 1, t = 0; char ch = getchar();
		while(ch < '0' || ch > '9'){if(ch == '-') f = -f; ch = getchar();}
		while(ch >= '0' && ch <= '9'){t = t * 10 + ch - '0'; ch = getchar();}
		return t * f;
	}
	inline void write(int x){
		if(x < 0){putchar('-'); x = -x;}
		if(x >= 10){write(x / 10);}
		putchar(x % 10 + '0');
	}
}
using namespace io;
int n;
const int N = 2e5 + 10;
vector<int> pos[100][100];
int val2[N], val3[N];
struct Node{
	int op;
	int a, b, c;
};
vector<Node> res;
int a[N];
void work(){
	n = read();
	res.clear();
	for(int i = 0; i <= 60; i++){
		for(int j = 0; j <= 60; j++){
			pos[i][j].clear();
		}
	}
	int npos = 0;
	int sum = 0;
	int tmp3 = 100, tmp2 = 100;
	bool Flg = 1;
	for(int i = 1; i <= n; i++){
		a[i] = read();
		int val = a[i];
		sum += val;
		int cnt2 = 0, cnt3 = 0;
		while(val % 2 == 0){
			val /= 2;
			cnt2 ++;
		}
		while(val % 3 == 0){
			val /= 3;
			cnt3 ++;
		}
		val2[i] = cnt2;
		tmp2 = min(tmp2, cnt2);
		val3[i] = cnt3;
		tmp3 = min(tmp3, cnt3);
		// if(val){
			// pos[cnt2][cnt3].push_back(i);
		// }
		if(i == 1){
			npos = val;
		}
		if(val != npos){
			// cout << "No\n";
			// return ;
			Flg = 0;
		}
	}
	if(!Flg){
		cout << "No\n";
		return ;
	}
	for(int i = 1; i <= n; i++){
		val2[i] -= tmp2;
		val3[i] -= tmp3;
		pos[val2[i]][val3[i]].push_back(i);
	}
	int c2 = 0, c3 = 0;
	while(sum % 2 == 0){
		c2 ++;
		sum /= 2;
	}
	while(sum % 3 == 0){
		c3 ++;
		sum /= 3;
	}
	if(sum != npos){
		cout << "No\n";
		return ;
	}
	c2 -= tmp2;
	c3 -= tmp3;
	if(c2 < 0 || c3 < 0){
		cout << "No\n";
		return ;
	}
	for(int j = 0; j <= c3; j++){
		// for(int i = 0; i <= c2; i++){
			// sort(pos[i][j].begin(), pos[i][j].end());
		// }
		if(j != c3){
			for(int i = c2; i >= 0; i--){
				if(pos[i][j].size() % 3){
					// cerr << i << ' ' << j << ' ' << pos[i][j].size() % 3 << '\n';
					int com =  3 - pos[i][j].size() % 3;
					bool flg = 0;
					for(int k = i - 1; k >= 0; k--){
						com *= 2;
						// cerr << com << '\n';
						if(pos[k][j].size() >= com){
							//work
							flg = 1;
							while(com){
								com -= 2;
								int t1 = pos[k][j].back();
								pos[k][j].pop_back();
								int t2 = pos[k][j].back();
								pos[k][j].pop_back();
								pos[k + 1][j].push_back(min(t2, t1));
								res.push_back({2, t2, t1});
							}
							for(int t = k + 1; t <= i - 1; t++){
								while(pos[t][j].size()){
									int t1 = pos[t][j].back();
									pos[t][j].pop_back();
									int t2 = pos[t][j].back();
									pos[t][j].pop_back();
									pos[t + 1][j].push_back(min(t2, t1));
									res.push_back({2, t2, t1});
								}
							}
							break;
						}
						else{
							com -= pos[k][j].size();
						}
					}
					if(!flg){
						cout << "No\n";
						return ;
					}
				}
			}
		}

		if(j != c3){
			for(int t = c2; t >= 0; t--){
				while(pos[t][j].size()){
					int t1 = pos[t][j].back();
					pos[t][j].pop_back();
					int t2 = pos[t][j].back();
					pos[t][j].pop_back();
					int t3 = pos[t][j].back();
					pos[t][j].pop_back();	
					pos[t][j + 1].push_back(min(t3, min(t2, t1)));
					res.push_back({3, t3, t2, t1});
				}
			}
		}
		else{
			for(int t = 0; t < c2; t++){
				if(pos[t][j].size() % 2){
					cout << "No\n";
					return ;
				}
				while(pos[t][j].size()){
					int t1 = pos[t][j].back();
					pos[t][j].pop_back();
					int t2 = pos[t][j].back();
					pos[t][j].pop_back();
					pos[t + 1][j].push_back(min(t2, t1));
					res.push_back({2, t2, t1});
				}
			}
		}
	}
	cout << "Yes\n";
	cout << res.size() << '\n';
	for(auto y : res){
		if(y.a > y.b) swap(y.a, y.b);
		if(y.op == 3) if(y.b > y.c) swap(y.b, y.c);
		if(y.a > y.b) swap(y.a, y.b);
		if(y.op == 3) if(y.b > y.c) swap(y.b, y.c);
		if(y.a > y.b) swap(y.a, y.b);
		if(y.op == 3) if(y.b > y.c) swap(y.b, y.c);
		if(y.op == 2){
			cout << 2 << ' ' << y.a << ' ' << y.b << '\n';
		}
		else{
			cout << 3 << ' ' << y.a << ' ' << y.b << ' ' << y.c << '\n';
		}
	}
}
signed main() {
#ifndef Air
	freopen(".in","r",stdin);
	freopen(".out","w",stdout);
#endif
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	int TCS = read();
	while(TCS --){
		work();
	}
	return 0;
}