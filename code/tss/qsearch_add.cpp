// Quota-space search of ext.py (LS, SA, tabu), optionally with seat-adding moves. ./q inst obj method add mult|-B p1 p2 seed
#include <bits/stdc++.h>
using namespace std; typedef array<double,3> V;
int n,m; vector<int> q,c; vector<vector<int>> rl; vector<vector<vector<int>>> ties;
vector<int> off,flat,rk; vector<vector<int>> tst; // per hospital flat pair list with rank of h
vector<vector<pair<int,int>>> pr; bool cost;
vector<int> K,M,Mr,L,stk; vector<char> in;
void ta(const vector<int>&p){ fill(K.begin(),K.end(),0);fill(Mr.begin(),Mr.end(),1<<20);fill(M.begin(),M.end(),-1);fill(L.begin(),L.end(),0);
  stk.resize(m);iota(stk.begin(),stk.end(),0);fill(in.begin(),in.end(),1);
  while(!stk.empty()){int h=stk.back();stk.pop_back();in[h]=0;int T=tst[h].size()-1;
    while(L[h]<p[h]&&K[h]<T){int a=tst[h][K[h]],b=tst[h][K[h]+1];K[h]++;
      for(int i=a;i<b;i++){int r=pr[h][i].first,g=pr[h][i].second;if(g<Mr[r]){int u=M[r];Mr[r]=g;M[r]=h;L[h]++;
        if(u>=0){L[u]--;if(L[u]<p[u]&&K[u]<(int)tst[u].size()-1&&!in[u]){in[u]=1;stk.push_back(u);}}}}}}}
V phi(const vector<int>&x){double s=0,mx=0,cnt=0,cs=0;for(int h=0;h<m;h++){int a=max(0,x[h]-q[h]);s+=a;cs+=c[h]*a;if(a>mx){mx=a;cnt=1;}else if(a==mx)cnt++;}
  if(cost)return{cs,s,0};return{mx,cnt,s};}
