#include<bits/stdc++.h>
using namespace std;
namespace _HLyzh_{
	char s[100010];
	int main(){
		int n;
		scanf("%d",&n);
		int cnt=(n+1)/2;
		printf("%d\n",cnt);
		for (int i=1,j=cnt;i<=cnt;i++,j++)
		{
			printf("%d %d\n",i,j);
		}
		fflush(stdout);
		scanf("%s",s);
		int sum=0;
		for (int i=0;i<cnt;i++)
		{
			if (s[i]=='1')sum++;
			else break;
		}
		if (sum!=0)
		{
			printf("%d\n",sum);
			fflush(stdout);
			return 0;
		}
		sum=(n+1)/2*2;
		for (int i=cnt-1;i>=1;i--)
		{
			if (s[i]=='1')sum--;
			else break;
		}
		printf("%d\n",sum);
		fflush(stdout);
		return 0;
	}
};
int main(){
	return _HLyzh_::main();
}