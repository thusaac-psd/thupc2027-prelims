#include<bits/stdc++.h>
using namespace std;
inline int check(long long x){
	while(x % 2 == 0){
		x /= 2;
	}
	while(x % 3 == 0){
		x /= 3;
	}
	return x == 1;
}
inline pair<int,int> f(long long x){
	pair<int,int> ans = {0,0};
	while(x % 2 == 0){
		x /= 2;
		ans.first++;
	}
	while(x % 3 == 0){
		x /= 3;
		ans.second++;
	}
	return ans;
}
int n;
int tmpi[105][200005],cnt[105];
long long jin2[105];
int ans[200005][4],cnta;
vector<pair<int,int> > tmpa[105];
long long a[200005];
int main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);
	int t;
	cin >> t;
	int cntn = t;
	while(t--){
		cin >> n;
		long long g = 0,sum = 0;
		cnta = 0;
		for(int i = 1;i <= n;i++){
			cin >> a[i];
			g = __gcd(a[i],g);
		}
		sort(a + 1,a + n + 1);
		for(int i = 1;i <= n;i++){
			a[i] /= g;
//			cout << a[i] << " ";
			sum += a[i];
		}
//		cout << '\n';
//		cout << sum << '\n';
		int flag = check(sum);
		for(int i = 1;i <= n;i++){
			flag &= check(a[i]);
		}
		if(!flag){
			cout << "no" << '\n';
		}else{
			pair<int,int> summ = f(sum);//first:2,second:3
			for(int i = 1;i <= n;i++){
				pair<int,int> i2 = f(a[i]);
				if(i2.first > summ.first || i2.second > summ.second){
					flag = 0;
				}
			}
			if(!flag){
				cout << "No" << '\n';
				continue;
			}
			for(int i = 1;i <= n;i++){
				pair<int,int> i2 = f(a[i]);
				tmpa[i2.first].push_back({i2.second,i});
			}
			for(int i = 0;i < summ.first;i++){
				long long jin = 0;
				for(pair<int,int> j : tmpa[i]){
					tmpi[j.first][++cnt[j.first]] = j.second;
				}
				for(int j = summ.second;j >= 0;j--){
					jin2[j] = 0;
				}
				for(int j = summ.second;j >= 0;j--){
					if((cnt[j] - jin2[j]) % 2){
						if(!j){
							flag = 0;
							break;
						}
						jin2[j - 1] += 3;
					}
					if(cnt[j] < jin2[j]){
						if(!j){
							flag = 0;
							break;
						}
						jin2[j - 1] = (jin2[j] - cnt[j]) * 3;
					}
				}
//				for(int j = 0;j <= summ.second;j++){
//					cout << cnt[j] << " ";
//				}
//				cout << '\n';
//				for(int j = 0;j <= summ.second;j++){
//					cout << jin2[j] << " ";
//				}
//				cout << '\n';
				if(!flag){
					flag = 0;
					break;
				}
				for(int j = 0;j <= summ.second;j++){
					while(jin2[j] >= 3){
						jin2[j] -= 3;
						ans[++cnta][0] = 3;
						ans[cnta][1] = tmpi[j][cnt[j]--];
						ans[cnta][2] = tmpi[j][cnt[j]--];
						ans[cnta][3] = tmpi[j][cnt[j]--];
						tmpi[j + 1][++cnt[j + 1]] = min(ans[cnta][1],min(ans[cnta][2],ans[cnta][3]));
					}
				}
//				for(int j = 0;j <= summ.second;j++){
//					cout << cnt[j] << " ";
//				}
//				cout << '\n';
				for(int j = 0;j <= summ.second;j++){
					if(cnt[j] % 2){
//						cout << "...";
//						exit(0);
					}
					assert(cnt[j] % 2 == 0);
					for(int k = 1;k <= cnt[j] / 2;k++){
						ans[++cnta][0] = 2;
						ans[cnta][1] = tmpi[j][k * 2 - 1];
						ans[cnta][2] = tmpi[j][k * 2];
						tmpi[j][k] = min(tmpi[j][k * 2 - 1],tmpi[j][k * 2]);
					}
					cnt[j] /= 2;
				}
//				cout << "\n\n\n";
			}
			if(flag){
				for(pair<int,int> j : tmpa[summ.first]){
					tmpi[j.first][++cnt[j.first]] = j.second;
				}
				for(int j = 0;j < summ.second;j++){
					while(cnt[j]){
						assert(cnt[j] % 3 == 0);
						ans[++cnta][0] = 3;
						ans[cnta][1] = tmpi[j][cnt[j]--];
						ans[cnta][2] = tmpi[j][cnt[j]--];
						ans[cnta][3] = tmpi[j][cnt[j]--];
						tmpi[j + 1][++cnt[j + 1]] = min(ans[cnta][1],min(ans[cnta][2],ans[cnta][3]));
					}
				}
				cout << "yes\n";
				cout << cnta << '\n';
				for(int i = 1;i <= cnta;i++){
					cout << ans[i][0] << " " << ans[i][1] << " " << ans[i][2];
					n -= ans[i][0] - 1;
					if(ans[i][0] == 3){
						cout << " " << ans[i][3];
					}
					cout << '\n';
					assert(a[ans[i][1]] == a[ans[i][2]]);
					if(ans[i][0] == 3){
						assert(a[ans[i][3]] == a[ans[i][2]]);
					}
					if(ans[i][0] == 2){
						a[min(ans[i][1],ans[i][2])] *= 2;
						a[max(ans[i][1],ans[i][2])] = -max(ans[i][1],ans[i][2]);
					}else{
						a[min(ans[i][1],min(ans[i][2],ans[i][3]))] *= 3;
						for(int j = 1;j <= 3;j++){
							if(ans[i][j] != min(ans[i][1],min(ans[i][2],ans[i][3]))){
								a[ans[i][j]] = -ans[i][j];
							}
						}
					}
				}
				assert(n == 1);
				cntn--;
			}else{
				cout << "no\n";
			}
			for(int i = 0;i <= 100;i++){
				cnt[i] = 0;
				tmpa[i].clear();
			}
		}
	}
	return 0;
}