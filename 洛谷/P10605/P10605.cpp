// Source: https://www.luogu.com.cn/article/r56jnxu7
#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6;
#define zjj long long
int T;
int n,m;
zjj sum;
zjj a[MAXN],b[MAXN];
int idx=1,idy=1;
int main(){
	ios::sync_with_stdio(false);
    cin.tie(0);
	cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	while(idx<=n&&idy<=m){
		if(sum+a[idx]<b[idy]) sum+=a[idx++];
		else sum=b[idy++];
	}
	while(idx<=n){
		sum+=a[idx++];
	}
	cout<<sum<<endl;
	return 0;
}
