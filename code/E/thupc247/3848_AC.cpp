#include <bits/stdc++.h>

using namespace std;

using ll = long long;

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n;
	cin>>n;
	cout<<(n+1)/2<<endl;
	int m=(n+1)/2;
	for (int i=2; i<=m+1; i++){
		int l=i,r=min(i+m-1,n);
		cout<<l<<" "<<r<<endl;
	}
	string s;
	cin>>s;
	if (s.back()=='0'){
		int cnt=0;
		for (auto c : s) cnt+=c-'0';
		cout<<cnt+1<<endl;
	}
	else{
		int fr=m+1;
		for (auto c : s) fr+=(c=='0');
		cout<<fr<<endl;
	}
	return 0;
}

/*
どんなに遠く見える夢も
いつか必ず掴んで見せる
一人心に誓うのさ
*/
