#include <iostream>
#include <vector>
using namespace std;
const int maxn = 4e5 + 10;
int n, cnt;
int dep[maxn], ll[maxn], rr[maxn], name[maxn];
vector<int> vec[50];
vector<pair<int, int> > ques;
int res[maxn];
void build(int rt, int l, int r, int dp) {
	vec[dp].push_back(rt);
	ll[rt] = l, rr[rt] = r;
	if (l == r) {
		return ;
	}
	int mid = l + r >> 1;
	if (vec[dp + 1].size()) {
		ques.push_back({ll[vec[dp + 1].back()], mid});
		name[vec[dp + 1].back()] = name[rt << 1] = cnt; cnt++;
	} else {
		ques.push_back({l, mid});
		name[rt << 1] = cnt; cnt++;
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
	else find(rt << 1 | 1, mid + 1, r, dp + 1);
}
int main() {
	cin >> n;
	build(1, 1, n, 1);
	cout << cnt << endl;
	for (auto i : ques) cout << i.first << ' ' << i.second << endl;
	string s;
	cin >> s;
	for (int i = 0; i < cnt; i++) res[i] = s[i] - '0';
	find(1, 1, n, 1);
	return 0;
}