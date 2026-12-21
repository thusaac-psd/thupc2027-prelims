#include<bits/stdc++.h>
using namespace std;
int a[100010],b[30];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int T;
	cin>>T;
	int t=0;
	while(T--){
		string s,s1;
		cin>>s>>s1;
		int n,m;
		n=s.size();
		m=s1.size();
		if(abs(n-m)%2==1){
			a[++t]=0;
			continue;
		}
		memset(b,0,sizeof(b));
		for(int i=0;i<s1.size();i++){
			b[s1[i]-'a']++;
		}
		for(int i=0;i<s.size();i++){
			b[s[i]-'a']--;
		}
		int tt=0;
		for(int i=0;i<=26;i++){
			if(b[i]%2==1){
				a[++t]=0;
				tt=1;
				break;
			}
		}
		if(tt==0)
		a[++t]=1;
	}
	for(int i=1;i<=t;i++)
	cout<<a[i];
	return 0;
}