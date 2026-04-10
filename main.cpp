#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cstring>
#include<fstream>
#include<cmath>
using namespace std;
struct centroid{
    double lat;
    double lon;
    double profit;
};


struct storeanalytics{
double totalsales;
double totaloperationalcost;
double profit;
double monthlysales[12];
double growth;
double performance;
storeanalytics(){
    totalsales=0;
    totaloperationalcost=0;
    profit=0;
    for(int i=0;i<12;i++){
        monthlysales[i]=0;
    }
    growth=0;
    performance=0;
}
};
struct salesforecast{
char* month;
double predictedsales;
double cr;
salesforecast(){
    month=new char[10];
    predictedsales=0;
    cr=0;
}
void operator=(salesforecast&a){
    strcpy(month,a.month);
    predictedsales=a.predictedsales;
    cr=a.cr;
}
~salesforecast(){
    delete[]month;
}
};

struct product{
char*SKU;
char*pname;
double unitprice;
void operator=(product&a){
    strcpy(SKU,a.SKU);
    strcpy(pname,a.pname);
    unitprice=a.unitprice;
}
product(){
    SKU=new char[4];
    pname=new char[10];
}
~product(){
delete[]SKU;
delete[]pname;
}
};
struct employee{
int eID;
char*ename;
double salary;
employee(){
    ename=new char[10];
}
void operator=(employee&a){
    eID=a.eID;
    salary=a.salary;
    strcpy(ename,a.ename);
}
~employee(){
     delete[]ename;
}
};
struct geocoordinates{
double glat;
double glong;
};
struct store{
char*sname;
int sID;
geocoordinates location;
double smonthlycost;
employee manager;
employee*staff;
storeanalytics sa;
salesforecast sf;
int customercountmonthly[24];
void operator=(store&a){

    strcpy(sname,a.sname);
    sID=a.sID;
    location=a.location;
    smonthlycost=a.smonthlycost;
    sa=a.sa;
    sf=a.sf;
    manager=a.manager;
    for(int i=0;i<5;i++){
        staff[i]=a.staff[i];
    }
}
store(){
    sname=new char[10];
    staff=new employee[5];
}


~store(){
    delete[]sname;
    delete[]staff;
}
};
struct salesdata{
    int ID;
    product* item;
    int quantity;
    string date;
    string time;
    double totalsaleamount;
    ~salesdata(){
        delete[] item;
    }
    };
struct report{
        store*topstore;
        store*bottomstore;
        report(){
            topstore=new store[10];
            bottomstore=new store[5];
        }
        ~report(){
            
            delete[]topstore;
            delete[]bottomstore;
        }
        };
        struct subcluster{
            char*ID;
            char*name;
            store*storelist;
            centroid subcenter;
            subcluster(){
                ID=new char[10];
                name=new char[10];
                storelist=new store[100];
            }
            ~subcluster(){
                delete[]ID;
                delete[]name;
                delete[]storelist;
            }
            };
        
        struct cluster{
            char*cID;
            char*name;
            subcluster*subclusterlist;
            centroid center;
            cluster(){
                cID=new char[10];
                name=new char[10];
                subclusterlist=new subcluster[3];
            }
            ~cluster(){
                delete[]cID;
                delete[]name;
                delete[]subclusterlist;
            }
        };
