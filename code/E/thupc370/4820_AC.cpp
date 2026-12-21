#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-'){
			f=-1;
		}
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<1)+(x<<3)+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int n,m;
string s;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	n=read();
	m=(n+1)/2;
	cout << m << endl;
	cout << 1 << " " << n/2 << endl;
	for(int i = 2;i <= n/2;i++){
		cout << i << " "<< n-i+1-(n&1) << endl;
	}
	if(n%2==1){
		cout << n << " " << n << endl;
	}
	cout.flush();
	cin >> s;
	if(n%2==1&&s[m-1]=='1'){
		cout << n << endl;
		cout.flush();
		return 0;
	}
	int pos;
	if(s[0]=='1'){
		pos=1;
		for(int i = 1;i < n/2;i++){
			if(s[i]=='1'){
				pos++;
			}else{
				break;
			}
		}
	}else{
		pos=n-(n&1);
		for(int i = 1;i < n/2;i++){
			if(s[i]=='1'){
				pos--;
			}else{
				break;
			}
		}
	}
	cout << pos << endl;
	cout.flush();
	return 0;
}