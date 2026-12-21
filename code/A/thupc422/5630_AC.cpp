#include <bits/stdc++.h>
//#define int int64_t
//#define int __int128
//#define MOD (1000000007)
//#define eps (1e-6)
#define endl '\n'
#define debug_endl cout<<endl;
#define debug cout<<"debug"<<endl;
using namespace std;
int t;
string a,b;
signed main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		int mark[26];
		memset(mark,0,sizeof(mark));
		if(a.size()>b.size()) swap(a,b);
		if((b.size()-a.size())&1){
			cout<<0;
			continue;
		}
		b=' '+b;
		for(int i=1;i<b.size();++i){
			if(mark[b[i]-'a']){
				b[mark[b[i]-'a']]='#';
				mark[b[i]-'a']=0;
				b[i]='#';
			}
			else{
				mark[b[i]-'a']=i;
			}
		}
		memset(mark,0,sizeof(mark));
		a=' '+a;
		for(int i=1;i<a.size();++i){
			if(mark[a[i]-'a']){
				a[mark[a[i]-'a']]='#';
				mark[a[i]-'a']=0;
				a[i]='#';
			}
			else{
				mark[a[i]-'a']=i;
			}
		}		
		string tmpa,tmpb;
		for(int i=1;i<a.size();++i){
			if(a[i]!='#') tmpa+=a[i];
		}
		for(int i=1;i<b.size();++i){
			if(b[i]!='#') tmpb+=b[i];
		}
		sort(tmpa.begin(),tmpa.end());
		sort(tmpb.begin(),tmpb.end());
		if(tmpa.size()!=tmpb.size()){
			cout<<0;
			continue;
		}
		bool ans=true;
		for(int i=0;i<tmpa.size();++i){
			if(tmpa[i]!=tmpb[i]){
				if(tmpa[i]==tmpa[i+1]&&tmpb[i]==tmpb[i+1])++i;
				else {
					ans=false;
					break;
				}
			}
		}
		if(ans) cout<<1;
		else cout<<0;
	}
	return 0;
}
/*
操作12是对称的
那我们不妨令短的为原本串
b
aba
abcac
我们可以认为这是一种允许不合法的括号序列
但这种也不行
aab
ddddaab
aab
aaaab
dadaaab
ddaab
ddddaab
我去还真行
所以我们直接匹配是不是就行了
ab
ba
aaba
*/