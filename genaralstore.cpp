#include <iostream>
#include <fstream>
using namespace std;

class temp
{
    string itemname, itemid, search;
    fstream file, file1;
    int itemprice, itemquantity;
    int itemrate, quantity, totalamount;
    char _choice;

public:
    void additem(void);
    void viewproducts(void);
    void buyproduct(void);
} obj;

int main()
{
    char choice;
    cout << "Press 1 --> Start Shoping" << endl;
    cout << "Press 0 --> Exit";
    cin >> choice;
    switch (choice)
    {
    case 'A':
        obj.additem();
        break;
    case '1':
        obj.viewproducts();
        obj.buyproduct();
        break;
    case '0':
        return 0;
        break;

    default:
        cout << "Invalid Selection...!";
        break;
    }

    return 0;
}

void temp ::additem()
{
    cout << "Enter Item Id ::" << endl;
    cin >> itemid;
    cout << "Enter Name ::" << endl;
    cin >> itemname;
    cout << "Enter Quantity ::" << endl;
    cin >> itemquantity;
    cout << "Enter price ::" << endl;
    cin >> itemprice;

    file.open("storedata.txt", ios ::out | ios ::app);
    file << itemid << "\t";
    file << itemname << "\t";
    file << itemquantity << "\t";
    file << itemprice << "\n";

    file.close();
}
void temp ::viewproducts()
{
    file.open("storedata.txt", ios ::in);
    file >> itemid >> itemname >> itemquantity >> itemprice;
    while (!file.eof())
    {
        cout << "--------------------------------" << endl;
        cout << "Product Id\tProduct Name\tQuantity\tProduct Price" << endl;
        cout << itemid << "\t\t" << itemname << "\t\t" << itemquantity << "\t\t" << itemprice << endl;
        cout << "--------------------------------" << endl;

        file >> itemid >> itemname >> itemquantity >> itemprice;
    }
    file.close();
}

void temp::buyproduct()
{
    _choice = 'y';

    while (_choice == 'y')
    {
        file.open("storedata.txt", ios::in);
        file1.open("temp.txt", ios::out);

        cout << "Enter Item Id :: ";
        cin >> search;

        cout << "Enter Item Quantity :: ";
        cin >> quantity;

        bool found = false;

        while (file >> itemid >> itemname >> itemquantity >> itemprice)
        {
            if (itemid == search)
            {
                found = true;

                if (quantity <= itemquantity)
                {
                    itemquantity = itemquantity - quantity;

                    itemrate = quantity * itemprice;
                    totalamount += itemrate;

                    cout << "\n-------Payment Bill..!--------" << endl;
                    cout << "Total Payment :: " << totalamount << endl;
                    cout << "------------------------------" << endl;
                }
                else
                {
                    cout << "\nSorry! Insufficient Stock." << endl;
                }
            }

            file1 << itemid << "\t"
                  << itemname << "\t"
                  << itemquantity << "\t"
                  << itemprice << endl;
        }

        if (!found)
        {
            cout << "\nItem Not Found!" << endl;
        }

        file.close();
        file1.close();

        remove("storedata.txt");
        rename("temp.txt", "storedata.txt");

        cout << "\nContinue Shopping? (y/n) :: ";
        cin >> _choice;
    }

    cout << "\n----------THANKS FOR SHOPPING..!----------";
}