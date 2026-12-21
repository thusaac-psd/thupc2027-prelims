#include<bits/stdc++.h>
using namespace std;

int n;

int main(){
	scanf("%d", &n);
	int k = n / 2;
	printf("%d\n", (n + 1) / 2);
	for(int i = 2; i + k - 1 <= n; i++) printf("%d %d\n", i, i + k - 1);
	string s; 
	cin >> s;
	s += '0';
	for(int i = 0; i < s.size() - 1; i++){
		if(s[i] == '1' && s[i + 1] == '0'){
			printf("%d", 2 + i);
			return 0;
		}else if(s[i] == '0' && s[i + 1] == '1'){
            printf("%d", 2 + i + k);
            return 0;
        }
	}
	printf("1");
	return 0;
}