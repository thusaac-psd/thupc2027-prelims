#include <bits/stdc++.h>
//#define int int64_t
//#define int __int128
//#define MOD (1000000007)
//#define eps (1e-6)
#define debug_endl cout<<endl;
#define debug cout<<"debug"<<endl;
using namespace std;
int n;
signed main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>n;
	int len=n/2+(n&1);
	cout<<len<<endl;
	for(int i=1;i<=len;++i){
		cout<<i<<' '<<i+len-1<<endl;
	}
	string ans;
	cin>>ans;
	int l=1,r=n;
	for(int i=0;i<ans.size();++i){
		if(ans[i]=='1'){
			l=max(l,i+1);
			r=min(r,i+len);
		}
		else{
			int tl=l,tr=r;
			tr=min(i,tr);
			tl=max(i+len+1,tl);
			if(tr>=l) r=tr;
			else l=tl;
		}
	}
	cout<<l;
	return 0;
}
/*
12345678
11110000
00111100
01011010
所以我们转化为1~n的二进制数着排的，最小连续区间覆盖
00001111
00110011
01010101
我们贪心的把最多1的排在中间
00111010
11110000
01101100
不行
01011010
00111100
00001111
??

啊？？
11110000
00111100
01100000
00000110
0000000011111111
0000111111110000
0011110000000000
0000000000111100
0111111111111110
？？？？？
这个到底是log+1还是除以2
11110000
01111000
00111100
00011110
那9呢
111100000
011110000
001111000
000111100
000011110

111110000
011111000
001111100
000111110
000011111

111111000
011111100
001111110
000111111
所以说我们尽量让平行四边形方正
log能做到吗
感觉这个构造已经相当可以了
哦不是应该让平行四边形对角线垂直
*/