//function to initialize random data
 void initialize(store *ptr,int size,product*arr,int size1,salesdata*record,int size2){
            srand(time(0));
        for(int i=0;i<size;i++){
            
                strcpy(ptr[i].sname,"store");
                if(i<10){
                ptr[i].sname[5]=i+48;
                ptr[i].sname[6]='\0';
                }
                else if(i>9){
                    ptr[i].sname[5]=i/10+48;
                    ptr[i].sname[6]=i%10+48;
                    ptr[i].sname[7]='\0';

                }
            
            ptr[i].sID=rand()%100+1;
            genid:
            for(int j=0;j<i;j++){
                if(ptr[i].sID==ptr[j].sID){
                    ptr[i].sID=rand()%101;
                    goto genid;
                }
            }
            ptr[i].location.glat=rand()%180-90+rand()%101/100.0;
            genlat:
            for(int j=0;j<i;j++){
                if(ptr[i].location.glat==ptr[j].location.glat){
                    ptr[i].location.glat=rand()%180-90+rand()%101/100.0;
                    goto genlat;
                }
            }
            ptr[i].location.glong=rand()%360-180+rand()%101/100.0;
            genlong:
            for(int j=0;j<i;j++){
                if(ptr[i].location.glong==ptr[j].location.glong){
                    ptr[i].location.glong=rand()%360-180+rand()%101/100.0;
                    goto genlong;
                }
            }
            ptr[i].smonthlycost=rand()%50000+100000+rand()%101/100.0;
            genmc:
            for(int j=0;j<i;j++){
                if(ptr[i].smonthlycost==ptr[j].smonthlycost){
                    ptr[i].smonthlycost=rand()%50000+100000+rand()%101/100.0;
                    goto genmc;
                }
            }
            ptr[i].manager.eID=rand()%1000+1;
            genmid:
            for(int j=0;j<i;j++){
                if(ptr[i].manager.eID==ptr[j].manager.eID){
                    ptr[i].manager.eID=rand()%1000+1;
                    goto genmid;
                }
            }
            
            strcpy(ptr[i].manager.ename,"man");
            if(i<10){
                ptr[i].manager.ename[3]=i+48;
                ptr[i].manager.ename[4]='\0';
                }
                else if(i>9){
                    ptr[i].manager.ename[3]=i/10+48;
                    ptr[i].manager.ename[4]=i%10+48;
                    ptr[i].manager.ename[5]='\0';
                }
                ptr[i].manager.salary=rand()%10000+15000+rand()%101/100.0;
                genmsalary:
            for(int j=0;j<i;j++){
                if(ptr[i].manager.salary==ptr[j].manager.salary){
                    ptr[i].manager.salary=rand()%10000+15000+rand()%101/100.0;
                    goto genmsalary;
                }
            }
            
            for(int j=0;j<5;j++){
            
            strcpy(ptr[i].staff[j].ename,ptr[i].sname);
            if(i<10){
                ptr[i].staff[j].ename[6]='e';
                ptr[i].staff[j].ename[7]=j+48;
                ptr[i].staff[j].ename[8]='\0';
            }
            if(i>9){
                ptr[i].staff[j].ename[7]='e';
                ptr[i].staff[j].ename[8]=j+48;
                ptr[i].staff[j].ename[9]='\0';
            }
            ptr[i].staff[j].eID=rand()%5000+1;
            geneid:
            for(int k=0;k<j;k++){
                if(ptr[i].staff[j].eID==ptr[i].staff[k].eID){
                    ptr[i].staff[j].eID=rand()%5000+1;
                    goto geneid;
                }
            }
            ptr[i].staff[j].salary=rand()%5000+10000+rand()%101/100.0;
            }
            for(int j=0;j<24;j++){
                ptr[i].customercountmonthly[j]=rand()%5000+10000+rand()%101/100.0;
            }
           
        }
        for(int i=0;i<size1;i++){
            
            if(i<10){
                strcpy(arr[i].SKU,"p0");
                arr[i].SKU[2]=i+48;
                arr[i].SKU[3]='\0';
            }
            else if(i>=10){
                arr[i].SKU[0]='p';
                arr[i].SKU[1]=i/10+48;
                arr[i].SKU[2]=i%10+48;
                arr[i].SKU[3]='\0';
            }
    
            strcpy(arr[i].pname,"shirt");
            if(i<10){
            arr[i].pname[5]=i+48;
            arr[i].pname[6]='\0';

            }
            else if(i>=10){
                arr[i].pname[5]=i/10+48;
                arr[i].pname[6]=i%10+48;
                arr[i].pname[7]='\0';
            }
            arr[i].unitprice=rand()%4000+1000+rand()%101/100.0;
        }
        for(int i=0;i<size2;i++){
            int a=rand()%100;
            int c=rand()%30+1;
            int d=rand()%12+1;
            int e=rand()%59+1;
            int f=rand()%4+1;
            record[i].ID=ptr[a].sID;
            record[i].item=new product[f];
            record[i].quantity=f;
            record[i].totalsaleamount=0;
            for(int j=0;j<f;j++){
                int b=rand()%35;
                record[i].item[j]=arr[b];
            }
            for(int j=0;j<f;j++){
                record[i].totalsaleamount+=record[i].item[j].unitprice;
            }
            record[i].date="DDMMYY";
            record[i].time="TIME";
            
            if(c<10){
            record[i].date[0]='0';
            record[i].date[1]=c+48;
            }
            else{
                record[i].date[0]=c/10+48;
                record[i].date[1]=c%10+48;
            }
            if(d<10){
            record[i].date[2]='0';
            record[i].date[3]=d+48;
            }
            else{
                record[i].date[2]=d/10+48;
                record[i].date[3]=d%10+48;
            }
            record[i].date[4]='2';
            record[i].date[5]='4';
            
            if(d<10){
                record[i].time[0]='0';
                record[i].time[1]=d+48;
                }
                else{
                    record[i].time[0]=d/10+48;
                    record[i].time[1]=d%10+48;
                }
            if(e<10){
                record[i].time[2]='0';
                record[i].time[3]=e+48;
            }
            else{
                record[i].time[2]=e/10+48;
                record[i].time[3]=e%10+48;
            }
            
        }
    }
    void freestaff(store*arr,int size){
        for(int i=0;i<size;i++){
            
                delete[]arr[i].staff;
            }
        
    }
    //function to write data into the file
    void writedata(store*arr,int size,product*list,int size1,salesdata*record,int size2){
    ofstream outfile("testing1.txt");
        if(!outfile)
        cout<<"error in write data";
        else{
            for(int i=0;i<size;i++){
                outfile<<arr[i].sname<<" "<<arr[i].sID<<" "<<arr[i].location.glat<<" "<<arr[i].location.glong<<" "<<arr[i].smonthlycost<<" "<<arr[i].manager.eID<<" "<<arr[i].manager.ename<<" "<<arr[i].manager.salary<<" ";
                for(int j=0;j<5;j++){
                    outfile<<arr[i].staff[j].ename<<" "<<arr[i].staff[j].eID<<" "<<arr[i].staff[j].salary<<" ";
                }
                for(int j=0;j<24;j++){
                    outfile<<arr[i].customercountmonthly[j]<<" ";
                }
                
            }
            for(int i=0;i<size1;i++){
                outfile<<list[i].SKU<<" "<<list[i].pname<<" "<<list[i].unitprice<<endl;
            }
            outfile<<size2<<" ";
            

            for(int i=0;i<size2;i++){
                outfile<<record[i].ID<<" "<<record[i].quantity<<" ";
    
                for(int j=0;j<record[i].quantity;j++){
                    outfile<<record[i].item[j].SKU<<" ";
                }
                
                outfile<<" "<<record[i].date<<" "<<record[i].time<<" "<<record[i].totalsaleamount<<" ";
                
            }
        }
        outfile.close();
        

    }
