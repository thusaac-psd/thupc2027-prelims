#include <bits/stdc++.h>
#define int long long
using namespace std;

struct op{
	int d, x, y, z;
};

int a[200010];
vector < int > d[210][210];
int req[210];
int num2 = 0, num3 = 0;
vector < op > ans;

void clr(){
	for (int i = 0; i <= num2; i++) for (int j = 0; j <= num3; j++) d[i][j].clear();
	ans.clear();
	for (int j = 0; j <= num3; j++) req[j] = 0;
}

int slv(){
	for (int i = 0; i < num2; i++){
		for (int j = 0; j <= num3; j++) req[j] = 0;
		int lst = 0;
		for (int j = num3; j >= 0; j--){
			if (lst){
				if (d[i][j].size() % 2 == 1){
					int can = d[i][j].size() / 2;
					req[j] = min((lst - 1) / 2, can) * 2 + 1;
					lst -= req[j];
					req[j] = lst;
				}
				else{
					int can = d[i][j].size() / 2;
					req[j] = min(lst / 2, can) * 2;
					lst -= req[j];
					req[j] = lst;
				}
			}
			else{
				if (d[i][j].size() % 2 == 1){
					req[j] = 1;
					lst = 1;
				}
			}
			lst *= 3;
			//cout << "J:" << j << " " << "lst:" << lst << endl;
		}
		if (lst > 0){
			//cout << "lst!=0 :: " << lst << endl;
			return 0;
		}
		for (int j = 0; j < num3; j++){
			while (req[j + 1]){
				int qw1 = d[i][j].back();
				d[i][j].pop_back();
				int qw2 = d[i][j].back();
				d[i][j].pop_back();
				int qw3 = d[i][j].back();
				d[i][j].pop_back();
				ans.push_back({3, qw1, qw2, qw3});
				int nw = min(qw1, min(qw2, qw3));
				d[i][j + 1].push_back(nw);
				req[j + 1]--;
			}
		}
		for (int j = 0; j <= num3; j++){
			if (d[i][j].size() % 2 == 1){
				//cout << "!%2==1 :: " << i << " " << j << endl;
				return 0;
			} 
			while (d[i][j].size()){
				int qw1 = d[i][j].back();
				d[i][j].pop_back();
				int qw2 = d[i][j].back();
				d[i][j].pop_back();
				ans.push_back({2, qw1, qw2, 0});
				int nw = min(qw1, qw2);
				d[i + 1][j].push_back(nw);
			}
		}
	}
	int i = num2;
	for (int j = 0; j < num3; j++){
		if (d[i][j].size() % 3 != 0) return 0;
		while (d[i][j].size()){
			int qw1 = d[i][j].back();
			d[i][j].pop_back();
			int qw2 = d[i][j].back();
			d[i][j].pop_back();
			int qw3 = d[i][j].back();
			d[i][j].pop_back();
			ans.push_back({3, qw1, qw2, qw3});
			int nw = min(qw1, min(qw2, qw3));
			d[i][j + 1].push_back(nw);
		}
	}
	//cout << "!!!" << endl;
	if (d[num2][num3].size()) return 1;
	else return 0;
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin >> T;
	while (T--){
		int n;
		cin >> n;
		int sum = 0;
		for (int i = 1; i <= n; i++){
			cin >> a[i];
			sum += a[i];
		}
		int qw = a[1];
		for (int i = 2; i <= n; i++) qw = __gcd(qw, a[i]);
		//cout << "qw: " << qw << endl;
		for (int i = 1; i <= n; i++){
			a[i] /= qw;
		}
		sum /= qw;
		num2 = 0, num3 = 0;
		int awa = sum;
		while (awa != 1){
			if (awa % 2 == 0){
				awa /= 2;
				num2++;
			}
			else break;
		}
		while (awa != 1){
			if (awa % 3 == 0){
				awa /= 3;
				num3++;
			}
			else break;
		}
		//cout << "&" << awa << endl; 
		if (awa != 1) cout << "No" << endl;
		else{
			int flg = 0;
			for (int i = 1; i <= n; i++){
				if (sum % a[i] != 0) flg = 1;
				else{
					int pos2 = 0, pos3 = 0;
					awa = sum / a[i];
					while (awa != 1){
						if (awa % 2 == 0){
							awa /= 2;
							pos2++;
						}
						else break;
					}
					while (awa != 1){
						if (awa % 3 == 0){
							awa /= 3;
							pos3++;
						}
						else break;
					}
					if (awa != 1){
						flg = 1;
						break;
					}
					//cout << "id:" << i << "pos:" << num2 - pos2 << "," << num3 - pos3 << endl;
					d[num2 - pos2][num3 - pos3].push_back(i);
				}
			}
			if (flg) cout << "No" << endl;
			else{
				int hvans = slv();
				if (hvans){
					cout << "Yes" << endl;
					cout << ans.size() << endl;
					for (int i = 0; i < ans.size(); i++){
						if (ans[i].d == 2){
							cout << 2 << " " << ans[i].x << " " << ans[i].y << endl;
						}
						else{
							cout << 3 << " " << ans[i].x << " " << ans[i].y << " " << ans[i].z << endl;
						}
					}
				}
				else{
					//cout << "TAT" << endl;
					cout << "No" << endl;
				}
			}
		}
		clr();
	}
	return 0;
} 
/*
1
8
1 1 1 2 2 2 3 6

1
11
1 1 1 3 3 3 3 3 9 27 54
*/