#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=5e5+10;
int n,l,a[N],b[N],x[N];
int aa[N],bb[N];
void solve()
{
    cin>>n>>l;
    for(int i=1;i<=n;i++)
        cin>>a[i],x[i]=a[i];
    for(int i=1;i<=n;i++)
        cin>>b[i],x[i+n]=b[i];
    sort(x+1,x+1+2*n);
    for(int i=1;i<=2*n;i++)
        aa[i]=bb[i]=0;
    for(int i=1;i<=n;i++)
    {
        int p=lower_bound(x+1,x+1+2*n,a[i])-x;
        aa[p]=i;
    }
    for(int i=1;i<=n;i++)
    {
        int p=lower_bound(x+1,x+1+2*n,b[i])-x;
        bb[p]=i;
    }
    stack<int> s,t;
    for(int i=1;i<=2*n;i++)
    {
        if(aa[i]==bb[i])continue;
        else if(aa[i]&&!bb[i])
        {
            if(!t.empty()&&t.top()==aa[i])
                t.pop();
            else s.push(aa[i]);
        }
        else if(!aa[i]&&bb[i])
        {
            if(!s.empty()&&s.top()==bb[i])
                s.pop();
            else t.push(bb[i]);
        }
        else if(aa[i]&&bb[i])
        {
            s.push(aa[i]);
            t.push(bb[i]);
        }
        while(!s.empty()&&!t.empty()&&s.top()==t.top())
            s.pop(),t.pop();
    }
    while(!s.empty()&&!t.empty())
    {
        if(s.top()!=t.top()){cout<<"no"<<endl;return;}
        s.pop();t.pop();
    }
    cout<<"yes"<<endl;

}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}