//function to read data from the file
    void readdata(store*arr,int size,product*list,int size1,salesdata*record,int size2){
        ifstream infile("testing1.txt");
        char a;
        if(infile.peek()==EOF){
            cout<<"initializing the data"<<endl;
            initialize(arr,size,list,size1,record,size2);
            cout<<"writing..."<<endl;
            writedata(arr,size,list,size1,record,size2);
            cout<<"returning...."<<endl;
            return;
        }
        else{
            cout<<"reading data";
        }
        if(!infile)
        cout<<"error in read";
        else{
            for(int i=0;i<size;i++){
                arr[i].sname=new char[8];
                arr[i].manager.ename=new char[6];
                infile>>arr[i].sname>>arr[i].sID>>arr[i].location.glat>>arr[i].location.glong>>arr[i].smonthlycost>>arr[i].manager.eID>>arr[i].manager.ename>>arr[i].manager.salary;
                for(int j=0;j<5;j++){
                    arr[i].staff= new employee[5];
                    arr[i].staff[j].ename=new char[10];
                    infile>>arr[i].staff[j].ename>>arr[i].staff[j].eID>>arr[i].staff[j].salary;
                }
                for(int j=0;j<24;j++){
                    infile>>arr[i].customercountmonthly[j];
                }
                
            }
            
            for(int i=0;i<size1;i++){
                list[i].SKU=new char[4];
                list[i].pname=new char[10];
                infile>>list[i].SKU>>list[i].pname>>list[i].unitprice;
                
            }
            
            int trans;
            infile>>trans;
            
            for(int i=0;i<trans;i++){
        
                infile>>record[i].ID;
                infile>>record[i].quantity;
                string a[record[i].quantity];
                for(int j=0;j<record[i].quantity;j++){
                infile>>a[j];
                }
                 infile>>record[i].date>>record[i].time>>record[i].totalsaleamount;
                
                
                record[i].item=new product[record[i].quantity];
                for(int j=0;j<35;j++){
                    for(int k=0;k<record[i].quantity;k++){
                    if(strcmp(list[j].SKU,a[k].c_str())==0){
                        record[i].item[k]=list[j];
                    }
                }
                }
                
             }
            // cout<<"hello2";
            infile.close();
        }
    }
    //function to find store by its id
    int findstore(store*arr,int num,int id){
        for(int i=0;i<num;i++){
            if(arr[i].sID==id)
            return i;
        }
        cout<<"id not found";
    }
    //function to calculate and print store analytics
    void storeanalytics(salesdata*record,int num,store*arr,int num1,int id=0,int choice=0){
        int x,y;
        double monthlyrate[11];
        if(choice==1){
            int i=findstore(arr,num1,id);
            cout<<"total sale : "<<arr[i].sa.totalsales<<endl;
            cout<<"total operational cost : "<<arr[i].sa.totaloperationalcost<<endl;
            cout<<"total profit : "<<arr[i].sa.profit<<endl;
            cout<<"total monthly sales : ";
            for(int j=0;j<12;j++){
                cout<<arr[i].sa.monthlysales[j]<<" ";
            }
            cout<<endl;
            cout<<"total growth rate : "<<arr[i].sa.growth<<endl;
            return;
        }
        for(int i=0;i<num;i++){
            int a=findstore(arr,num1,record[i].ID);
            arr[a].sa.totalsales+=record[i].totalsaleamount;
        }
        for(int i=0;i<num1;i++){
            arr[i].sa.totaloperationalcost=arr[i].smonthlycost*12;
        }
        for(int i=0;i<num1;i++){
            arr[i].sa.profit=arr[i].sa.totalsales-arr[i].sa.totaloperationalcost;
        }
        for(int i=0;i<num;i++){
            int store=findstore(arr,num1,record[i].ID);
            x=record[i].date[2]-48;
            y=record[i].date[3]-48;
            x=x*10+y;
            arr[store].sa.monthlysales[x-1]+=record[i].totalsaleamount;
        }
        for(int i=0;i<num1;i++){
            for(int j=0;j<11;j++){
                monthlyrate[j]=(arr[i].sa.monthlysales[j+1]-arr[i].sa.monthlysales[j])/arr[i].sa.monthlysales[j];
                monthlyrate[j]*=100;
                arr[i].sa.growth+=monthlyrate[j];
            }
            arr[i].sa.growth/=11;
        }
        for(int i=0;i<num1;i++){
            arr[i].sa.performance=(arr[i].sa.totalsales*0.20+arr[i].sa.profit*0.30+arr[i].sa.growth*0.50);
        }
        
    }
    //function to check if the array is sorted
    bool sorted(double arr[],int size){
        for(int i=0;i<99;i++){
            if(arr[i]<arr[i+1]) return false;
        }
        return true;
    }
    //function to rank stores according to their sales
    void rankingsales(store*ptr,int size,report&sales){
        
        int idx[100];
        double sale[100];
        for(int i=0;i<100;i++){
            sale[i]=ptr[i].sa.totalsales;
            idx[i]=i;
        }
       
        while(!sorted(sale,size)){
            for(int i=0;i<size-1;i++){
            if(sale[i]<sale[i+1]){
                swap(idx[i],idx[i+1]);
                swap(sale[i],sale[i+1]);
            }
        }
        }
        for(int i=0;i<10;i++){
        sales.topstore[i]=ptr[idx[i]];
        }
        cout<<"the top stores are : "<<endl;
        for(int i=0;i<10;i++){
            cout<<"store id : "<<sales.topstore[i].sID<<endl;
            cout<<"store sales : "<<sales.topstore[i].sa.totalsales<<endl;
        }
        cout<<"the bottom stores are : "<<endl;
        for(int i=0;i<5;i++){
            sales.bottomstore[i]=ptr[idx[100-i-1]];
        }
        for(int i=0;i<5;i++){
            cout<<"store id : "<<sales.bottomstore[i].sID<<endl;
            cout<<"store sales : "<<sales.bottomstore[i].sa.totalsales<<endl;
        }

    }
    //function to rank stores according to their profit

