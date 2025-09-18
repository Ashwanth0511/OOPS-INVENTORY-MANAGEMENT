#include<bits/stdc++.h>
using namespace std;
 
string cur_user="none";
class User{
public:
   
    string name;
    string pass;
    string role;
    string address;
User(string name,string pass,string role,string address){
    this->name = name;
    this->pass = pass;
    this->role = role;
    this->address = address;
}



};

vector<User>users;
string check(string n,string pass){
    for(int i = 0;i < users.size();i++){
        if(users[i].name == n && users[i].pass == pass ){
            cur_user = n;
            return users[i].role;
        }
    }
    return "None";
}
class Items{
public:
    string item_name;
    string item_category;
    string item_supply;
    int stock;
    string date;
Items(string n,string c,string s,int sto,string d){
       item_name = n;
       item_category = c;
       item_supply = s;
       stock = sto;
       date = d;
}
void display(){
    cout <<"Name : " << item_name<<endl;
    cout <<"category : " << item_category << endl;
    cout << "Supply : " << item_supply << endl;
    cout <<"Stocks : "<< stock << endl;
}
};

class Inventory{
    public:
     vector<Items>inven;
    
     void Addinventory(Items item){
        inven.push_back(item);
     }
     void updateInventory(string name,string change,string what){
         for(int i = 0;i < inven.size();i++){
            if(inven[i].item_name == name){
                if(what == "category"){
                    inven[i].item_category = change;
                }else if(what == "Supply"){
                    inven[i].item_supply = change;
                }else if(what=="stock"){
                    inven[i].stock = stoi(change);
                }
                cout << "Update Take place"<< endl;
                return;
            }
         }
         cout <<"No records found" << endl;
     }
     void DeleteInven(string name){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].item_name == name){
                inven.erase(inven.begin()+i);
            }
        }
     }
     void display(){
        for(int i = 0;i < inven.size();i++){
            cout << "ID" << " : "<<i+1 << endl;
            inven[i].display();
            cout << endl;
        }
     }
      void filterbycategory(string category){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].item_category == category){
                 cout << "ID" << " : "<<i+1 << endl;
            inven[i].display();
            cout << endl;
            }
        }
     }

     void filterbySupply(string supply){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].item_supply == supply){
                 cout << "ID" << " : "<<i+1 << endl;
            inven[i].display();
            cout << endl;
            }
        }
     }

     void filterbystock(int stock){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].stock >= stock){
                 cout << "ID" << " : "<<i+1 << endl;
            inven[i].display();
            cout << endl;
            }
        }
     }
     void filterbycdate(string category){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].date == category){
                 cout << "ID" << " : "<<i+1 << endl;
            inven[i].display();
            cout << endl;
            }
        }
     }
     void registerStock(string name,int s){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].item_name == name){
                cout <<"Register Successfully"<< endl;
                inven[i].stock += s;
                return;
            }
        }
        cout <<"COntact Admin to register new item" << endl;
     }
      void UpdateStock(string name,int s){
        for(int i = 0;i < inven.size();i++){
            if(inven[i].item_name == name && inven[i].stock>=s){
                cout <<"Updated Successfully"<< endl;
                inven[i].stock -= s;
                return;
            }
        }
        cout <<"Sorry current stock is too low!" << endl;
     }

};

class Order{
    public:
      
      static int irders;
      int ord_id;
      string cus;
      string status;
      vector<pair<Items,int>>item;
      Order(){irders++;
        ord_id = irders;
        cus = cur_user;
       status = "None";
    }
     void Orderupdate(pair<Items,int>it){
        
       item.push_back(it);
       
       status = "active";
       
      }
      
      

};
int Order::irders= 1;
vector<Order>order;
void viewActive(){
        for(int i = 0;i < order.size();i++){
            if(order[i].cus == cur_user && order[i].status == "active"){
                cout <<i+1<<" : " << endl;
                cout << "Status :" << order[i].status << endl;
                cout <<"Items Ordered:" << endl;
                for(int j = 0;j < order[i].item.size();j++){
                    pair<Items,int> p = order[i].item[j];
                 cout << p.first.item_name<<" : "<<p.second << endl;
                } 
            }
        }
      }


