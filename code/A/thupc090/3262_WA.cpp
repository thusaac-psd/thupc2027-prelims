#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int T;
char s[N],t[N];
string a,b;
int main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>T;
	while(T--){
		cin>>a>>b;
		int tp1=0,tp2=0;
		for(int i=0;i<a.size();i++){
			s[++tp1]=a[i];
			while(1){
				if(tp1>=3&&s[tp1]==s[tp1-2]){
					s[tp1-2]=s[tp1-1];
					tp1-=2;
				}
				else if(tp1>=2&&s[tp1]==s[tp1-1]){
					tp1-=2;
				}
				else{
					break;
				}
			}
		}
		for(int i=0;i<b.size();i++){
			t[++tp2]=b[i];
			while(1){
				if(tp2>=3&&t[tp2]==t[tp2-2]){
					t[tp2-2]=t[tp2-1];
					tp2-=2;
				}
				else if(tp2>=2&&t[tp2]==t[tp2-1]){
					tp2-=2;
				}
				else{
					break;
				}
			}
		}
		if(tp1!=tp2){
			cout<<0;
			continue;
		}
		sort(s+1,s+tp1+1);
		sort(t+1,t+tp2+1);
		int flag=1;
		for(int i=1;i<=tp1;i++){
			if(s[i]!=t[i]){
				flag=0;
				break;
			}
		}
		cout<<flag;
	}
	return 0;
}