void rankingprofit(store*ptr,int size,report&profit){
    
    int idx[100];
        double prof[100];
        for(int i=0;i<100;i++){
            prof[i]=ptr[i].sa.profit;
            idx[i]=i;
        }
       
        while(!sorted(prof,size)){
            for(int i=0;i<size-1;i++){
            if(prof[i]<prof[i+1]){
                swap(idx[i],idx[i+1]);
                swap(prof[i],prof[i+1]);
            }
        }
        }
        for(int i=0;i<10;i++){
        profit.topstore[i]=ptr[idx[i]];
        }
        cout<<"the top stores are : "<<endl;
        for(int i=0;i<10;i++){
            cout<<"store id : "<<profit.topstore[i].sID<<endl;
            cout<<"store profit : "<<profit.topstore[i].sa.profit<<endl;
        }
        cout<<"the bottom stores are : "<<endl;
        for(int i=0;i<5;i++){
            profit.bottomstore[i]=ptr[idx[100-i-1]];
        }
        for(int i=0;i<5;i++){
            cout<<"store id : "<<profit.bottomstore[i].sID<<endl;
            cout<<"store profit : "<<profit.bottomstore[i].sa.profit<<endl;
        }
}
    //function to rank stores according to their performance

void rankingperformance(store*ptr,int size,report&performance){
    
        int idx[100];
        double rate[100];
        for(int i=0;i<100;i++){
            rate[i]=ptr[i].sa.performance;
            idx[i]=i;
        }
       
        while(!sorted(rate,size)){
            for(int i=0;i<size-1;i++){
            if(rate[i]<rate[i+1]){
                swap(idx[i],idx[i+1]);
                swap(rate[i],rate[i+1]);
            }
        }
        }
        for(int i=0;i<10;i++){
        performance.topstore[i]=ptr[idx[i]];
        }
        cout<<"the top stores are : "<<endl;
        for(int i=0;i<10;i++){
            cout<<"store id : "<<performance.topstore[i].sID<<endl;
            cout<<"store sales : "<<performance.topstore[i].sa.totalsales<<endl;
            cout<<"store profit : "<<performance.topstore[i].sa.profit<<endl;
            cout<<"store growthrate : "<<performance.topstore[i].sa.growth<<endl;
        }
        cout<<"the bottom stores are : "<<endl;
        for(int i=0;i<5;i++){
            performance.bottomstore[i]=ptr[idx[100-i-1]];
        }
        for(int i=0;i<5;i++){
            cout<<"store id : "<<performance.bottomstore[i].sID<<endl;
            cout<<"store sales : "<<performance.bottomstore[i].sa.totalsales<<endl;
            cout<<"store profit : "<<performance.bottomstore[i].sa.profit<<endl;
            cout<<"store growthrate : "<<performance.bottomstore[i].sa.growth<<endl;
        }
}
void forecastgraph(store*arr,int size){
    double sale[100];
    for(int i=0;i<100;i++){
        sale[i]=arr[i].sf.predictedsales;
    }
    cout<<"each star represents 10000 sale : "<<endl;
    for(int i=0;i<100;i++){
        cout<<"store id is : "<<arr[i].sID<<endl;
        
        while(sale[i]>=10000){
            cout<<"*";
            sale[i]-=10000;
        }
        cout<<endl;
    }
}
    //function to predict the next month sales of a store

