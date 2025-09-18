#include<bits/stdc++.h>
using namespace std;

class Customer{
public:
    int cus_id;
    string cus_name;
    string cus_no;

    Customer(int id,string name,string no){
        cus_id = id;
        cus_name = name;
        cus_no = no;
    }

    int getCus_id(){
        return cus_id;
    }
};

class Taxidet{
public:
    static int booked;
    int bookid;
    int cus_id;
    string from;
    string to;
    int pickuptime;
    int droptime;
    int amount;

    Taxidet(int id,string pick,string drop,int t){
        bookid = booked++;
        cus_id = id;
        from = pick;
        to = drop;
        pickuptime = t;

        int distUnits = abs(from[0] - to[0]);  // letters apart
        int distKm = distUnits * 15;           // each unit = 15 km

        amount = 100;
        if(distKm > 5) amount += (distKm - 5) * 10;

        droptime = pickuptime + distKm / 15;   // travel time
    }
};
int Taxidet::booked = 1;

class Taxi{
public:
    int id;
    string dest = "A";
    int avail = 0;
    int totalEarnings = 0;
    vector<Taxidet> bookings;

    Taxi(int id){
        this->id = id;
    }

    void addBooking(Taxidet td){
        bookings.push_back(td);
        dest = td.to;
        avail = td.droptime;
        totalEarnings += td.amount;
    }

    void printDetails(){
        cout << "Taxi-" << id << " Total Earnings: Rs. " << totalEarnings << endl;
        cout << "BookingID\tCustomerID\tFrom\tTo\tPickupTime\tDropTime\tAmount\n";
        for(auto &b : bookings){
            cout << b.bookid << "\t" << b.cus_id << "\t" 
                 << b.from << "\t" << b.to << "\t" 
                 << b.pickuptime << "\t" << b.droptime << "\t" 
                 << b.amount << endl;
        }
        cout << endl;
    }
};

int main(){
    vector<Taxi> tx;
    for(int i=1;i<=3;i++) tx.push_back(Taxi(i));

    while(true){
        int ch;
        cout << "1. Call Taxi Booking\n";
        cout << "2. Taxi Details\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> ch;

        switch(ch){
            case 1:{
                int cus_id, time;
                string pick, drop;
                cout << "Enter CustomerID: "; cin >> cus_id;
                cout << "Enter Pickup Point (A-F): "; cin >> pick;
                cout << "Enter Drop Point (A-F): "; cin >> drop;
                cout << "Enter Pickup Time: "; cin >> time;

                Taxi* chosen = nullptr;
                int minDist = INT_MAX;

                for(auto &taxi : tx){
                    if(taxi.avail <= time){ // free
                        int dist = abs(taxi.dest[0]-pick[0]);
                        if(dist < minDist || 
                          (dist == minDist && chosen != nullptr && taxi.totalEarnings < chosen->totalEarnings)){
                            chosen = &taxi;
                            minDist = dist;
                        }
                    }
                }

                if(chosen == nullptr){
                    cout << "Booking Rejected! No Taxi Free.\n";
                } else {
                    Taxidet td(cus_id, pick, drop, time);
                    chosen->addBooking(td);
                    cout << "Taxi can be allotted.\nTaxi-" << chosen->id << " is allotted\n";
                }
                break;
            }
            case 2:{
                for(auto &taxi : tx) taxi.printDetails();
                break;
            }
            case 3:{
                return 0;
            }
            default:{
                cout<<"Enter valid choice"<<endl;
            }
        }
    }
}
