#include"lib.h"
std::ifstream fin;
std::string path="date.in";
std::vector<std::string>input;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s;
    while(getline(fin,s)){
    if(!s.empty()&&s.back()=='\r')s.pop_back();
        input.push_back(s);
    }
    fin.close();
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
    return 0;
}
void read_coords(const std::string&coords,int&x,int&y){
    std::stringstream sin(coords);
    char c;
    sin>>x>>c>>y;
}
struct operation{
    std::string name,b1,b2,from;
    int type,x,y; // 1 == is at, 2 == is from, 3 == is between
    friend bool operator<(const operation&o1,const operation&o2){
        if(o1.type!=o2.type)return o1.type<o2.type;
        if(o1.x!=o2.x)return o1.x<o2.x;
        if(o1.y!=o2.y)return o1.y<o2.y;
        if(o1.name!=o2.name)return o1.name<o2.name;
        if(o1.b1!=o2.b1)return o1.b1<o2.b1;
        if(o1.b2!=o2.b2)return o1.b2<o2.b2;
        return o1.from<o2.from;
    }
    void assign(const std::string&name,const int&x,const int&y,const int&type,const std::string&from,const std::string&b1,const std::string&b2){
        this->name=name;
        this->x=x;
        this->y=y;
        this->type=type;
        this->from=from;
        this->b1=b1;
        this->b2=b2;
    }
};
std::map<std::string,std::pair<int,int>>loc;
std::map<std::string,std::vector<std::string>>graph,bgraph;
std::map<std::string,operation>solve;
std::map<std::string,int>inc;
void lvl1(void){
    std::queue<std::string>q;
    for(const auto&s:input){
        std::stringstream sin(s);
        std::string name,tmp,coords;
        sin>>name>>tmp>>tmp;
        int x,y;
        if(tmp=="at"){
            sin>>coords;
            read_coords(coords,x,y);
            loc[name]={x,y};
            q.push(name);
        }else if(tmp=="between"){
            std::string b1,b2;
            sin>>b1>>tmp>>b2;
            operation o;
            o.assign(name,0,0,3,"",b1,b2);
            solve[name]=o;
            graph[b1].push_back(name);
            graph[b2].push_back(name);
            inc[name]+=2;

            bgraph[name].push_back(b1);
            bgraph[name].push_back(b2);
            bgraph[b1].push_back(name);
            bgraph[b2].push_back(name);
        }else{
            coords=tmp;
            read_coords(coords,x,y);
            sin>>tmp>>tmp;
            operation o;
            o.assign(name,x,y,2,tmp,"","");
            solve[name]=o;
            graph[tmp].push_back(name);
            inc[name]++;

            bgraph[name].push_back(tmp);
            bgraph[tmp].push_back(name);
        }
    }
    while(!q.empty()){
        std::string name=q.front();
        q.pop();
        for(const auto&child:graph[name]){
            inc[child]--;
            if(!inc[child]){
                q.push(child);
                if(solve[child].type==2){
                    auto cp=loc[solve[child].from];
                    loc[child]={cp.first+solve[child].x,cp.second+solve[child].y};
                }else{
                    auto c1=loc[solve[child].b1];
                    auto c2=loc[solve[child].b2];
                    loc[child]={
                        (c1.first+c2.first)/2,
                        (c1.second+c2.second)/2,
                    };
                }
            }
        }
    }
    std::cout<<loc["SHOVEL"].first<<","<<loc["SHOVEL"].second<<"\n";
}
struct operation2{
    std::vector<std::string>s;
    int type,x,y;
    void assign(const std::vector<std::string>&ss,const int&type,const int&x,const int&y){
        this->s=ss;
        this->type=type;
        this->x=x;
        this->y=y;
    }
    friend std::ostream&operator<<(std::ostream&out,operation2 o){
        out<<"S: ";
        for(const auto&_:o.s)out<<_<<", ";
        out<<";\n";
        out<<"Type: "<<o.type<<";\n";
        out<<"X Y: "<<o.x<<" "<<o.y<<";\n";
        return out;
    }
};
std::vector<operation2>v;
std::map<std::string,bool>b;
std::map<std::string,bool>solved;
void dfs(const std::string&idx){
    b[idx]=true;
    for(const auto&it:bgraph[idx]){
        if(!b[it])dfs(it);
    }
}
void lvl2(void){
    std::map<std::string,int>id;
    auto get_id=[&](const std::string&name){
        auto it=id.find(name);
        if(it!=id.end())return it->second;
        int idx=(int)id.size();
        id[name]=idx;
        return idx;
    };
    struct eq{
        std::vector<std::pair<int,long double>>terms;
        long double rx,ry;
    };
    std::vector<eq>eqs;
    for(const auto&s:input){
        std::stringstream sin(s);
        std::string name,tmp,coords;
        sin>>name>>tmp>>tmp;
        int x,y;
        if(tmp=="at"){
            sin>>coords;
            read_coords(coords,x,y);
            eqs.push_back({{{get_id(name),1.0L}},(long double)x,(long double)y});
        }else if(tmp=="between"){
            std::string b1,b2;
            sin>>b1>>tmp>>b2;
            eqs.push_back({{{get_id(name),2.0L},{get_id(b1),-1.0L},{get_id(b2),-1.0L}},0.0L,0.0L});
        }else{
            coords=tmp;
            read_coords(coords,x,y);
            sin>>tmp>>tmp;
            eqs.push_back({{{get_id(name),1.0L},{get_id(tmp),-1.0L}},(long double)x,(long double)y});
        }
    }
    int n=(int)id.size();
    int m=(int)eqs.size();
    std::vector<std::vector<long double>>a(m,std::vector<long double>(n+2,0.0L));
    for(int i=0;i<m;++i){
        for(const auto&t:eqs[i].terms)a[i][t.first]+=t.second;
        a[i][n]=eqs[i].rx;
        a[i][n+1]=eqs[i].ry;
    }
    const long double EPS=1e-9L;
    int row=0;
    std::vector<int>piv_row(n,-1);
    for(int col=0;col<n&&row<m;++col){
        int sel=row;
        for(int i=row+1;i<m;++i){
            if(std::fabsl(a[i][col])>std::fabsl(a[sel][col]))sel=i;
        }
        if(std::fabsl(a[sel][col])<EPS)continue;
        std::swap(a[sel],a[row]);
        long double div=a[row][col];
        for(int j=col;j<=n+1;++j)a[row][j]/=div;
        for(int i=0;i<m;++i){
            if(i!=row&&std::fabsl(a[i][col])>EPS){
                long double factor=a[i][col];
                for(int j=col;j<=n+1;++j)a[i][j]-=factor*a[row][j];
            }
        }
        piv_row[col]=row;
        ++row;
    }
    int xid=id.at("X");
    int r=piv_row[xid];
    if(r==-1){
        std::cerr<<"X is underdetermined\n";
        return;
    }
    for(int col=0;col<n;++col){
        if(col!=xid&&std::fabsl(a[r][col])>1e-6L){
            std::cerr<<"X depends on free variable\n";
            return;
        }
    }
    std::cout<<std::llround(a[r][n])<<","<<std::llround(a[r][n+1])<<"\n";
}