void forecastreport(store*arr,int size,int id,int choice){
double wma=0;
double sma=0;
double sd=0;
double error=0;

for(int i=0;i<size;i++){

    strcpy(arr[i].sf.month,"JANUARY");
    for(int j=0;j<12;j++){
        if(j+1>=10){
            wma+=arr[i].sa.monthlysales[j]*(2*(j+1));
        }
        else{
        wma+=arr[i].sa.monthlysales[j]*(j+1);
        }
    }
    arr[i].sf.predictedsales=wma/111;
    wma=0;
}
for(int i=0;i<size;i++){
    for(int j=0;j<12;j++){
        if(j+1>=10)
        sma+=arr[i].sa.monthlysales[j]*(2*(j+1));
        else
        sma+=arr[i].sa.monthlysales[j]*(j+1);
    }
    sma/=78;
    for(int j=0;j<12;j++){
        sd+=pow(arr[i].sa.monthlysales[j]-sma,2);
    }
    sd=sqrt(sd/12);
    error=(sd/arr[i].sf.predictedsales)*100;
    arr[i].sf.cr=100-error;
    sma=0;
    sd=0;
}
if(choice==1){
for(int i=0;i<size;i++){
    cout<<"store id : "<<arr[i].sID<<endl;
    cout<<"month : "<<arr[i].sf.month<<endl;
        //  for(int j=0;j<12;j++){
        //         cout<<arr[i].sa.monthlysales[j]<<" ";
        //     }
        //     cout<<endl;
    cout<<"the predicted sales for next month : "<<arr[i].sf.predictedsales<<endl;
    cout<<"the confidence rate : "<<arr[i].sf.cr<<endl;
}
}
else if(choice==2){
    int x=findstore(arr,size,id);
    cout<<"store id : "<<arr[x].sID<<endl;
    cout<<"month : "<<arr[x].sf.month<<endl;
    cout<<"the predicted sales for next month : "<<arr[x].sf.predictedsales<<endl;
    cout<<"the confidence rate : "<<arr[x].sf.cr<<endl;
}
else if(choice==3){
    forecastgraph(arr,size);
}
}
//function to print bar grapg of cluster sales
void graphbycluster(cluster&c1,cluster&c2,cluster&c3,int idx[]){
    int arr[3]={0,0,0};
    
    for(int i=0;i<idx[0];i++){
        arr[0]+=c1.subclusterlist[0].storelist[i].sa.profit;
    }
    for(int i=0;i<idx[1];i++){
        arr[0]+=c1.subclusterlist[1].storelist[i].sa.profit;
    }
    for(int i=0;i<idx[1];i++){
        arr[0]+=c1.subclusterlist[2].storelist[i].sa.profit;
    }

    for(int i=0;i<idx[3];i++){
        arr[1]+=c2.subclusterlist[0].storelist[i].sa.profit;
    }
    for(int i=0;i<idx[4];i++){
        arr[1]+=c2.subclusterlist[1].storelist[i].sa.profit;
    }
    for(int i=0;i<idx[5];i++){
        arr[1]+=c2.subclusterlist[2].storelist[i].sa.profit;
    }

    for(int i=0;i<idx[6];i++){
        arr[2]+=c3.subclusterlist[0].storelist[i].sa.profit;
    }
    for(int i=0;i<idx[7];i++){
        arr[2]+=c3.subclusterlist[1].storelist[i].sa.profit;
    }
    for(int i=0;i<idx[8];i++){
        arr[2]+=c3.subclusterlist[2].storelist[i].sa.profit;
    }
    cout<<"each start represents one lac"<<endl;
    for(int i=0;i<3;i++){
        cout<<"cluster "<<i+1<<endl;
        while(arr[i]>=100000){
            cout<<"*";
            arr[i]-=100000;
        }
        cout<<endl;
    }
}
//function to monitor change in subcenters
bool checkchange(double newarr[],double oldarr[],int size){
double sum=0;
double a;
static int num=0;
num++;

cout<<endl;
for(int i=0;i<size;i++){
    sum+=pow(newarr[i]-oldarr[i],2);
}
a=sqrt(sum);

if(a<1 && num>1) return false;
return true;
}
//function to monitor change in centers
bool checkcenter(double newarr[],double oldarr[],int size){
    double sumlat=0;
    double sumlong=0;
    static int num=0;
    double a,b;
    num++;
    
    
    for(int i=0;i<size;i++){
        if(i%2==0)
        sumlong+=pow(newarr[i]-oldarr[i],2);
        else
        sumlat+=pow(newarr[i]-oldarr[i],2);
    }
    
    sumlong=sqrt(sumlong);
    sumlat=sqrt(sumlat);
    a=sumlong+sumlat;
    b=sqrt(sumlong);
    cout<<"iteration "<<num<<endl;
    cout<<"value : "<<a<<endl;
if(a<0.1 && num>1) return false;
return true;
}
//function for clustering
void clustering(store*arr,int size,cluster&c1,cluster&c2,cluster&c3,int choice){
    
    strcpy(c1.name,"cluster1");
    strcpy(c1.cID,"c001");
    strcpy(c2.name,"cluster2");
    strcpy(c2.cID,"c002");
    strcpy(c3.name,"cluster3");
    strcpy(c3.cID,"c003");
    strcpy(c1.subclusterlist[0].name,"c1sub1");
    strcpy(c1.subclusterlist[1].name,"c1sub2");
    strcpy(c1.subclusterlist[2].name,"c1sub3");
    strcpy(c2.subclusterlist[0].name,"c2sub1");
    strcpy(c2.subclusterlist[1].name,"c2sub2");
    strcpy(c2.subclusterlist[2].name,"c2sub3");
    strcpy(c3.subclusterlist[0].name,"c3sub1");
    strcpy(c3.subclusterlist[1].name,"c3sub2");
    strcpy(c3.subclusterlist[2].name,"c3sub3");

    strcpy(c1.subclusterlist[0].ID,"c1s1");
    strcpy(c1.subclusterlist[1].ID,"c1s2");
    strcpy(c1.subclusterlist[2].ID,"c1s3");
    strcpy(c2.subclusterlist[0].ID,"c2s1");
    strcpy(c2.subclusterlist[1].ID,"c2s2");
    strcpy(c2.subclusterlist[2].ID,"c2s3");
    strcpy(c3.subclusterlist[0].ID,"c3s1");
    strcpy(c3.subclusterlist[1].ID,"c3s2");
    strcpy(c3.subclusterlist[2].ID,"c3s3");
    double diff[3];
    double subc1[3];
    double subc2[3];
    double subc3[3];
    int idx[9]={0};
   double newsubcenter[9]={0,0,0,0,0,0,0,0,0};
   double oldsubcenter[9];
   for(int i=0;i<9;i++){
    oldsubcenter[i]=arr[i].sa.profit;
   }
   double sum[9]={0,0,0,0,0,0,0,0,0};
   double sumlatlong[6]={0,0,0,0,0,0};
   double oldlatlong[6]={0,0,0,0,0,0};

    c1.center.lat=arr[0].location.glat;
    c2.center.lat=arr[1].location.glat;
    c3.center.lat=arr[2].location.glat;
    c1.center.lon=arr[0].location.glong;
    c2.center.lon=arr[1].location.glong;
    c3.center.lon=arr[2].location.glong;
    
    for(int i=0;i<3;i++){
        c1.subclusterlist[i].subcenter.profit=arr[i].sa.profit;
        c2.subclusterlist[i].subcenter.profit=arr[i].sa.profit;
        c3.subclusterlist[i].subcenter.profit=arr[i].sa.profit;
    }
    
       int loop=0;
       bool ccenter=1,cchange=1;
    while(ccenter|| cchange){
        
        for(int i=0;i<9;i++){
            idx[i]=0;
            sum[i]=0;
        }
        for(int i=0;i<6;i++){
            sumlatlong[i]=0;
        }
    for(int i=0;i<100;i++){
        diff[0]=sqrt(pow(arr[i].location.glat-c1.center.lat,2)+pow(arr[i].location.glong-c1.center.lon,2));
        diff[1]=sqrt(pow(arr[i].location.glat-c2.center.lat,2)+pow(arr[i].location.glong-c2.center.lon,2));
        diff[2]=sqrt(pow(arr[i].location.glat-c3.center.lat,2)+pow(arr[i].location.glong-c3.center.lon,2));
    
        if(diff[0]<=diff[1] && diff[0]<=diff[2]){
            
                subc1[0]=sqrt(pow(arr[i].sa.profit-c1.subclusterlist[0].subcenter.profit,2));
                subc1[1]=sqrt(pow(arr[i].sa.profit-c1.subclusterlist[1].subcenter.profit,2));
                subc1[2]=sqrt(pow(arr[i].sa.profit-c1.subclusterlist[2].subcenter.profit,2));

                if(subc1[0]<=subc1[1] && subc1[0]<=subc1[2]){
                    c1.subclusterlist[0].storelist[idx[0]]=arr[i];
                    idx[0]++;
                    sum[0]+=arr[i].sa.profit;
                    sumlatlong[0]+=arr[i].location.glat;
                    sumlatlong[1]+=arr[i].location.glong;
                }
                else if(subc1[1]<=subc1[2] && subc1[1]<=subc1[0]){
                    c1.subclusterlist[1].storelist[idx[1]]=arr[i];
                    idx[1]++;
                    sum[1]+=arr[i].sa.profit;
                    sumlatlong[0]+=arr[i].location.glat;
                    sumlatlong[1]+=arr[i].location.glong;
                }
                else if(subc1[2]<=subc1[0] && subc1[2]<=subc1[1]){
                    c1.subclusterlist[2].storelist[idx[2]]=arr[i];
                    idx[2]++;
                    sum[2]+=arr[i].sa.profit;
                    sumlatlong[0]+=arr[i].location.glat;
                    sumlatlong[1]+=arr[i].location.glong;
                }
            
        }
        else if(diff[1]<=diff[0] && diff[1]<=diff[2]){
            
                subc2[0]=sqrt(pow(arr[i].sa.profit-c2.subclusterlist[0].subcenter.profit,2));
                subc2[1]=sqrt(pow(arr[i].sa.profit-c2.subclusterlist[1].subcenter.profit,2));
                subc2[2]=sqrt(pow(arr[i].sa.profit-c2.subclusterlist[2].subcenter.profit,2));

                if(subc2[0]<=subc2[1] && subc2[0]<=subc2[2]){
                    c2.subclusterlist[0].storelist[idx[3]]=arr[i];
                    idx[3]++;
                    sum[3]+=arr[i].sa.profit;
                    sumlatlong[2]+=arr[i].location.glat;
                    sumlatlong[3]+=arr[i].location.glong;
                }
                else if(subc2[1]<=subc2[2] && subc2[1]<=subc2[0]){
                    c2.subclusterlist[1].storelist[idx[4]]=arr[i];
                    idx[4]++;
                    sum[4]+=arr[i].sa.profit;
                    sumlatlong[2]+=arr[i].location.glat;
                    sumlatlong[3]+=arr[i].location.glong;
                }
                else if(subc2[2]<=subc2[0] && subc2[2]<=subc2[1]){
                    c2.subclusterlist[2].storelist[idx[5]]=arr[i];
                    idx[5]++;
                    sum[5]+=arr[i].sa.profit;
                    sumlatlong[2]+=arr[i].location.glat;
                    sumlatlong[3]+=arr[i].location.glong;
                }
            
        }
        else if(diff[2]<=diff[0] && diff[2]<=diff[1]){
           
                subc3[0]=sqrt(pow(arr[i].sa.profit-c3.subclusterlist[0].subcenter.profit,2));
                subc3[1]=sqrt(pow(arr[i].sa.profit-c3.subclusterlist[1].subcenter.profit,2));
                subc3[2]=sqrt(pow(arr[i].sa.profit-c3.subclusterlist[2].subcenter.profit,2));

                if(subc3[0]<=subc3[1] && subc3[0]<=subc3[2]){
                    c3.subclusterlist[0].storelist[idx[6]]=arr[i];
                    idx[6]++;
                    sum[6]+=arr[i].sa.profit;
                    sumlatlong[4]+=arr[i].location.glat;
                    sumlatlong[5]+=arr[i].location.glong;
                }
                else if(subc3[1]<=subc3[2] && subc3[1]<=subc3[0]){
                    c3.subclusterlist[1].storelist[idx[7]]=arr[i];
                    idx[7]++;
                    sum[7]+=arr[i].sa.profit;
                    sumlatlong[4]+=arr[i].location.glat;
                    sumlatlong[5]+=arr[i].location.glong;
                }
                else if(subc3[2]<=subc3[0] && subc3[2]<=subc3[1]){
                    c3.subclusterlist[2].storelist[idx[8]]=arr[i];
                    idx[8]++;
                    sum[8]+=arr[i].sa.profit;
                    sumlatlong[4]+=arr[i].location.glat;
                    sumlatlong[5]+=arr[i].location.glong;
                }
        }
        
    }
    
    for(int i=0;i<9;i++){
        if(idx[i]>0)
        newsubcenter[i]=sum[i]/idx[i];
        else
        newsubcenter[i]=sum[i];

    }
    int a=0;
    for(int i=0;i<3;i++){
        oldsubcenter[a]=c1.subclusterlist[i].subcenter.profit;
        c1.subclusterlist[i].subcenter.profit=newsubcenter[a];
        a++;
        
    }
    for(int i=0;i<3;i++){
        oldsubcenter[a]=c2.subclusterlist[i].subcenter.profit;
        c2.subclusterlist[i].subcenter.profit=newsubcenter[a];
        a++;
    }
    for(int i=0;i<3;i++){
        oldsubcenter[a]=c3.subclusterlist[i].subcenter.profit;
        c3.subclusterlist[i].subcenter.profit=newsubcenter[a];
        a++;
    }

    for(int i=0;i<6;i++){
        if(i<2)
        sumlatlong[i]=sumlatlong[i]/(idx[0]+idx[1]+idx[2]);
    else if(i<4)
        sumlatlong[i]=sumlatlong[i]/(idx[3]+idx[4]+idx[5]);
    else if(i<6)
        sumlatlong[i]=sumlatlong[i]/(idx[6]+idx[7]+idx[8]);
    }
        oldlatlong[0]=c1.center.lat;
        oldlatlong[1]=c1.center.lon;
        oldlatlong[2]=c2.center.lat;
        oldlatlong[3]=c2.center.lon;
        oldlatlong[4]=c3.center.lat;
        oldlatlong[5]=c3.center.lon;
        c1.center.lat=sumlatlong[0];
        c1.center.lon=sumlatlong[1];
        c2.center.lat=sumlatlong[2];
        c2.center.lon=sumlatlong[3];
        c3.center.lat=sumlatlong[4];
        c3.center.lon=sumlatlong[5];

    ccenter=checkcenter(sumlatlong,oldlatlong,6);
    cchange=checkchange(newsubcenter, oldsubcenter, 9);
}
    
if(choice==1){
    graphbycluster(c1,c2,c3,idx);
    return;
}
    cout<<"clustering details : "<<endl;
    cout<<"cluster 1 : "<<endl;
    cout<<"name : "<<c1.name<<endl;
    cout<<"id : "<<c1.cID<<endl;
    cout<<"center : "<<c1.center.lat<<" , "<<c1.center.lon<<endl;
    cout<<"subclusters"<<endl;
    for(int i=0;i<3;i++){
        cout<<"subcluster "<<i+1<<endl;
        cout<<"name : "<<c1.subclusterlist[i].name<<endl;
        cout<<"id : "<<c1.subclusterlist[i].ID<<endl;
        cout<<"subcenters : "<<c1.subclusterlist[i].subcenter.profit<<endl;
        cout<<"store list"<<endl;
        for(int j=0;;j++){
            if(i==0 && j>=idx[0]-1) break;
            if(i==1 && j>=idx[1]-1) break;
            if(i==2 && j>=idx[2]-1) break;
            cout<<"store id : "<<c1.subclusterlist[i].storelist[j].sID<<endl;
            cout<<"store location : "<<c1.subclusterlist[i].storelist[j].location.glat<<" , "<<c1.subclusterlist[i].storelist[j].location.glong<<endl;
            cout<<"store profit : "<<c1.subclusterlist[i].storelist[j].sa.profit<<endl;
            
        }
    }
    cout<<"cluster 2 : "<<endl;
    cout<<"name : "<<c2.name<<endl;
    cout<<"id : "<<c2.cID<<endl;
    cout<<"center : "<<c2.center.lat<<" , "<<c2.center.lon<<endl;
    cout<<"subclusters"<<endl;
    for(int i=0;i<3;i++){
        cout<<"subcluster "<<i+1<<endl;
        cout<<"name : "<<c2.subclusterlist[i].name<<endl;
        cout<<"id : "<<c2.subclusterlist[i].ID<<endl;
        cout<<"subcenters : "<<c2.subclusterlist[i].subcenter.profit<<endl;
        cout<<"store list"<<endl;
        for(int j=0;;j++){
            if(i==0 && j>=idx[3]-1) break;
            if(i==1 && j>=idx[4]-1) break;
            if(i==2 && j>=idx[5]-1) break;
            cout<<"store id : "<<c2.subclusterlist[i].storelist[j].sID<<endl;
            cout<<"store location : "<<c2.subclusterlist[i].storelist[j].location.glat<<" , "<<c2.subclusterlist[i].storelist[j].location.glong<<endl;
            cout<<"store profit : "<<c2.subclusterlist[i].storelist[j].sa.profit<<endl;
            
        }
    }
    cout<<"cluster 3 : "<<endl;
    cout<<"name : "<<c3.name<<endl;
    cout<<"id : "<<c3.cID<<endl;
    cout<<"center : "<<c3.center.lat<<" , "<<c3.center.lon<<endl;
    cout<<"subclusters"<<endl;
    for(int i=0;i<3;i++){
        cout<<"subcluster "<<i+1<<endl;
        cout<<"name : "<<c2.subclusterlist[i].name<<endl;
        cout<<"id : "<<c2.subclusterlist[i].ID<<endl;
        cout<<"subcenters : "<<c3.subclusterlist[i].subcenter.profit<<endl;
        cout<<"store list"<<endl;
        for(int j=0;;j++){
            if(i==0 && j>=idx[6]-1) break;
            if(i==1 && j>=idx[7]-1) break;
            if(i==2 && j>=idx[8]-1) break;
            cout<<"store id : "<<c3.subclusterlist[i].storelist[j].sID<<endl;
            cout<<"store location : "<<c3.subclusterlist[i].storelist[j].location.glat<<" , "<<c3.subclusterlist[i].storelist[j].location.glong<<endl;
            cout<<"store profit : "<<c3.subclusterlist[i].storelist[j].sa.profit<<endl;
            
        }
     }
}
//function to plot graph by sales
void plotgraphs(store*arr,int size,int id){
    int i=findstore(arr,size,id);
    int sale[12];
    for(int j=0;j<12;j++){
        sale[j]=arr[i].sa.monthlysales[j];
    }
    cout<<"each star represents 10000 sale : "<<endl;
    for(int j=0;j<12;j++){
    while(sale[j]>=10000){
        cout<<"*";
        sale[j]-=10000;
    }
    cout<<endl;
}
}
//function to print bar graph according to profit