double scal(V v){return v[0]+v[1]*1e-4+v[2]*1e-8;}
typedef array<int,4> Mv; // h,d,h2,d2 (h2=-1)
mt19937_64 rng; int ri(int k){return uniform_int_distribution<int>(0,k-1)(rng);} double rd(){return uniform_real_distribution<double>(0,1)(rng);}
int main(int ac,char**av){ifstream f(av[1]);cost=string(av[2])=="cost";string me=av[3];int add=atoi(av[4]);long B=atol(av[5]);double p1=atof(av[6]),p2=atof(av[7]);rng.seed(atoi(av[8]));
 f>>n>>m;q.resize(m);c.resize(m);for(int&x:q)f>>x;for(int&x:c)f>>x;rl.resize(n);for(auto&l:rl){int k;f>>k;l.resize(k);for(int&x:l)f>>x;}
 tst.resize(m);pr.resize(m);for(int h=0;h<m;h++){int T;f>>T;tst[h].push_back(0);while(T--){int k;f>>k;while(k--){int r;f>>r;int g=find(rl[r].begin(),rl[r].end(),h)-rl[r].begin();pr[h].push_back({r,g});}tst[h].push_back(pr[h].size());}}
 K.resize(m);M.resize(n);Mr.resize(n);L.resize(m);in.resize(m);
 ta(q);vector<int>qq(m);for(int h=0;h<m;h++)qq[h]=max(q[h],L[h]);int kap=0;for(int h=0;h<m;h++)kap+=qq[h]-q[h];if(!kap){return 0;}
 V cur=phi(qq);V best=cur;auto bq=qq;long ev=1,feas=0,tried=0,af=0,at=0;
 struct St{vector<int>K,M,Mr,L;};unordered_map<int,St>cache;struct Lg{int t,a,b,c;};vector<Lg>lg;
 auto eval=[&](const Mv&v,V&o){ev++;tried++;int lh=-1,ld=0;for(int z=0;z<4;z+=2)if(v[z]>=0&&v[z+1]<0){lh=v[z];ld=-v[z+1];}
   int key=lh<0?-1:lh*4+ld;auto it=cache.find(key);if(it==cache.end()){if(lh>=0)qq[lh]-=ld;ta(qq);if(lh>=0)qq[lh]+=ld;it=cache.emplace(key,St{K,M,Mr,L}).first;}
   St&S=it->second;lg.clear();qq[v[0]]+=v[1];if(v[2]>=0)qq[v[2]]+=v[3];
   int up=v[1]>0?v[0]:(v[2]>=0&&v[3]>0?v[2]:-1);
   if(up>=0){stk.clear();stk.push_back(up);in[up]=1;while(!stk.empty()){int h=stk.back();stk.pop_back();in[h]=0;int T=tst[h].size()-1;
    while(S.L[h]<qq[h]&&S.K[h]<T){int a=tst[h][S.K[h]],b=tst[h][S.K[h]+1];lg.push_back({0,h,0,0});S.K[h]++;
     for(int i=a;i<b;i++){int r=pr[h][i].first,g=pr[h][i].second;if(g<S.Mr[r]){int u=S.M[r];lg.push_back({1,r,u,S.Mr[r]});S.Mr[r]=g;S.M[r]=h;S.L[h]++;
      if(u>=0){S.L[u]--;if(S.L[u]<qq[u]&&S.K[u]<(int)tst[u].size()-1&&!in[u]){in[u]=1;stk.push_back(u);}}}}}}}
   bool ok=true;for(int h=0;h<m;h++)if(S.L[h]>qq[h]){ok=false;break;}
   for(int i=lg.size()-1;i>=0;i--){auto&x=lg[i];if(!x.t)S.K[x.a]--;else{S.L[S.M[x.a]]--;S.M[x.a]=x.b;S.Mr[x.a]=x.c;if(x.b>=0)S.L[x.b]++;}}
   bool ad=v[2]<0&&v[1]>0;if(ad)at++;if(ok){feas++;if(ad)af++;o=phi(qq);}qq[v[0]]-=v[1];if(v[2]>=0)qq[v[2]]-=v[3];return ok;};
 auto acc=[&](const Mv&v,V o){qq[v[0]]+=v[1];if(v[2]>=0)qq[v[2]]+=v[3];cur=o;cache.clear();if(o<best){best=o;bq=qq;}};
 auto all=[&](){vector<Mv>o;for(int h=0;h<m;h++)if(qq[h]>q[h]){for(int s=1;s<4;s++)if(qq[h]-s>=q[h])o.push_back({h,-s,-1,0});for(int g=0;g<m;g++)if(g!=h)o.push_back({h,-1,g,1});}
   if(add)for(int h=0;h<m;h++)for(int s=1;s<4;s++)if(qq[h]+s<=(int)max((size_t)q[h],pr[h].size()))o.push_back({h,s,-1,0});return o;};
 auto rnd=[&](Mv&v){vector<int>s;for(int h=0;h<m;h++)if(qq[h]>q[h])s.push_back(h);double u=rd();
   if(add&&(s.empty()||u<1./3)){v={ri(m),1+ri(3),-1,0};return true;} if(s.empty())return false;int h=s[ri(s.size())];
   if(rd()<.5){v={h,-(1+ri(min(3,qq[h]-q[h]))),-1,0};return true;}int g=ri(m-1);g+=g>=h;v={h,-1,g,1};return true;};
 if(me=="ls"){while(ev<B){bool hb=false;V bv;Mv bm;for(auto&v:all()){if(ev>=B)break;V o;if(eval(v,o)&&(!hb||o<bv)){hb=true;bv=o;bm=v;}}if(hb&&bv<cur)acc(bm,bv);else break;}}
 else if(me=="sa"){double S=0;int k=0;for(int i=0;i<min(50L,max(1L,B/10));i++){Mv v;if(!rnd(v))break;V o;if(eval(v,o)&&scal(o)>scal(cur)){S+=scal(o)-scal(cur);k++;}}
   double T=(k?S/k:1.)/-log(p1);int per=max(10,m);while(ev<B){for(int i=0;i<per&&ev<B;i++){Mv v;if(!rnd(v)){ev=B;break;}V o;if(!eval(v,o))continue;double d=scal(o)-scal(cur);if(d<=0||rd()<exp(-d/max(T,1e-12)))acc(v,o);}T*=p2;}}
 else{int ten=p1<0?max(1,(int)nearbyint(sqrt(m))):(int)p1;long it=0;map<pair<int,int>,long>tu;while(ev<B){it++;auto mv=all();if(mv.empty())break;if(p2<1){shuffle(mv.begin(),mv.end(),rng);mv.resize(max(1,(int)(p2*mv.size())));}
   bool hb=false;V bv;Mv bm;for(auto&v:mv){if(ev>=B)break;V o;if(!eval(v,o))continue;auto tb=[&](int h,int d){auto x=tu.find({h,d>0?1:-1});return x!=tu.end()&&x->second>it;};bool t=tb(v[0],v[1])||(v[2]>=0&&tb(v[2],v[3]));if(t&&!(o<best))continue;if(!hb||o<bv){hb=true;bv=o;bm=v;}}
   if(!hb)continue;acc(bm,bv);tu[{bm[0],bm[1]>0?-1:1}]=it+ten;if(bm[2]>=0)tu[{bm[2],bm[3]>0?-1:1}]=it+ten;}}
 // verify + lower unused quotas
 ta(bq);int tot=0;for(int h=0;h<m;h++){if(L[h]>bq[h]){puts("ERR");return 1;}tot+=max(0,L[h]-q[h]);}
 vector<int>w(m,-1);vector<vector<int>>tie(m);{vector<unordered_map<int,int>>to(m);for(int h=0;h<m;h++)for(size_t t=0;t+1<tst[h].size();t++)for(int i=tst[h][t];i<tst[h][t+1];i++)to[h][pr[h][i].first]=t;
  for(int r=0;r<n;r++)if(M[r]>=0)w[M[r]]=max(w[M[r]],to[M[r]][r]);
  for(int r=0;r<n;r++)for(int h:rl[r]){if(M[r]==h)break;if(L[h]<bq[h]||to[h][r]<=w[h]){puts("UNSTABLE");return 1;}}}
 V lo=phi(L);printf("%g,%g,%ld,%.6f,%ld,%ld,%d,%d\n",best[0],lo[0],ev,tried?double(feas)/tried:0,at,af,kap,tot);}
