#include<bits/stdc++.h>
using namespace std;
const int N = 1000010;
namespace cza{
	int n, m;
	char a[N];
	int main(){
		cin >> n;
		if(n & 1){
			m = n / 2 + 1;
			cout << m << endl;
			for(int i = 1; i <= m; i++){
				cout << i << ' ' << i + m - 1 << endl; 
			}
			cin >> (a + 1);
			int op = (a[1] == '1'), cnt = 0;
			for(int i = 1; i <= m; i++){
				cnt += a[i] - '0';
			}
			if(op){
				cout << cnt << endl;
			}else cout << n - cnt + 1 << endl;
		}else{
			m = n / 2;
			cout << m << endl;
			for(int i = 1; i <= m; i++){
				cout << i << ' ' << i + m - 1 << endl; 
			}
			cin >> (a + 1);
			int op = (a[1] == '1'), cnt = 0;
			for(int i = 1; i <= m; i++){
				cnt += a[i] - '0';
			}
			if(op){
				cout << cnt << endl;
			}else cout << n - cnt << endl;
		}
		return 0;
	}
}
signed main(){
	return cza::main();
}