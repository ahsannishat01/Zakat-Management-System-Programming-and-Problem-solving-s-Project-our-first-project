/* ================================================================
   ZAKAT MANAGEMENT SYSTEM - Lab Final Project
   Two Parts: Admin + Donor | Basic C Syntax
   ================================================================ */
#include <stdio.h>
#include <string.h>

#define MAX 50
#define NISAB 230000.0
#define RATE  0.025

struct Donor {
    int    id;
    char   name[40];
    double wealth;
    double zakat;
    int    paid;
};

struct Donor list[MAX];
int    count  = 0;
char   PASS[] = "admin123";

/* ---------- helpers ---------- */
void line(){ printf("--------------------------------------------------\n"); }

int findDonor(int id){
    int i;
    for(i=0;i<count;i++) if(list[i].id==id) return i;
    return -1;
}

/* ---------- DONOR FUNCTIONS ---------- */
void calcZakat(){
    double w;
    printf("\nEnter your total wealth (BDT): ");
    scanf("%lf",&w);
    if(w >= NISAB){
        printf("Zakat Due (2.5%%): BDT %.2f\n", w*RATE);
        printf("Nisab threshold : BDT %.2f\n", NISAB);
    } else {
        printf("Wealth below Nisab (BDT %.2f). No Zakat required.\n", NISAB);
    }
}

void registerAndPay(){
    if(count>=MAX){ printf("System full.\n"); return; }
    struct Donor d;
    d.id   = count+1;
    d.paid = 0;
    printf("\nYour Name   : "); scanf(" %[^\n]", d.name);
    printf("Your Wealth : BDT "); scanf("%lf",&d.wealth);
    if(d.wealth < NISAB){
        printf("Wealth below Nisab. Zakat not required.\n");
        return;
    }
    d.zakat = d.wealth * RATE;
    printf("Zakat Due: BDT %.2f\n", d.zakat);
    printf("Confirm payment? (1=Yes 0=No): ");
    int c; scanf("%d",&c);
    if(c==1){
        d.paid = 1;
        list[count++] = d;
        printf("\n*** ZAKAT RECEIPT ***\n");
        line();
        printf("Receipt No : %d\n", d.id);
        printf("Name       : %s\n", d.name);
        printf("Wealth     : BDT %.2f\n", d.wealth);
        printf("Zakat Paid : BDT %.2f\n", d.zakat);
        printf("Status     : PAID\n");
        line();
        printf("JazakAllah Khair! Your Zakat is accepted.\n");
    } else {
        printf("Payment cancelled.\n");
    }
}

void checkStatus(){
    int id;
    printf("\nEnter your Receipt/Donor ID: ");
    scanf("%d",&id);
    int i = findDonor(id);
    if(i==-1){ printf("ID not found.\n"); return; }
    line();
    printf("Name   : %s\n", list[i].name);
    printf("Wealth : BDT %.2f\n", list[i].wealth);
    printf("Zakat  : BDT %.2f\n", list[i].zakat);
    printf("Status : %s\n", list[i].paid ? "PAID" : "PENDING");
    line();
}

void printReceipt(){
    int id;
    printf("\nEnter Donor ID for receipt: ");
    scanf("%d",&id);
    int i = findDonor(id);
    if(i==-1){ printf("ID not found.\n"); return; }
    if(!list[i].paid){ printf("Zakat not paid yet.\n"); return; }
    printf("\n========= OFFICIAL ZAKAT RECEIPT =========\n");
    printf("  Receipt No  : ZKT-%04d\n", list[i].id);
    printf("  Donor Name  : %s\n", list[i].name);
    printf("  Total Wealth: BDT %.2f\n", list[i].wealth);
    printf("  Zakat (2.5%%): BDT %.2f\n", list[i].zakat);
    printf("  Status      : PAID\n");
    printf("  Nisab Ref   : BDT %.2f\n", NISAB);
    printf("==========================================\n");
    printf("   JazakAllah Khair for paying Zakat!\n");
    printf("==========================================\n");
}