void viewOrder(){
    int f = 0;
        for(int i = 0;i < order.size();i++){
            
            if(order[i].cus == cur_user){
                if(order[i].status != "active") continue;
                cout <<i+1<<" : " << endl;
                cout << "Status :" << order[i].status << endl;
                f= 1;
                cout <<"Items Ordered:" << endl;
                for(int j = 0;j < order[i].item.size();j++){
                    pair<Items,int> p = order[i].item[j];
                 cout << p.first.item_name<<" : "<<p.second << endl;
                } 
            }
        }
        if(f == 0) cout <<"No order placed" << endl;
      }



int main(){

    User a1("Ashwanth","123","admin","123,west");
     users.push_back(a1);
    User s1("manoj","123","staff","123,123");
     users.push_back(s1);
    Order o0;
    Items i1("Laptop","Electronics","Acer",10,"10/6/2025");
    Items i2("Table","Furniture","Woodland",1,"11/6/2025");
    Inventory In;
    In.Addinventory(i1);
    In.Addinventory(i2);

    int ch;
    
    while(true){
    cout << "1. Login" << endl;
    cout << "2. signup" << endl;
    cout <<"Enter choice" << endl;
    cin>> ch;
    switch(ch){
        case 1:{
            cout << "Enter User name : ";
            string n;
            cin >> n;
            cout <<"Enter password : ";
            string pass;
            cin >> pass;
            string role = check(n,pass);
         if(role == "None"){
            cout << "Wrong User name or pass" << endl;
         }
         cout << endl;
         cout << endl;

         int choice,flag = 1;


         if(role == "staff"){
            cout << "Welcome Staff!" << endl;

             while(flag){
            cout <<"1. View all inventory items"<< endl;
            cout <<"2. Register a new stock" << endl;
            cout <<"3.Update Stock details"<<endl;
            cout <<"4.Delete inventory item" << endl;
            cout <<"5. Validate Orders" << endl;
            cout <<"5.Logout" << endl;
            cout <<" Enter your choice:";
            cin >> choice;
            cout << endl;
            cout << endl;

            switch(choice){
                case 1:{
                    In.display();
                    break;
                }
                case 2:{
                    string i_name;
                    int s;
                    cout << "Enter item name : ";
                    cin >> i_name;
                    cout << "ENter number of stocks to update : ";
                    cin >> s;
                    In.registerStock(i_name,s);
                    break;
                }
                case 3:{
                    string i_name;
                    int s;
                    cout << "Enter item name : ";
                    cin >> i_name;
                    cout << "ENter number of stocks to update : ";
                    cin >> s;
                    In.UpdateStock(i_name,s);
                    break;
                }
                case 4:{
                    int s;
                    cout << "Enter Stock to search:";
                    cin >> s;
                    In.filterbystock(s);
                    break;
                }
               
              
                case 5:{
                    cout << "Logout Successfull" << endl;
                    flag = 0;
                    break;
                }default :{
                    cout <<"Enter Valid Choice"<< endl;
                    break;
                }
            }

            }

         }



         if(role == "admin"){
            cout << "Welcome Admin!" << endl;

            while(flag){
                cout <<"1. View all inventory items"<< endl;
                cout << "2. Filter items by category" << endl;
                cout << "3. Filter items by supplier"<<endl;
                 cout <<"4. Filter items by stock level" << endl;
                cout <<"5. Filter items by date added" << endl;
                cout <<"6. Add new inventory item" << endl;
            cout <<"7.Update inventory item"<<endl;
            cout <<"8.Delete inventory item" << endl;
            cout <<"9.Logout" << endl;
            cout <<" Enter your choice:";
            cin >> choice;
            cout << endl;
            cout << endl;

            switch(choice){
                case 1:{
                    In.display();
                    break;
                }
                case 2:{
                    string cat;
                    cout << "Enter category to search:";
                    cin >> cat;
                    In.filterbycategory(cat);
                    break;
                }
                case 3:{
                    string supplier;
                    cout << "Enter Supplier to search:";
                    cin >> supplier;
                    In.filterbySupply(supplier);
                    break;
                }
                case 4:{
                    int s;
                    cout << "Enter Stock to search:";
                    cin >> s;
                    In.filterbystock(s);
                    break;
                }
                case 5:{
                    string date;
                    cout << "Enter date to search:";
                    cin >> date;
                    In.filterbycdate(date);
                    break;
                }
                case 6:{
                    string name,cat,sup,date;
                    int stock;
                    cout <<"Name : " ;
                    cin >> name;
                    cout <<"category : " ; cin >> cat;
                    cout << "Supply : " ; cin >> sup;
                    cout <<"Stocks : "; cin >> stock;
                    cout <<"date : "; cin >> date;
                    Items item(name,cat,sup,stock,date);
                    In.Addinventory(item);
                    break;
                }
                case 7:{
                      string na,change,what;
                     cout << "Enter Item name : "; cin >> na;
                     cout << "Enter Field to change : "; cin >> what;
                     cout <<"Enter a update needed : ";cin >> change;

                    In.updateInventory(na,change,what);
                    break;
                }
                case 8:{
                    string na;
                    cout <<"Enter Item name to delete : "; cin >> na;
                    In.DeleteInven(na);
                    break;
                }case 9:{
                    cout << "Logout Successfull" << endl;
                    flag = 0;
                    break;
                }default :{
                    cout <<"Enter Valid Choice"<< endl;
                    break;
                }
            }

            }
         }
         if(role == "customer"){
            cout <<"Welcome Customer" << endl;


             while(flag){
                cout <<"1. View Profile"<< endl;
                cout << "2. Edit Profile" << endl;
                cout << "3. Available inventory Items"<<endl;
                 cout <<"4. Place Order" << endl;
                cout <<"5. view order history" << endl;
                cout <<"6. view status" << endl;
            
            cout <<"7.Logout" << endl;
            cout <<" Enter your choice:";
            cin >> choice;
            cout<<endl;
            cout<<endl;

            switch(choice){
                case 1:{
                    for(int i = 0;i < users.size();i++){
        if(users[i].name == cur_user ){
            cout << "Name:" << users[i].name<< endl;
            cout <<"Address : "<< users[i].address<< endl;
            
        }
    }
                    break;
                }
                case 2:{
                    string w,n;
                    cout << "Enter field to change :" ; cin >> w;
                    cout << "Enetr ehat to change : "; cin >> n;
                     for(int i = 0;i < users.size();i++){
        if(users[i].name == cur_user ){
          if(w == "name"){
            users[i].name = n;
          }
          if(w == "password"){
            users[i].pass = n;
          }
          if(w == "address"){
            users[i].address = n;
          }
          
        }
    }
                }
                case 3:{
                     cout << "Available inventory items:" << endl;
                     In.display();
                    break;
                }
                case 4:{
                    Order o1;
                  cout << "Available inventory items:" << endl;
                     In.display();
                     int c;
                     while(c != 2){
                        cout <<"1.Choose Item"<< endl;
                        cout << "2. conform order" << endl;
                       cin >> c;
                       switch(c){
                        case 1:{
                            int id,qty;
                     cout << "Enter Id to place order : " ;
                    cin >> id;
                    cout << "Enter Quantity : "; cin>>qty;
                    id--;
                    Items it = (In.inven[id]);
                    if(it.stock >= qty){
                        In.inven[id].stock-=qty;
                        o1.Orderupdate({In.inven[id],qty});
                    }else{
                        cout << "Sorry Stock unavailable!" << endl;
                    }
                    break;
                        }
                       }
                     }
                     if(o1.status =="active")
                     order.push_back(o1);
                     break;
                     
                }
                case 5:{
                    
                    viewOrder();
                    break;
                }
                case 6:{
                    viewActive();
                    break;
                }
              case 7:{
                    cout << "Logout Successfull" << endl;
                    flag = 0;
                    break;
                }default :{
                    cout <<"Enter Valid Choice"<< endl;
                    break;
                }
            }

            }
         }
            break;
        }
        case 2:{
            string username,pass,address;
            cout << "Enter Your name:" ; cin >> username;
            cout <<"Enter Password : " ; cin >> pass;
            cout <<"Enter Address : "; cin >> address;
            User u1(username,pass,"customer",address);
            cout << "Now login and Continue!" << endl;
            users.push_back(u1);
            break;
        }
    }
    }
}