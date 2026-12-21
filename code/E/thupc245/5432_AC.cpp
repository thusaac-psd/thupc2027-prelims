#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
const int N = 1e5+5;

int n,m;
vector<pii> vec;
int arr[N];
char u;
int c;
int vc[N];

signed main(){
	cin >> n;
	if (n == 2)	vec.push_back({2,2});
	else if (n == 3)	vec.push_back({2,2}), vec.push_back({3,3});
	else{
		vec.push_back({2,3});
		for(int i=3;i+2<=n;i+=2){
			vec.push_back({i,i+2});
		}
		if (vec.back().second < n || vec.back().first == n-2){
			vec.push_back({vec.back().second,n});
		}
	}
	m = vec.size();
	cout << m << endl;
	for(auto i:vec){
		cout << i.first << ' ' << i.second << endl;
	}
	for(int i=1;i<=m;i++){
		cin >> u;
		if (u == '1'){
			c++;
			vc[vec[i-1].first]++, vc[vec[i-1].second+1]--;
		}else{
			vc[vec[i-1].first]--, vc[vec[i-1].second+1]++;
		}
	}
	for(int i=1;i<=n;i++){
		vc[i] += vc[i-1];
		if (vc[i] == c)	cout << i << '\n';
	}
	cout << endl;
	return 0;
}