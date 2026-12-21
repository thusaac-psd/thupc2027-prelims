#include <iostream>
#include <vector>
using namespace std;
const int maxn = 4e5 + 10;
int n, cnt = 1;
int dep[maxn], ll[maxn], rr[maxn], name[maxn];
vector<int> vec[50];
vector<pair<pair<int, int>, int> > ques[50];
int res[maxn];
void build(int rt, int l, int r, int dp) {
	vec[dp].push_back(rt);
	ll[rt] = l, rr[rt] = r;
	if (l == r) {
		return ;
	}
	int mid = l + r >> 1;
	if (vec[dp + 1].size()) {
		ques[dp + 1].push_back({{ll[vec[dp + 1].back()], mid}, cnt});
		name[vec[dp + 1].back()] = name[rt << 1] = cnt; cnt++;
	} 
	build(rt << 1, l, mid, dp + 1);
	build(rt << 1 | 1, mid + 1, r, dp + 1);
}
void find(int rt, int l, int r, int dp) {
	if (l == r) {
		cout << l << endl;
		return ;
	}
	int mid = l + r >> 1;
	if (res[name[rt << 1]] == 1) find(rt << 1, l, mid, dp + 1);
	else if (res[name[rt << 1]] == -1) find(rt << 1 | 1, mid + 1, r, dp + 1);
	else if (res[name[rt << 1 | 1]] == 1) find(rt << 1 | 1, mid + 1, r, dp + 1);
	else find(rt << 1, l, mid, dp + 1);
}
int main() {
	cin >> n;
	build(1, 1, n, 1);
	for (int i = 2; i < 40; i++) {
		if (vec[i].size() && !name[vec[i].back()]) {
			ques[i].push_back({{ll[vec[i].back()], rr[vec[i].back()]}, cnt});
			name[vec[i].back()] = cnt; cnt++;
		}
	}
	int cc = 0;
	for (int d = 0; d < 40; d++) {
		for (int i = 0; i < ques[d].size(); i++) {
			if (i % 2 == 0) cc++;
		}
	}
	cout << cc << endl;
	for (int d = 0; d < 40; d++) {
		for (int i = 0; i < ques[d].size(); i++) {
			if (i % 2 == 0) {
				cout << ques[d][i].first.first << ' ' << ques[d][i].first.second << endl;
			}
		}
	}
	string s;
	cin >> s;
	int id = 0;
	for (int d = 0; d < 40; d++) {
		for (int i = 0; i < ques[d].size(); i++) {
			if (i % 2 == 0) {
//				cout << ques[d][i].first.first << ' ' << ques[d][i].first.second << ' ' << s[id] << '\n';
				if (s[id] == '1') res[ques[d][i].second] = 1;
				else res[ques[d][i].second] = -1;
				id++;
			}
		}
	}
	find(1, 1, n, 1);
	return 0;
}