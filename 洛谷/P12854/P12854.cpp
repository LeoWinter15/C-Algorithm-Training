// Source: https://www.luogu.com.cn/article/444c9jbu
#include <bits/stdc++.h>

using namespace std;

#define endl '\n'

#define int long long // 十年 OI 一场空，不开 long long 见祖宗！

#define fst ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

void k(){
	int b,d;
	cin>>b>>d;
	cout<<(b*__gcd(b,d)-1)/d<<endl;
}

signed main()
{
	fst
	int t;
	cin>>t;
	while(t--){
		k();
	}
	return 0;
}
