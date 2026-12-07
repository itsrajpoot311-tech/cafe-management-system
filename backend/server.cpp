#include "cafe.h"
#include <sstream>
#include <map>
#include <cstdlib>
#include <cctype>
#ifdef _WIN32
#include <winsock2.h>
#define CLOSESOCK closesocket
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define CLOSESOCK close
#endif

Food menuItems[MAX_FOOD];
int menuCount=0;
OrderQueue pendingOrders={{},0,-1,0};
OrderStack cancelledOrders={{},-1};
Node* completedHead=NULL;
static int nextOrderId=1001;

static string esc(const string& x){
 string r; for(unsigned char c:x){if(c=='"'||c=='\\'){r+='\\';r+=(char)c;}else if(c<32)r+=' ';else r+=(char)c;}return r;
}
static string orderJson(const Order& o){
 string s="{\"orderId\":"+to_string(o.orderId)+",\"name\":\""+esc(o.customerName)+"\",\"phone\":\""+esc(o.phone)+"\",\"items\":[";
 for(int i=0;i<o.itemCount;i++){if(i)s+=",";s+="{\"id\":"+to_string(o.foodIds[i])+",\"name\":\""+esc(o.foodNames[i])+"\",\"price\":"+to_string((int)o.prices[i])+",\"qty\":"+to_string(o.quantities[i])+"}";}
 return s+"],\"total\":"+to_string((int)o.total)+"}";
}
static string stateJson(){
 string s="{\"menu\":[";
 for(int i=0;i<menuCount;i++){if(i)s+=",";s+="{\"id\":"+to_string(menuItems[i].id)+",\"name\":\""+esc(menuItems[i].name)+"\",\"price\":"+to_string((int)menuItems[i].price)+"}";}
 s+="],\"pending\":[";
 int k=pendingOrders.front;
 for(int i=0;i<pendingOrders.count;i++){if(i)s+=",";s+=orderJson(pendingOrders.data[k]);k=(k+1)%MAX_ORDERS;}
 s+="],\"completed\":[";
 for(Node* n=completedHead;n;n=n->next){if(n!=completedHead)s+=",";s+=orderJson(n->data);}
 s+="],\"cancelled\":[";
 for(int i=cancelledOrders.top;i>=0;i--){if(i!=cancelledOrders.top)s+=",";s+=orderJson(cancelledOrders.data[i]);}
 return s+"]}";
}
static string ok(const string& msg){return "{\"message\":\""+esc(msg)+"\",\"state\":"+stateJson()+"}";}
static string errorJson(const string& msg){return "{\"error\":\""+esc(msg)+"\"}";}
static string decode(const string& s){
 string r;for(size_t i=0;i<s.size();i++){if(s[i]=='+')r+=' ';else if(s[i]=='%'&&i+2<s.size()&&isxdigit((unsigned char)s[i+1])&&isxdigit((unsigned char)s[i+2])){r+=(char)strtol(s.substr(i+1,2).c_str(),NULL,16);i+=2;}else r+=s[i];}return r;
}
static map<string,string> params(const string& q){
 map<string,string> m;stringstream ss(q);string p;while(getline(ss,p,'&')){size_t n=p.find('=');if(n!=string::npos)m[p.substr(0,n)]=decode(p.substr(n+1));}return m;
}
static int route(const string& path,map<string,string>& q,string& body){
 if(path=="/"||path=="/state"){body=ok("");return 200;}
 if(path=="/sort"){sortMenuByPrice();body=ok("Menu sorted by price.");return 200;}
 if(path=="/search"){int id=atoi(q["id"].c_str());body="{\"index\":"+to_string(searchFood(id))+"}";return 200;}
 if(path=="/order"){
  Order o{};o.customerName=q["name"];o.phone=q["phone"];
  if(o.customerName.empty()){body=errorJson("Enter customer name.");return 400;}
  if(o.phone.size()<7||o.phone.size()>15){body=errorJson("Enter a valid phone number.");return 400;}
  stringstream ss(q["items"]);string part;
  while(getline(ss,part,',')){size_t c=part.find(':');if(c==string::npos){body=errorJson("Invalid items.");return 400;}
   int id=atoi(part.substr(0,c).c_str()),qty=atoi(part.substr(c+1).c_str()),i=searchFood(id);
   if(i<0||qty<1||qty>1000||o.itemCount>=MAX_ITEMS){body=errorJson("Invalid food ID, quantity, or item count.");return 400;}
   int n=o.itemCount++;o.foodIds[n]=menuItems[i].id;o.foodNames[n]=menuItems[i].name;o.prices[n]=menuItems[i].price;o.quantities[n]=qty;
  }
  if(!o.itemCount){body=errorJson("Add at least one item.");return 400;}
  o.orderId=nextOrderId;o.total=calculateBill(o,0);
  if(!enqueue(o)){body=errorJson("Order queue is full.");return 400;}
  nextOrderId++;body=ok("Order placed! ID "+to_string(o.orderId));return 200;
 }
 if(path=="/process"){if(!pendingOrders.count){body=errorJson("No pending orders.");return 400;}int id=pendingOrders.data[pendingOrders.front].orderId;processNextOrder();body=ok("Order "+to_string(id)+" processed.");return 200;}
 if(path=="/cancel"){if(!pendingOrders.count){body=errorJson("No pending order to cancel.");return 400;}if(cancelledOrders.top==MAX_ORDERS-1){body=errorJson("Cancelled order stack is full.");return 400;}int id=pendingOrders.data[pendingOrders.front].orderId;cancelNextOrder();body=ok("Order "+to_string(id)+" cancelled.");return 200;}
 body=errorJson("Not found.");return 404;
}
static void sendAll(int s,const string& data){size_t n=0;while(n<data.size()){int k=send(s,data.c_str()+n,(int)(data.size()-n),0);if(k<=0)break;n+=k;}}
static void handle(int client){
 char b[8192];int n=recv(client,b,sizeof(b)-1,0);if(n<=0)return;b[n]=0;
 string line=string(b).substr(0,string(b).find("\r\n"));stringstream ss(line);string method,target,ver;ss>>method>>target>>ver;
 string path=target,query;size_t qm=target.find('?');if(qm!=string::npos){path=target.substr(0,qm);query=target.substr(qm+1);}
 string body,status="200 OK";int code=200;
 if(method=="OPTIONS")status="204 No Content";
 else if(method=="GET"){auto q=params(query);code=route(path,q,body);if(code==400)status="400 Bad Request";else if(code==404)status="404 Not Found";}
 else{code=405;status="405 Method Not Allowed";body=errorJson("Use GET.");}
 string response="HTTP/1.1 "+status+"\r\nContent-Type: application/json; charset=utf-8\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Methods: GET, OPTIONS\r\nAccess-Control-Allow-Headers: *\r\nContent-Length: "+to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body;
 sendAll(client,response);
}
int main(int argc,char** argv){
 const char* p=getenv("PORT");int port=argc>1?atoi(argv[1]):(p?atoi(p):8080);initializeMenu();
 int srv=(int)socket(AF_INET,SOCK_STREAM,0);int yes=1;setsockopt(srv,SOL_SOCKET,SO_REUSEADDR,(const char*)&yes,sizeof(yes));
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_ANY);a.sin_port=htons(port);
 if(bind(srv,(sockaddr*)&a,sizeof(a))<0||listen(srv,20)<0){cerr<<"Could not bind port "<<port<<endl;return 1;}
 cout<<"Cafe API listening on "<<port<<endl;
 while(true){int c=(int)accept(srv,NULL,NULL);if(c<0)continue;handle(c);CLOSESOCK(c);}
 return 0;
}