/* ---------- ADMIN FUNCTIONS ---------- */
void viewAll(){
    if(count==0){ printf("No records found.\n"); return; }
    line();
    printf("%-4s %-20s %-12s %-12s %-8s\n","ID","Name","Wealth","Zakat","Status");
    line();
    int i;
    for(i=0;i<count;i++){
        printf("%-4d %-20s %-12.2f %-12.2f %-8s\n",
            list[i].id, list[i].name,
            list[i].wealth, list[i].zakat,
            list[i].paid?"Paid":"Pending");
    }
    line();
}

void addDonorAdmin(){
    if(count>=MAX){ printf("List full.\n"); return; }
    struct Donor d; d.paid=0;
    d.id = count+1;
    printf("Donor Name  : "); scanf(" %[^\n]",d.name);
    printf("Wealth (BDT): "); scanf("%lf",&d.wealth);
    if(d.wealth < NISAB){ printf("Below Nisab.\n"); return; }
    d.zakat = d.wealth * RATE;
    printf("Mark as paid? (1=Yes 0=No): ");
    int c; scanf("%d",&c);
    d.paid = (c==1);
    list[count++] = d;
    printf("Donor added! ID = %d\n", d.id);
}

void summary(){
    double total=0, paid=0;
    int i, np=0, pp=0;
    for(i=0;i<count;i++){
        total += list[i].zakat;
        if(list[i].paid){ paid+=list[i].zakat; pp++; }
        else np++;
    }
    line();
    printf("Total Donors     : %d\n", count);
    printf("Paid             : %d\n", pp);
    printf("Pending          : %d\n", np);
    printf("Total Zakat Due  : BDT %.2f\n", total);
    printf("Total Collected  : BDT %.2f\n", paid);
    printf("Still Pending    : BDT %.2f\n", total-paid);
    line();
}

void markPaid(){
    int id;
    printf("Enter Donor ID to mark paid: ");
    scanf("%d",&id);
    int i = findDonor(id);
    if(i==-1){ printf("Not found.\n"); return; }
    list[i].paid = 1;
    printf("Donor %s marked as PAID.\n", list[i].name);
}

/* ---------- MENUS ---------- */
void donorMenu(){
    int ch;
    do {
        printf("\n===== DONOR MENU =====\n");
        printf("1. Calculate Zakat\n");
        printf("2. Pay Zakat & Register\n");
        printf("3. Check My Status\n");
        printf("4. Print Receipt\n");
        printf("0. Back\n");
        printf("Choice: "); scanf("%d",&ch);
        if(ch==1) calcZakat();
        else if(ch==2) registerAndPay();
        else if(ch==3) checkStatus();
        else if(ch==4) printReceipt();
    } while(ch!=0);
}

void adminMenu(){
    char pass[20];
    printf("Admin Password: "); scanf("%s",pass);
    if(strcmp(pass,PASS)!=0){ printf("Wrong password!\n"); return; }
    int ch;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. View All Donors\n");
        printf("2. Add Donor\n");
        printf("3. Mark Donor as Paid\n");
        printf("4. Summary Report\n");
        printf("0. Back\n");
        printf("Choice: "); scanf("%d",&ch);
        if(ch==1) viewAll();
        else if(ch==2) addDonorAdmin();
        else if(ch==3) markPaid();
        else if(ch==4) summary();
    } while(ch!=0);
}

int main(){
    int ch;
    printf("************************************\n");
    printf("*    ZAKAT MANAGEMENT SYSTEM       *\n");
    printf("************************************\n");
    do {
        printf("\n1. Donor Portal\n");
        printf("2. Admin Portal\n");
        printf("0. Exit\n");
        printf("Select: "); scanf("%d",&ch);
        if(ch==1) donorMenu();
        else if(ch==2) adminMenu();
    } while(ch!=0);
    printf("Assalamu Alaikum! Goodbye.\n");
    return 0;
}
