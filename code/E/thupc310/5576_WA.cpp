#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5 + 10;

struct Q{
    int l, r;
    char f;
}q[N];

int main(){
    int n;
    cin >> n;
    int l, r, cnt = 0;
    if(n == 2){
    	cout << "1" << endl;
    	cout << "1 1" << endl;
    	int x;
    	cin >> x;
    	cout << (x == 1 ? 1 : 2) << endl;
    	return 0;
	}
    cout << n / 2 + n % 2 << endl;
	for(int i(1); i < n; i += 2){
		if(i > 1){
			q[++cnt] = {i - 1, i + 1};
		}else if(i == n - 1){
			q[++cnt] = {i - 1, i};
		}else{
			q[++cnt] = {i, i + 1};
		}
		cout << q[cnt].l << ' ' << q[cnt].r << endl;
	}
	if(n % 2 == 1){
		q[++cnt] = {n - 1, n};
		cout << q[cnt].l << ' ' << q[cnt].r << endl;
	}
	//回答询问 
	bool flag = 0;
	for(int i(1); i <= cnt; i++){
		cin >> q[i].f;
		if(q[i].f == '1') flag = 1;
	}
	if(!flag){
		cout << n << endl;
		return 0; 
	}
	//否则考虑两两交集  
	if(q[1].f == '1'){
		if(q[2].f == '1') cout << 2 << endl;
		else cout << 1 << endl;
		return 0; 
	} 
	for(int i(1); i < cnt; i++){
		if(q[i].f == '0' && q[i + 1].f == '1'){
			if(i == cnt - 1){
				cout << q[cnt].r << endl;
			}else{
				if(q[i + 2].f == '1') cout << q[i + 1].r << endl;
				else cout << q[i + 1].l + 1 << endl;
			}
			break;
		} 
	} 
    return 0;
}