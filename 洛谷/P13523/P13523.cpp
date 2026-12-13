// Source: https://www.luogu.com.cn/article/wi3e3u8e
#include<bits/stdc++.h>
using namespace std;
#define N 1000005
#define int long long 
int n,m,a[N],q[N],qn,p[N],s[N],t[N],id[N],sl[N],l[N],r[N],ans[N];
int tl[N],tr[N];
int st[N],sz;
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;++i) cin>>a[i];
	qn=1e18;
	for(int i=1;i<=m;++i) cin>>q[i],qn=min(qn,q[i]);
	for(int i=1;i<=n;++i) a[i]+=qn;
	for(int i=m;i>=1;--i) q[i]-=qn;
	st[sz=1]=0; 
	for(int i=1;i<=n;++i){
		p[i]=p[i-1]+a[i];
		while(sz>=2&&p[st[sz-1]]+1.0*(p[st[sz]]-p[st[sz-1]])/(st[sz]-st[sz-1])*(i-st[sz-1])>=p[i]) sz--;
		t[i]=max(0ll,(int)ceil(1.0*(p[i]-p[st[sz]])/(st[sz]-i)));
		st[++sz]=i;
	}
	st[sz=1]=n+1;
	for(int i=n;i>=1;--i){
		s[i]=s[i+1]+a[i];
		while(sz>=2&&s[st[sz-1]]+1.0*(s[st[sz]]-s[st[sz-1]])/(st[sz]-st[sz-1])*(i-st[sz-1])>=s[i]) sz--;
		t[i]=max(t[i],(int)ceil(1.0*(s[i]-s[st[sz]])/(i-st[sz])));
		st[++sz]=i;
	}
	memset(sl,-0x3f,sizeof sl);
	sz=0; 
	memset(st,0,sizeof st);
	for(int i=1;i<=n;++i){
		while(sz&&t[st[sz]]<=t[i]) sz--; 
		st[++sz]=i;
		l[i]=st[sz-1];
	}
	sz=0;
	memset(st,0,sizeof st);
	for(int i=n;i>=1;--i){
		while(sz&&t[st[sz]]<t[i]) sz--;
		st[++sz]=i;
		r[i]=st[sz-1];
		if(r[i]==0) r[i]=n+1; 
		sl[r[i]-l[i]-1]=max(sl[r[i]-l[i]-1],p[r[i]-1]-p[l[i]]);
	}
	sz=0;
	memset(st,0,sizeof st);
	for(int i=1;i<=n;++i){
		while(sz>=2&&sl[st[sz-1]]+1.0*(sl[st[sz]]-sl[st[sz-1]])/(st[sz]-st[sz-1])*(i-st[sz-1])<=sl[i]) sz--;
		st[++sz]=i;
	} 
	for(int i=1;i<=m;++i) id[i]=i;
	sort(id+1,id+m+1,[&](const int &x,const int &y){return q[x]<q[y];});
	for(int x=1,i,j=1;x<=m;++x){
		i=id[x];
		while(j<sz&&sl[st[j]]+st[j]*q[i]<=sl[st[j+1]]+(st[j+1])*q[i]) ++j;
		ans[i]=sl[st[j]]+st[j]*q[i];
	}
	for(int i=1;i<=m;++i) cout<<ans[i]<<'\n';
}
