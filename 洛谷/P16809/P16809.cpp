// Source: https://www.luogu.com.cn/article/x2rmblsy
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353,maxn=5e6+5;
int fc[maxn],inv[maxn];
int n,k,m,p,q;
int qp(int fx,int fy){
    int res=1;
    while(fy){
        if(fy&1){
            res=res*fx%mod;
        }
        fx=fx*fx%mod,fy>>=1;
    }
    return res;
}
void init(){
    fc[0]=1;
    for(int i=1;i<=5e6;i++){
        fc[i]=fc[i-1]*i%mod;
    }
    inv[(int)5e6]=qp(fc[(int)5e6],mod-2);
    for(int i=(int)5e6-1;i>=0;i--){
        inv[i]=inv[i+1]*(i+1)%mod;
    }
}
int npr(int fx,int fy){
	if(fy<0||fx<fy) return 0;
	return fc[fx]*inv[fx-fy]%mod;
}
int cpr(int fx,int fy){
	if(fy<0||fx<fy) return 0;
	return fc[fx]*inv[fy]%mod*inv[fx-fy]%mod;
}
signed main(){
    init();
    cin>>n>>k;
    m=n/2;
	q=(n+1)/2;
	p=q/2;
    cout<<npr(q,q)*npr(m,k-p)%mod*cpr(k,p)%mod*npr(m-k+p,m-k+p)%mod*cpr(m-k+q-1,q-p-1)%mod;
    return 0;
}
