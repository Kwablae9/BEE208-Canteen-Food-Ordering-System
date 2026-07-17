#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

class CanteenOrder
{
private:
    string orderID;
    string customerName;
    string foodItem;

    double unitPrice;
    int quantity;

    double subtotal;
    double discount;
    double finalAmount;

    double amountPaid;
    string paymentStatus;

    double changeDue;
    double balanceDue;

public:

    void setOrderDetails()
    {
        cout << "\nEnter Order ID: ";
        cin >> orderID;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, customerName);

        cout << "Enter Food Item: ";
        getline(cin, foodItem);

        cout << "Enter Unit Price (GHS): ";
        cin >> unitPrice;

        cout << "Enter Quantity: ";
        cin >> quantity;

        cout << "Enter Amount Paid (GHS): ";
        cin >> amountPaid;
    }


    bool validateOrder()
    {
        if(orderID.empty() || customerName.empty() || foodItem.empty())
        {
            cout << "Invalid Input: Fields cannot be empty\n";
            return false;
        }

        if(unitPrice < 0 || quantity < 0 || amountPaid < 0)
        {
            cout << "Invalid Input: Negative values are not allowed\n";
            return false;
        }

        return true;
    }


    void calculateBill()
    {
        subtotal = unitPrice * quantity;

        if(subtotal >= 100)
        {
            discount = subtotal * 0.05;
        }
        else
        {
            discount = 0;
        }

        finalAmount = subtotal - discount;
    }


    void checkPaymentStatus()
    {
        if(amountPaid >= finalAmount)
        {
            paymentStatus = "Paid";
            changeDue = amountPaid - finalAmount;
            balanceDue = 0;
        }
        else
        {
            paymentStatus = "Not Paid";
            balanceDue = finalAmount - amountPaid;
            changeDue = 0;
        }
    }


    void displayReceipt()
    {
        cout << fixed << setprecision(2);

        cout << "\n========== RECEIPT ==========\n";
        cout << "Order ID: " << orderID << endl;
        cout << "Customer Name: " << customerName << endl;
        cout << "Food Item: " << foodItem << endl;

        cout << "Subtotal: GHS " << subtotal << endl;
        cout << "Discount: GHS " << discount << endl;
        cout << "Final Amount: GHS " << finalAmount << endl;

        cout << "Payment Status: " << paymentStatus << endl;

        if(paymentStatus == "Paid")
        {
            cout << "Change Due: GHS " << changeDue << endl;
        }
        else
        {
            cout << "Balance Due: GHS " << balanceDue << endl;
        }

        cout << "=============================\n";
    }


    void saveOrder(ofstream &file)
    {
        file << fixed << setprecision(2);

        file << "\n=============================\n";
        file << "ATU CANTEEN ORDER REPORT\n";
        file << "=============================\n";

        file << "Order ID: " << orderID << endl;
        file << "Customer Name: " << customerName << endl;
        file << "Food Item: " << foodItem << endl;

        file << "Unit Price: GHS " << unitPrice << endl;
        file << "Quantity: " << quantity << endl;

        file << "Subtotal: GHS " << subtotal << endl;
        file << "Discount: GHS " << discount << endl;
        file << "Final Amount: GHS " << finalAmount << endl;

        file << "Amount Paid: GHS " << amountPaid << endl;
        file << "Payment Status: " << paymentStatus << endl;

        if(paymentStatus == "Paid")
        {
            file << "Change Due: GHS " << changeDue << endl;
        }
        else
        {
            file << "Balance Due: GHS " << balanceDue << endl;
        }

        file << "=============================\n";
    }


    double getFinalAmount()
    {
        return finalAmount;
    }
};



int main()
{
    cout << "=====================================\n";
    cout << " ATU CANTEEN FOOD ORDERING SYSTEM\n";
    cout << "=====================================\n";


    int numberOfOrders;

    double totalSales = 0;
    int totalOrders = 0;


    cout << "Enter number of orders: ";
    cin >> numberOfOrders;


    if(numberOfOrders <= 0)
    {
        cout << "Invalid number of orders\n";
        return 0;
    }


    ofstream report("canteen_order_report.txt");


    if(!report)
    {
        cout << "Error opening report file\n";
        return 1;
    }


    vector<CanteenOrder> orders;


    for(int i = 0; i < numberOfOrders; i++)
    {
        cout << "\nOrder " << i + 1 << endl;


        CanteenOrder order;


        order.setOrderDetails();


        if(order.validateOrder())
        {
            order.calculateBill();

            order.checkPaymentStatus();

            order.displayReceipt();

            order.saveOrder(report);


            totalSales += order.getFinalAmount();

            totalOrders++;

            orders.push_back(order);
        }
        else
        {
            cout << "Order rejected\n";
        }
    }


    report << "\n========== SUMMARY ==========\n";
    report << "Total Orders: " << totalOrders << endl;
    report << "Total Sales Expected: GHS "
           << fixed << setprecision(2)
           << totalSales << endl;


    report.close();


    cout << "\nTotal Orders: " << totalOrders << endl;
    cout << "Total Sales Expected: GHS "
         << fixed << setprecision(2)
         << totalSales << endl;


    cout << "\nReport saved successfully as canteen_order_report.txt\n";


    return 0;
}