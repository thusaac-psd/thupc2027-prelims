#include<bits/stdc++.h>
#define endl "\n"
using namespace std;
const int N = 2e5+1;
const int R = 40;
int a[N],_2[N],_3[N];
int dp[64][40];
void write(int x){
	if(x>10)write(x/10);
	putchar(x%10+'0');
}
void solve(){
	vector<int>bianhao[64][40];
	queue<int>q;
	int cnt = 0;
	int n;cin >> n;
	for(int i = 0;i < n;i ++)cin >> a[i];
	int sum = 0;
	for(int i = 0;i < n;i ++)sum += a[i];
	int _2max = 0;
	int _3max = 0;
	while(sum % 2 == 0){
		sum /= 2;
		_2max ++;
	}
	while(sum % 3 == 0){
		sum /= 3;
		_3max ++;
	}
    for(int i = 0;i <= _2max;i ++){
        for(int j = 0;j <= _3max;j ++){
            dp[i][j] = 0;
        }
    }
	for(int i = 0;i < n;i ++){
		int _2now=0,_3now=0;
		if(!a[i] % sum != 0){
			//cout << "No" << endl;
			 puts("No");return;
		}a[i] /= sum;
		while(a[i] % 2 == 0){
			a[i] /= 2;
			_2now ++;
		}
		while(a[i] % 3 == 0){
			a[i] /= 3;
			_3now ++; 
		}
		if(a[i]==1){
			dp[_2now][_3now] ++;
			bianhao[_2now][_3now].push_back(i+1);
		}
		else {//cout << "No" << endl;\n
		 puts("No");return;}
	}
	for(int i = 0;i < _2max;i ++){
		int need = 0;
		int give[66];
		for(int j = _3max;j >= 0;j --){
			need *= 3;
			give[j] = min(dp[i][j],need);
			need -= give[j];
			if((dp[i][j]-give[j]) % 2 != 0){
				need ++;
			}
		}
		if(need != 0){//cout << "No" << endl;\n
		 puts("No");return;}
		for(int j = 0;j <= _3max;j ++){
			for(int k = 0;k < give[j];k += 3){
				cnt ++;
				q.push(3);
				q.push(bianhao[i][j][k]);
				q.push(bianhao[i][j][k+1]);
				q.push(bianhao[i][j][k+2]);
				q.push(-1);
				dp[i][j+1] ++;
				bianhao[i][j+1].push_back(bianhao[i][j][k]);
			}
			for(int k = give[j];k < dp[i][j];k += 2){
				cnt ++;
				q.push(2);
				q.push(bianhao[i][j][k]);
				q.push(bianhao[i][j][k+1]);
				q.push(-1);
				dp[i+1][j] ++;
				bianhao[i+1][j].push_back(bianhao[i][j][k]);
			}
		}
	}
	for(int j = 0;j < _3max;j ++){
		if(dp[_2max][j] % 3 == 0){
			for(int k = 0;k < dp[_2max][j];k += 3){
				cnt ++;
				q.push(3);
				q.push(bianhao[_2max][j][k]);
				q.push(bianhao[_2max][j][k+1]);
				q.push(bianhao[_2max][j][k+2]);
				q.push(-1);
				dp[_2max][j+1] ++;
				bianhao[_2max][j+1].push_back(bianhao[_2max][j][k]);
			}
		}
		else {//cout << "No" << endl;\n
		 puts("No");return;}
	}
	//cout << "Yes" << endl;\n 
    puts("Yes");
	//cout << cnt << endl;
	write(cnt);
	putchar('\n');
	while(!q.empty()){
		if(q.front()==-1){
			putchar('\n');
		}
		else {
			//cout << q.front() <<" ";
			write(q.front());
			putchar(' ');
		}
		q.pop();
	}
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
	int T;cin >> T;
	while(T --){
		solve();
	}
	return 0;
}