void graphbyprofit(store*arr,int size){
    int sale[100];
    for(int i=0;i<100;i++){
        sale[i]=arr[i].sa.profit;
    }
    cout<<"each star represents 10000 sale : "<<endl;
    for(int i=0;i<100;i++){
        cout<<"store id is : "<<arr[i].sID<<endl;
        if(sale[i]<1000) cout<<"profit too low";
        while(sale[i]>=10000){
            cout<<"*";
            sale[i]-=10000;
        }
        cout<<endl;
    }
}


int main(){

product arr[35];
store num[100];
salesdata* record=new salesdata[20000];
readdata(num,100,arr,35,record,20000);
storeanalytics(record,20000,num,100);
cluster c1,c2,c3;
report sales,profit,performance;
int loop=-1,id;
while(loop!=0){
    cout<<"\n0. to exit\n1. sort by sales\n2. sort by profit\n3. by overall performance\n4. forecast report\n5. clustering results\n6. forecast by store\n7. generate store analytics\n8. plot store graph by sale\n9. graphs by profit\n10. cluster wise profit distribution\n11. graph forecast trends\n12. generate data\n";
    cin>>loop;
    while(loop<0 || loop>12){
        cout<<"invalid entry enter again : ";
        cin>>loop;
    }
    if(loop==1)
        rankingsales(num,100,sales);
    else if(loop==2)
        rankingprofit(num,100,profit);
    else if(loop==3)
        rankingperformance(num,100,performance);
    else if(loop==4)
        forecastreport(num,100,0,1);
    else if(loop==5)
        clustering(num,100,c1,c2,c3,0);
    else if(loop==6){
        cout<<"enter store id to search : ";
        cin>>id;
        forecastreport(num,100,id,2);
    }
    else if(loop==7){
        cout<<"enter store id to search : ";
        cin>>id;
        storeanalytics(record,20000,num,100,id,1);

    }
    else if(loop==8){
        cout<<"enter store id to search : ";
        cin>>id;
        plotgraphs(num,100,id);
    }
    else if(loop==9){
        graphbyprofit(num,100);
    }
    else if(loop==10){
        clustering(num,100,c1,c2,c3,1);
    }
    else if(loop==11){
        forecastreport(num,100,id,3);
    }
    else if(loop==12){
    	cout<<"initializing the data"<<endl;
            initialize(num,100,arr,35,record,20000);
            cout<<"writing..."<<endl;
            writedata(num,100,arr,35,record,20000);
            cout<<"returning...."<<endl;
            readdata(num,100,arr,35,record,20000);
	}
}

delete[]record;

}

