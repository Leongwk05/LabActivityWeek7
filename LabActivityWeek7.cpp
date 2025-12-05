// LabActivityWeek7.cpp

#include <iostream>
#include <iomanip>

using namespace std;

float getPrice(int roomType);       // Function Prototype for getPrice
float calculateDiscount(int numNight, float subTotal);      // Function Prototype for calculateDiscount
void computeAmounts(int numNight, float pricePerNight, char promoCode, float& subTotal, float& discountAmount, float& discountPromo, float& finalTotal);        // Function Prototype for computeAmounts
float applyPromo(char promoCode, float subTotal);       // Function Prototype for applyPromo
void displayMessage(float finalTotal);      // Function Prototype for displayMessage
void displaySummary(float& pricePerNight, int& numNight, float& subTotal, float& discount_1, float& discount_2, float& discountAmount, float& discountPromo, float& finalTotal);        // Function Prototype for displaySummury
float calculateGrandTotal(float finalTotal, float& grandTotal);     // Function Prototype for calculateGrandTotal

int main()
{
    char moreBooking;
    float grandTotal = 0.0;

    do
    {
        int roomType, numNight;
        float pricePerNight, subTotal, discount_1 = 0.0, discount_2 = 0.0, discountAmount, discountPromo, finalTotal;
        char promoCode;

        cout << setfill('=') << setw(41) << "=" << endl;
        cout << "     FTMK GRAND HOTEL BOOKING SYSTEM" << endl;
        cout << setfill('=') << setw(41) << "=" << endl;
        cout << "1. Standard Room - RM150.00 per night" << endl;
        cout << "2. Deluxe Room   - RM200.00 per night" << endl;
        cout << "3. Suite Room    - RM300.00 per night" << endl;
        cout << setfill('-') << setw(41) << "-" << endl;

        //Enter room type
        cout << "\nEnter room type (1-3): ";
        cin >> roomType;

        while (roomType < 1 || roomType > 3)
        {
            cout << "Please enter a correct room type (1-3)" << endl;
            cout << "\nEnter room type (1-3): ";
            cin >> roomType;
        }

        cout << "Enter number of nights: ";
        cin >> numNight;

        pricePerNight = getPrice(roomType);   // Function Call for getPrice

        // Assign room display
        if (roomType == 1)
            cout << "\n\nYou selected Standard Room." << endl;
        else if (roomType == 2)
            cout << "\n\nYou selected Deluxe Room." << endl;
        else if (roomType == 3)
            cout << "\n\nYou selected Suite Room." << endl;
        else
            cout << "Please enter a correct room type (1-3)" << endl;

        // Promo code input
        cout << "\n\nDo you have a promo code? (Y for Yes / N for No): ";
        cin >> promoCode;

        computeAmounts(numNight, pricePerNight, promoCode, subTotal, discountAmount, discountPromo, finalTotal); // Function Call for computeAmounts

        // Discount based on number of nights
        if (numNight >= 3 && numNight <= 5)
            discount_1 = 5;
        else if (numNight > 5)
            discount_1 = 10;
        else {
            discount_1 = 0;
        }

        // Discount based on promo code
        if (promoCode == 'Y' || promoCode == 'y')
            discount_2 = 10;

        displaySummary(pricePerNight, numNight, subTotal, discount_1, discount_2, discountAmount, discountPromo, finalTotal); // Function Call for displaySummary
        displayMessage(finalTotal);  // Function Call for displayMessage

        cout << setfill('=') << setw(52) << "=" << endl;

        // More booking input
        cout << "\nDo you want to book another room? (Y for Yes / N for No): ";
        cin >> moreBooking;
        cout << endl;

		grandTotal = calculateGrandTotal(finalTotal, grandTotal); // Function Call for calculateGrandTotal

    } while (moreBooking == 'Y' || moreBooking == 'y');

    cout << setfill('=') << setw(52) << "=" << endl;
    cout << "Grand Total\t: RM" << grandTotal << endl;
    cout << setfill('=') << setw(52) << "=" << endl;
    cout << "\nThank you for your booking. Hope you can enjoy your trip.";

    return 0;

}

float getPrice(int roomType)  // Function Definition for getPrice
{
    if (roomType == 1)
        return 150.00;
    else if (roomType == 2)
        return 200.00;
    else
        return 300.00;

}

float calculateDiscount(int numNight, float subTotal)  // Function Definition for calculateDicount
{
    if (numNight >= 3 && numNight <= 5)
        return subTotal * 0.05;
    else if (numNight > 5)
        return subTotal * 0.10;
    else
        return subTotal * 0.0;
}

void computeAmounts(int numNight, float pricePerNight, char promoCode, float& subTotal, float& discountAmount, float& discountPromo, float& finalTotal)  // Function Definition for computeAmounts
{
    subTotal = numNight * pricePerNight;

    // Use the existing functions
    discountAmount = calculateDiscount(numNight, subTotal); // Function Call for calculateDiscount
    discountPromo = applyPromo(promoCode, subTotal); // Function Call for applyPromo

    finalTotal = subTotal - discountAmount - discountPromo;
}

float applyPromo(char promoCode, float subTotal)  // Function Definition for applyPromo
{
    if (promoCode == 'Y' || promoCode == 'y')
        return subTotal * 0.10;
    else
        return subTotal * 0.0;
}

void displayMessage(float finalTotal)  // Function Definition for displayMessage
{
    if (finalTotal > 1200)
        cout << "You are elgible for free airport transfer." << endl;
    else if (finalTotal < 300)
        cout << "Enjoy your vacation." << endl;
    else
        cout << "Thank you for booking with FTMK Grand Hotel." << endl;
}

void displaySummary(float& pricePerNight, int& numNight, float& subTotal, float& discount_1, float& discount_2, float& discountAmount, float& discountPromo, float& finalTotal)  //Function Difinition for displaySummary
{
    cout << "\n\n" << setfill('-') << setw(18) << "-" << " BOOKING SUMMARY " << setfill('-') << setw(18) << "-" << endl;
    cout << setprecision(2) << fixed;
    cout << "Price per Night : RM" << pricePerNight << endl;
    cout << "Nights Stayed   : " << numNight << endl;
    cout << "Subtotal        : RM" << subTotal << endl;
    cout << "Discount (" << (discount_1 + discount_2) << "%): RM" << (discountAmount + discountPromo) << endl;
    cout << setfill('-') << setw(52) << "-" << endl;
    cout << "Final Total\t: RM" << finalTotal << endl;
    cout << setfill('-') << setw(52) << "-" << endl;
}

float calculateGrandTotal(float finalTotal, float& grandTotal) // Function Definition for calculateGrandTotal   
{
    grandTotal += finalTotal;
    return grandTotal;
}