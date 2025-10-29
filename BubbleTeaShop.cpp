#include "BubbleTeaShop.h"

namespace Order {
    float teaSubtotal = 0.0;
    float bubbleSubtotal = 0.0;
    float extraSubtotal = 0.0;
    std::string teas = "";
    std::string bubbles = "";
    std::string extras = "";
}

void resetOrder() {
    Order::teaSubtotal = 0.0;
    Order::bubbleSubtotal = 0.0;
    Order::extraSubtotal = 0.0;
    Order::teas = "";
    Order::bubbles = "";
    Order::extras = "";
}

std::string getTeaName(int option) {
    switch (option) {
        case 1: return Teas::blackTeaStr;
        case 2: return Teas::passionFruitTeaStr;
        case 3: return Teas::lemonTeaStr;
        case 4: return Teas::mangoTeaStr;
        case 5: return Teas::honeyLemonTeaStr;
        default: return "Unknown Tea";
    }
}

float getTeaPrice(std::string name) {
    if (name == Teas::blackTeaStr) return Teas::blackTeaPrice;
    if (name == Teas::passionFruitTeaStr) return Teas::passionFruitTeaPrice;
    if (name == Teas::lemonTeaStr) return Teas::lemonTeaPrice;
    if (name == Teas::mangoTeaStr) return Teas::mangoTeaPrice;
    if (name == Teas::honeyLemonTeaStr) return Teas::honeyLemonTeaPrice;
    return 0.0;
}

bool processTeaOption(int option) {
    if (option == 0) return false;

    std::string teaName = getTeaName(option);
    if (teaName == "Unknown Tea") {
        displayInvalidOption(option);
        return true; 
    }

    float price = getTeaPrice(teaName);
    Order::teas += teaName + "\n";
    Order::teaSubtotal += price;
    return true;
}

std::string getBubbleName(int option) {
    switch (option) {
        case 1: return Bubbles::litchiPopStr;
        case 2: return Bubbles::strawberryPopStr;
        case 3: return Bubbles::pomegranatePopStr;
        case 4: return Bubbles::blueberryPopStr;
        case 5: return Bubbles::passionFruitPopStr;
        default: return "Unknown Bubble";
    }
}


float getBubblePrice(std::string name) {
    if (name == Bubbles::litchiPopStr) return Bubbles::litchiPopPrice;
    if (name == Bubbles::strawberryPopStr) return Bubbles::strawberryPopPrice;
    if (name == Bubbles::pomegranatePopStr) return Bubbles::pomegranatePopPrice;
    if (name == Bubbles::blueberryPopStr) return Bubbles::blueberryPopPrice;
    if (name == Bubbles::passionFruitPopStr) return Bubbles::passionFruitPopPrice;
    return 0.0;
}

bool processBubbleOption(int option) {
    if (option == 0) return false;

    std::string bubbleName = getBubbleName(option);
    if (bubbleName == "Unknown Bubble") {
        displayInvalidOption(option);
        return true;
    }

    float price = getBubblePrice(bubbleName);
    Order::bubbles += bubbleName + "\n";
    Order::bubbleSubtotal += price;
    return true;
}

std::string getExtrasName(int option) {
    switch (option) {
        case 1: return Extras::mangoSlushStr;
        case 2: return Extras::coffeeSlushStr;
        case 3: return Extras::extraIceStr;
        case 4: return Extras::freshTaroStr;
        case 5: return Extras::almondPearlsStr;
        default: return "Unknown Extra";
    }
}

float getExtrasPrice(std::string name) {
    if (name == Extras::mangoSlushStr) return Extras::mangoSlushPrice;
    if (name == Extras::coffeeSlushStr) return Extras::coffeeSlushPrice;
    if (name == Extras::extraIceStr) return Extras::extraIcePrice;
    if (name == Extras::freshTaroStr) return Extras::freshTaroPrice;
    if (name == Extras::almondPearlsStr) return Extras::almondPearlsPrice;
    return 0.0;
}

bool processExtrasOption(int option) {
    if (option == 0) return false; // Go back to main menu

    std::string extraName = getExtrasName(option);
    if (extraName == "Unknown Extra") {
        displayInvalidOption(option);
        return true;
    }

    float price = getExtrasPrice(extraName);
    Order::extras += extraName + "\n";
    Order::extraSubtotal += price;
    return true;
}

bool processOrder(int option) {
    switch (option) {
        case 0:
            return false; // Exit
        case 1:
            displayTeaMenus();
            while (processTeaOption(getMenuOption())) {}
            return true;
        case 2:
            displayBubbleMenu();
            while (processBubbleOption(getMenuOption())) {}
            return true;
        case 3:
            displayExtraMenu();
            while (processExtrasOption(getMenuOption())) {}
            return true;
        default:
            displayInvalidOption(option);
            return true;
    }
}

void processBill() {
    float subtotal = Order::teaSubtotal + Order::bubbleSubtotal + Order::extraSubtotal;
    float tax = subtotal * vat;
    float total = subtotal + tax;

    std::cout << "Your bill is:\n";

    if (!Order::teas.empty()) {
        std::cout << "Teas:\n" << Order::teas;
        std::cout << "Tea total: " << currencySymbol << Order::teaSubtotal << "\n";
    }

    if (!Order::bubbles.empty()) {
        std::cout << "Bubbles:\n" << Order::bubbles;
        std::cout << "Bubble total: " << currencySymbol << Order::bubbleSubtotal << "\n";
    }

    if (!Order::extras.empty()) {
        std::cout << "Extras:\n" << Order::extras;
        std::cout << "Extra total: " << currencySymbol << Order::extraSubtotal << "\n";
    }

    std::cout << "Subtotal: " << currencySymbol << subtotal << "\n";
    std::cout << "VAT value: " << currencySymbol << tax << "\n";
    std::cout << "Total: " << currencySymbol << total << "\n";

    resetOrder();
}

void formOrder() {
    resetOrder();
    displayWelcome();

    bool processing = true;
    while (processing) {
        displayMainMenu();
        int choice = getMenuOption();
        processing = processOrder(choice);
    }

    processBill();
    displayGoodBye();
}
