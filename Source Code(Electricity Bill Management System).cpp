#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_CONSUMERS = 100;
const int MONTHS = 12;

float slabLimits[5] = {50, 100, 200, 300, 99999};
float slabRates[5] = {1.45, 2.60, 3.50, 5.00, 7.50};

struct Consumer
{
    int id;
    string name;
    string address;

    int unitsConsumed[MONTHS] = {0};
    float billAmount[MONTHS] = {0};

    string paymentStatus[MONTHS];
};

Consumer consumers[MAX_CONSUMERS];
int countConsumers = 0;

void addConsumer()
{
    if (countConsumers >= MAX_CONSUMERS)
    {
        cout << "Consumer limit reached!\n";
        return;
    }

    Consumer c;

    cout << "Enter Consumer ID: ";
    cin >> c.id;

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, c.name);

    cout << "Enter Address: ";
    getline(cin, c.address);

    for (int i = 0; i < MONTHS; i++)
    {
        c.paymentStatus[i] = "UNPAID";
    }

    consumers[countConsumers++] = c;

    cout << "Consumer added successfully!\n";
}

float calculateBill(int units)
{
    float bill = 0;
    int remaining = units;

    int previousLimit = 0;

    for (int i = 0; i < 5; i++)
    {
        if (remaining <= 0)
            break;

        int slabUnits;

        if (i == 0)
            slabUnits = min(remaining, (int)slabLimits[i]);
        else
            slabUnits = min(remaining,
                            (int)(slabLimits[i] - slabLimits[i - 1]));

        bill += slabUnits * slabRates[i];
        remaining -= slabUnits;
    }

    bill += 50;

    bill += bill * 0.05;

    return bill;
}

int searchConsumer(int id)
{
    for (int i = 0; i < countConsumers; i++)
    {
        if (consumers[i].id == id)
            return i;
    }

    return -1;
}

void enterUsage()
{
    int id, month, units;

    cout << "Enter Consumer ID: ";
    cin >> id;

    int index = searchConsumer(id);

    if (index == -1)
    {
        cout << "Consumer not found!\n";
        return;
    }

    cout << "Enter Month (1-12): ";
    cin >> month;

    cout << "Enter Units Consumed: ";
    cin >> units;

    consumers[index].unitsConsumed[month - 1] = units;

    consumers[index].billAmount[month - 1] =
        calculateBill(units);

    cout << "Bill Calculated Successfully!\n";
}

void generateReceipt()
{
    int id, month;

    cout << "Enter Consumer ID: ";
    cin >> id;

    int index = searchConsumer(id);

    if (index == -1)
    {
        cout << "Consumer not found!\n";
        return;
    }

    cout << "Enter Month (1-12): ";
    cin >> month;

    month--;

    cout << "\n===== ELECTRICITY BILL RECEIPT =====\n";

    cout << "Consumer ID : " << consumers[index].id << endl;
    cout << "Name        : " << consumers[index].name << endl;
    cout << "Address     : " << consumers[index].address << endl;

    cout << "Units Used  : "
         << consumers[index].unitsConsumed[month] << endl;

    cout << fixed << setprecision(2);

    cout << "Bill Amount : Rs."
         << consumers[index].billAmount[month] << endl;

    cout << "Status      : "
         << consumers[index].paymentStatus[month] << endl;
}

void payBill()
{
    int id, month;

    cout << "Enter Consumer ID: ";
    cin >> id;

    int index = searchConsumer(id);

    if (index == -1)
    {
        cout << "Consumer not found!\n";
        return;
    }

    cout << "Enter Month (1-12): ";
    cin >> month;

    consumers[index].paymentStatus[month - 1] = "PAID";

    cout << "Payment successful!\n";
}

void calculateFine()
{
    int id, month;

    cout << "Enter Consumer ID: ";
    cin >> id;

    int index = searchConsumer(id);

    if (index == -1)
    {
        cout << "Consumer not found!\n";
        return;
    }

    cout << "Enter Month (1-12): ";
    cin >> month;

    month--;

    if (consumers[index].paymentStatus[month] == "UNPAID")
    {
        float fine =
            consumers[index].billAmount[month] * 0.02;

        cout << "Late Payment Fine: Rs."
             << fixed << setprecision(2)
             << fine << endl;
    }
    else
    {
        cout << "No fine. Bill already paid.\n";
    }
}

void sortByBill()
{
    int month;

    cout << "Enter Month (1-12): ";
    cin >> month;

    month--;

    for (int i = 0; i < countConsumers - 1; i++)
    {
        for (int j = 0; j < countConsumers - i - 1; j++)
        {
            if (consumers[j].billAmount[month] >
                consumers[j + 1].billAmount[month])
            {
                swap(consumers[j], consumers[j + 1]);
            }
        }
    }

    cout << "\nConsumers Sorted by Bill Amount\n";

    for (int i = 0; i < countConsumers; i++)
    {
        cout << consumers[i].id << " - "
             << consumers[i].name << " - Rs."
             << consumers[i].billAmount[month] << endl;
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== Electricity Bill Manager =====\n";

        cout << "1. Add Consumer\n";
        cout << "2. Enter Usage & Calculate Bill\n";
        cout << "3. Generate Receipt\n";
        cout << "4. Pay Bill\n";
        cout << "5. Calculate Fine\n";
        cout << "6. Sort Consumers by Bill\n";
        cout << "7. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addConsumer();
            break;

        case 2:
            enterUsage();
            break;

        case 3:
            generateReceipt();
            break;

        case 4:
            payBill();
            break;

        case 5:
            calculateFine();
            break;

        case 6:
            sortByBill();
            break;

        case 7:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
