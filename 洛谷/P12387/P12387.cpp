// Source: https://www.luogu.com.cn/article/leuf6pog
#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace __gnu_cxx;
using namespace std;
#define ll long long
const ll N=1e5+9;
rope<char>r[N];
ll a[N],n;
char s[30][N];
ll maxx;
int main(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		maxx=max(maxx,a[i]);
	}
	for(int j=0;j<maxx;j++)
	for(int i=0;i<26;i++){
		s[i][j]=i+'a';
	}
	int now=0;
	for(int i=1;i<=n;i++,now++,now%=26){
		r[i-1].insert(0,s[now],a[i]);
		r[i].insert(r[i].size(),s[now],a[i]);
	}
	for(int i=0;i<=n;i++){
		cout<<r[i]<<endl;
	}
	return 0;
}
