#include<bits/stdc++.h>
#define int long long
#define fr for

using namespace std;
inline int read(){
	int x=0,f=0;char ch=getchar();
	while(ch<'0'||ch>'9'){
		f|=ch=='-';
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return f?-x:x;
}
const int N=2e6+7;

/*
怎么做呢

 考虑到奇回文可以一直删成一个字母
 
 所以最好就能删就删？ 
 
 然后一定删除在添加前面，应该可以刻画成这样吧？
 
 我去原来他只要判无解
 
 首先，奇偶性不同，一定无解
 
 然后呢

考虑奇偶性相同的情况

大胆猜！

然后猜一个结论

有点像“括号匹配”

猜每个字母出现的奇偶性相同就行 
 
  
*/
char a[N],b[N];
void solve(){
	scanf("%s%s",a+1,b+1);
	int n=strlen(a+1),m=strlen(b+1);
	vector<int>cnt(26,0),cnt2(26,0);
	fr(int i=1;i<=n;i++)cnt[a[i]-'a']++;
	fr(int i=1;i<=m;i++)cnt2[b[i]-'a']++;
	fr(int i=0;i<26;i++)if(cnt[i]%2!=cnt2[i]%2){
		putchar('0');return;
	}
	putchar('1');
}
signed main(){
	fr(int T=read();T;T--)solve();

	return 0;
}

