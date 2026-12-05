#include<stdio.h>
#include<string.h>

struct Customer
{
   int id, initialReading;
   char name[50], address[100], meter[20];
};
struct Bill
{
     int customerId, month, year, previous, current, units, paid;
    float energy, demand, rent, vat, total;
};

int findCustomer(int id, struct Customer *c)
{
    FILE *fp;

    fp = fopen("customerData", "r");
    if (fp == NULL){
        printf("File could not be opened.\n");
        return 0;
    }

    while (fscanf(fp, "%d %d %s %s %s", &c->id, &c->initialReading, c->name, c->address, c->meter) == 5){
        if (c->id == id){
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void registerCustomer()
{
    struct Customer c;
    FILE *fp;
    int id;

    printf("\n--- Register Customer ---\n");

    printf("Customer ID: ");
    scanf("%d", &id);

    if (findCustomer(id, &c) == 1){
        printf("ID already exists.\n");
        return;
    }

    c.id = id;

    printf("Name: ");
    scanf("%s", c.name);

    printf("Address: ");
    scanf("%s", c.address);

    printf("Meter Number: ");
    scanf("%s", c.meter);

    printf("Initial Meter Reading: ");
    scanf("%d", &c.initialReading);

    fp = fopen("customerData", "a");

    if (fp == NULL){
        printf("File could not be opened.\n");
        return;
    }

    fprintf(fp, "%d %d \n%s\n%s\n%s\n", c.id, c.initialReading, c.name, c.address, c.meter);

    fclose(fp);

    printf("Customer registration is successful.\n");
}

float calculateEnergy (int units)
{
    int limits[6] = {75, 200, 300, 400, 600, 999999};
    float rates[6] = {5.26, 8.50, 9.10, 9.62, 15.01, 17.35};
    float amount = 0;
    int previousLimit = 50;
    int slabUnits;

    if (units <= 50){
        return units * 4.63;
    }
    
    amount = 50 * 4.63;
    
    for (int i=0; i<6; i++){
        if (units > previousLimit){
            if (units <= limits[i]){
                slabUnits = units - previousLimit;
            }
            else {
                slabUnits = limits[i] - previousLimit;
            }
            amount = amount + slabUnits * rates[i];
        }
        previousLimit = limits[i];
    }
    return amount;
}

void printBill (struct Customer c, struct Bill b)
{
    printf("\n====== ELECTRICITY BILL ======\n");
    printf("Customer ID: %d\n", c.id);
    printf("Address: %s\n", c.address);
    printf("Meter Number: %s\n", c.meter);
    printf("Month/Year: %d/%d\n", b.month, b.year);
    printf("Previous Reading: %d\n", b.previous);
    printf("Current Reading: %d\n", b.current);
    printf("Units Used: %d\n", b.units);
    printf("Energy Charge: Tk %.2f\n", b.energy);
    printf("Demand Charge: Tk %.2f\n", b.demand);
    printf("Meter Rent: Tk %.2f\n", b.rent);
    printf("VAT: Tk %.2f\n", b.vat);
    printf("Total Bill: Tk %.2f\n", b.total);

    if (b.paid == 1){
        printf("Payment Status: PAID\n");
    }
    else {
        printf("Payment Status: UNPAID\n");
    }
    printf("========================");
}

void generateBill()
{
    struct Customer c;
    struct Bill b;
    FILE *fp;
    int id, previous;

    printf("\n--- Calculate Electricity Bill ---\n");
    printf("Customer ID: ");
    scanf("%d", &id);

    if (findCustomer(id, &c) == 0){
        printf("Customer not found.\n");
        return;
    }

    previous = c.initialReading;

    fp = fopen("billData", "r");

    if (fp != NULL){
        while (fscanf(fp, "%d %d %d %d %d %d %f %f %f %f %f %d", &b.customerId, &b.month, &b.year, &b.previous, &b.current, &b.units, &b.energy, &b.demand, &b.rent, &b.vat, &b.total, &b.paid) == 12){
            if (b.customerId == id){
                previous = b.current;
            }
        }
        fclose(fp);
    }

    b.customerId = id;
    b.previous = previous;

    printf("Billing Month (1-12): ");
    scanf("%d", &b.month);

    printf("Billing Year: ");
    scanf("%d", &b.year);

    printf("Previous Reading: %d\n", b.previous);
    printf("Current Reading: ");
    scanf("%d", &b.current);

    if (b.current < b.previous){
        printf("Current reading cannot be lower than previous reading.\n");
        return;
    }

    b.units = b.current - b.previous;
    b.energy = calculateEnergy(b.units);
    b.demand = 84.00;
    b.rent = 40.00;
    b.vat = (b.energy + b.demand + b.rent) * 0.05;
    b.total = b.energy + b.demand + b.rent + b.vat;
    b.paid = 0;

    fp = fopen("billData", "a");

    if (fp == NULL){
        printf("File coould not be opened.\n");
        return;
    }

    fprintf(fp, "%d %d %d %d %d %d %.2f %.2f %.2f %.2f %.2f %d\n", b.customerId, b.month, b.year, b.previous, b.current, b.units, b.energy, b.demand, b.rent, b.vat, b.total, b.paid);

    fclose(fp);

    printBill(c, b);
}

void searchHistory()
{
    struct Customer c;
    struct Bill b;
    FILE *fp;
    int id, found = 0;

    printf("\n--- Billing History ---\n");
    printf("Customer ID: ");
    scanf("%d", &id);

    if (findCustomer(id, &c) == 0){
        printf("Customer not found.\n");
        return;
    }

    fp = fopen("billData", "r");

    if (fp == NULL){
        printf("No billing history found.\n");
        return;
    }

    printf("\nMonth/Year    Units   Total   Status\n");

     while (fscanf(fp, "%d %d %d %d %d %d %f %f %f %f %f %d",
                  &b.customerId, &b.month, &b.year,
                  &b.previous, &b.current, &b.units,
                  &b.energy, &b.demand, &b.rent,
                  &b.vat, &b.total, &b.paid) == 12)
    {
        if (b.customerId == id)
        {
            found = 1;

            printf("%d/%d          %d          %.2f      ",
                   b.month, b.year, b.units, b.total);

            if (b.paid == 1){
                printf("PAID\n");
            }
            else{
                printf("UNPAID\n");
            }
        }
    }

    fclose(fp);

    if (found == 0){
        printf("No bills found for this customer.\n");
    }
}

void displayUnpaid()
{
    struct Bill b;
    struct Customer c;
    FILE *fp;
    int found = 0;
    float totalDue = 0;

    printf("\n--- Unpaid Bills ---\n");

    fp = fopen("billData", "r");

    if (fp == NULL)
    {
        printf("No bills found.\n");
        return;
    }

    while (fscanf(fp, "%d %d %d %d %d %d %f %f %f %f %f %d",
                  &b.customerId, &b.month, &b.year,
                  &b.previous, &b.current, &b.units,
                  &b.energy, &b.demand, &b.rent,
                  &b.vat, &b.total, &b.paid) == 12){
        if (b.paid == 0){
            found = 1;

            if (findCustomer(b.customerId, &c) == 1){
                printf("ID: %d  Name: %s  Month: %d/%d  Total: Tk %.2f\n",
                       c.id, c.name, b.month, b.year, b.total);
            }

            totalDue = totalDue + b.total;
        }
    }

    fclose(fp);

    if (found == 0){
        printf("There are no unpaid bills.\n");
    }
    else {
        printf("Total Due: Tk %.2f\n", totalDue);
    }
}

void updatePayment()
{
    struct Bill b;
    FILE *fp, *newFp;
    int id, month, year, found = 0;

    printf("\n--- Update Payment Status ---\n");
    printf("Customer ID: ");
    scanf("%d", &id);

    printf("Month: ");
    scanf("%d", &month);

    printf("Year: ");
    scanf("%d", &year);

    fp = fopen("billData", "r");

     if (fp == NULL){
        printf("No bills found.\n");
        return;
    }

    newFp = fopen("newBill", "w");

    if (newFp == NULL){
        printf("File could not be opened.\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %d %d %d %d %d %f %f %f %f %f %d",
                  &b.customerId, &b.month, &b.year,
                  &b.previous, &b.current, &b.units,
                  &b.energy, &b.demand, &b.rent,
                  &b.vat, &b.total, &b.paid) == 12){
        if (b.customerId == id && b.month == month && b.year == year){
            found = 1;

            printf("Total Bill: Tk %.2f\n", b.total);
            printf("Enter 1 for Paid or 0 for Unpaid: ");
            scanf("%d", &b.paid);
        }
         fprintf(newFp, "%d %d %d %d %d %d %.2f %.2f %.2f %.2f %.2f %d\n", b.customerId, b.month, b.year, b.previous, b.current, b.units, b.energy, b.demand, b.rent, b.vat, b.total, b.paid);
    }

    fclose(fp);
    fclose(newFp);

    if (found == 1){
        remove("billData");
        rename("newBill", "billData");
        printf("Payment status updated.\n");
    }
    else{
        remove("newBill");
        printf("Bill not found.\n");
    }
}

int main()
{
    int choice;

    do{
        printf("\n===== ELECTRICITY BILL MANAGEMENT =====\n");
        printf("1. Register Customer\n");
        printf("2. Calculate Electricity Bill\n");
        printf("3. Search Billing History\n");
        printf("4. Display Unpaid Bills\n");
        printf("5. Update Payment Status\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        
        if(scanf("%d", &choice) != 1){
            while (getchar() != '\n');
            choice = -1;
        }

        switch (choice){
            case 1:
                registerCustomer();
                break;

            case 2:
                generateBill();
                break;

            case 3:
                searchHistory();
                break;

            case 4:
                displayUnpaid();
                break;

            case 5:
                updatePayment();
                break;

            case 0:
                printf("END!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    }while (choice != 0);

    return 0;
}
