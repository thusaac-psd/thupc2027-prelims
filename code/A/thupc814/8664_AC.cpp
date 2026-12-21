#include<iostream>
#include<cstdio>
#include<string>
#include<algorithm>
#include<iomanip>

#define ll long long
#define MAXN 10005

using namespace std;

int T;

bool flag;

int a[30],b[30];

string A,B;

int main(){
	cin >> T;
	while(T--){
		cin >> A >> B;
		for(int i = 0;i < A.length();i++){
			a[A[i] - 'a']++;
		}
		for(int i = 0;i < B.length();i++){
			b[B[i] - 'a']++;
		}
		flag = 1;
		for(int i = 0;i < 26;i++){
			if(a[i] % 2 != b[i] % 2){
				flag = 0;
				break;
			}
		}
		printf("%d",flag);
		for(int i = 0;i < 26;i++){
			a[i] = b[i] = 0;
		}
	}
	
	return 0;
} 