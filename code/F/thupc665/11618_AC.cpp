#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N = 2e5+1;
const int R = 40;
int a[N],_2[N],_3[N];
int dp[65][50];
void write(int x){
	if(x>=10)write(x/10);
	putchar(x%10+'0');
}
int q[5000000];
int h = 0;int t = 0;
inline int front(){return q[h];}
inline bool empty(){return h==t;}
inline void push(int x){q[t] = x;t ++;}
inline void pop(){h ++;}
void solve(){
	h = 0;t = 0;
	memset(dp,0,sizeof(dp));
	vector<int>bianhao[65][50];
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
	for(int i = 0;i < n;i ++){
		int _2now=0,_3now=0;
		if(a[i] % sum != 0){puts("No");return;}
        a[i] /= sum;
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
		else {puts("No");return;}
	}
	int give[66];int Give[66];
	for(int i = 0;i < _2max;i ++){
		int need = 0;
		for(int j = _3max;j >= 0;j --){
			need *= 3;
			give[j] = min(dp[i][j],need);
			Give[j] = need;
			need -= give[j];
			if((dp[i][j]-give[j]) % 2 != 0){
				need ++;
			}
		}
		if(need != 0){puts("No");return;}
		for(int j = 0;j <= _3max;j ++){
			for(int k = 0;k < Give[j];k += 3){
				cnt ++;
				push(3);
				int Min = bianhao[i][j][k];
				Min = min(bianhao[i][j][k+1],Min);
				Min = min(bianhao[i][j][k+2],Min);
				push(bianhao[i][j][k]);
				push(bianhao[i][j][k+1]);
				push(bianhao[i][j][k+2]);
				push(-1);
				dp[i][j+1] ++;
				bianhao[i][j+1].push_back(Min);
			}
			for(int k = Give[j];k < dp[i][j];k += 2){
				cnt ++;
				push(2);
				int Min = bianhao[i][j][k];
				Min = min(bianhao[i][j][k+1],Min);
				push(bianhao[i][j][k]);
				push(bianhao[i][j][k+1]);
				push(-1);
				dp[i+1][j] ++;
				bianhao[i+1][j].push_back(Min);
			}
		}
	}
	for(int j = 0;j < _3max;j ++){
		if(dp[_2max][j] % 3 == 0){
			for(int k = 0;k < dp[_2max][j];k += 3){
				cnt ++;
				push(3);
				int Min = bianhao[_2max][j][k];
				Min = min(bianhao[_2max][j][k+1],Min);
				Min = min(bianhao[_2max][j][k+2],Min);
				push(bianhao[_2max][j][k]);
				push(bianhao[_2max][j][k+1]);
				push(bianhao[_2max][j][k+2]);
				push(-1);
				dp[_2max][j+1] ++;
				bianhao[_2max][j+1].push_back(Min);
			}
		}
		else {puts("No");return;}
	}
	puts("Yes");
	write(cnt);
	putchar('\n');
	while(!empty()){
		if(front()==-1){
			putchar('\n');
		}
		else {
			write(front());
			putchar(' ');
		}
		pop();
	}
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);
	int T;cin >> T;
	while(T --){solve();}
	return 0;
}