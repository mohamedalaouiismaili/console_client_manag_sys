#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

// Constant for standard Moroccan/French VAT (TVA) at 20%
const double TAX_RATE = 0.20;

struct Product {
    std::string reference;
    std::string designation;
    int quantityInStock;
    int restockThreshold;
    double unitPriceHT;
};

// Function to print a separator line for the invoice table
void printSeparator() {
    std::cout << std::string(85, '-') << "\n";
}

int main() {
    std::vector<Product> inventory;
    int numProducts;

    std::cout << "=== PHASE 1: SYSTEM INVENTORY INITIALIZATION ===\n";
    std::cout << "Enter the number of products to register: ";
    std::cin >> numProducts;

    // Phase 1: Stock Input
    for (int i = 0; i < numProducts; ++i) {
        Product p;
        std::cout << "\n--- Product " << i + 1 << " ---\n";
        std::cout << "Reference: ";
        std::cin >> p.reference;
        std::cout << "Designation (single word): ";
        std::cin >> p.designation;
        std::cout << "Quantity in Stock: ";
        std::cin >> p.quantityInStock;
        std::cout << "Restock Threshold (Seuil): ";
        std::cin >> p.restockThreshold;
        std::cout << "Unit Price HT: ";
        std::cin >> p.unitPriceHT;
        
        inventory.push_back(p);
    }

    // Phase 2: Client Orders & Invoicing
    char processAnotherClient = 'y';
    while (processAnotherClient == 'y' || processAnotherClient == 'Y') {
        std::cout << "\n=== PHASE 2: CLIENT ORDER PROCESSING ===\n";
        
        double totalInvoiceHT = 0.0;
        char addMoreProducts = 'y';
        
        // Arrays to hold current invoice data temporarily
        std::vector<std::string> invRef, invDesig;
        std::vector<int> invQty;
        std::vector<double> invUP, invAmount;

        while (addMoreProducts == 'y' || addMoreProducts == 'Y') {
            std::string orderRef;
            int orderQty;

            std::cout << "Enter Product Reference: ";
            std::cin >> orderRef;
            std::cout << "Enter Quantity Ordered: ";
            std::cin >> orderQty;

            bool found = false;
            for (auto& p : inventory) {
                if (p.reference == orderRef) {
                    found = true;
                    if (orderQty > p.quantityInStock) {
                        std::cout << "[ERROR] Insufficient stock! Only " << p.quantityInStock << " available.\n";
                    } else {
                        // Deduct from stock
                        p.quantityInStock -= orderQty;
                        
                        // Calculate amounts
                        double amountHT = orderQty * p.unitPriceHT;
                        totalInvoiceHT += amountHT;

                        // Store for invoice printing
                        invRef.push_back(p.reference);
                        invDesig.push_back(p.designation);
                        invQty.push_back(orderQty);
                        invUP.push_back(p.unitPriceHT);
                        invAmount.push_back(amountHT);
                        
                        std::cout << "[SUCCESS] Added to order.\n";
                    }
                    break;
                }
            }
            if (!found) std::cout << "[ERROR] Product reference not found.\n";

            std::cout << "Add another product to this client's order? (y/n): ";
            std::cin >> addMoreProducts;
        }

        // Print Invoice
        std::cout << "\n\n";
        printSeparator();
        std::cout << std::left << std::setw(15) << "Reference" 
                  << std::setw(20) << "Designation" 
                  << std::setw(20) << "Quantity Bought" 
                  << std::setw(15) << "Unit Price HT" 
                  << std::setw(15) << "Amount HT" << "\n";
        printSeparator();

        for (size_t i = 0; i < invRef.size(); ++i) {
            std::cout << std::left << std::setw(15) << invRef[i] 
                      << std::setw(20) << invDesig[i] 
                      << std::setw(20) << invQty[i] 
                      << std::setw(15) << invUP[i] 
                      << std::setw(15) << invAmount[i] << "\n";
        }
        printSeparator();
        
        double totalTTC = totalInvoiceHT * (1.0 + TAX_RATE);
        std::cout << std::left << std::setw(70) << "Total HT :" << totalInvoiceHT << "\n";
        std::cout << std::left << std::setw(70) << "Total TTC :" << totalTTC << "\n";
        printSeparator();

        // Check for out-of-stock / threshold alerts
        std::cout << "\n[SYSTEM ALERTS] Stock Status Check:\n";
        bool alertTriggered = false;
        for (const auto& p : inventory) {
            if (p.quantityInStock <= p.restockThreshold) {
                std::cout << " -> WARNING: Product '" << p.designation << "' (Ref: " << p.reference 
                          << ") is low on stock. Current Qty: " << p.quantityInStock 
                          << " (Threshold: " << p.restockThreshold << ")\n";
                alertTriggered = true;
            }
        }
        if (!alertTriggered) std::cout << " -> All product stocks are stable.\n";

        std::cout << "\nProcess another client? (y/n): ";
        std::cin >> processAnotherClient;
    }

    std::cout << "[SYSTEM] Shutting down...\n";
    return 0;
}
