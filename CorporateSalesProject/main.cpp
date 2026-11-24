#include "DivSales.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
    constexpr int NUM_DIVISIONS = 6;

    bool processSalesFile(const std::string& filename) {
        std::ifstream inputFile(filename);
        if (!inputFile.is_open()) {
            std::cerr << "Error: Could not open sales data file '" << filename << "'.\n";
            return false;
        }

        int numberOfPeriods = 0;
        if (!(inputFile >> numberOfPeriods) || numberOfPeriods <= 0) {
            std::cerr << "Error: Invalid period count in '" << filename << "'.\n";
            return false;
        }

        DivSales::resetCorporateSales();

        try {
            DivSales divisions[NUM_DIVISIONS] = {
                DivSales(numberOfPeriods),
                DivSales(numberOfPeriods),
                DivSales(numberOfPeriods),
                DivSales(numberOfPeriods),
                DivSales(numberOfPeriods),
                DivSales(numberOfPeriods)
            };

            for (int div = 0; div < NUM_DIVISIONS; ++div) {
                for (int period = 0; period < numberOfPeriods; ++period) {
                    double value = 0.0;
                    if (!(inputFile >> value)) {
                        std::cerr << "Error: Failed reading numeric sales value for Division "
                            << (div + 1) << ", Period " << (period + 1)
                            << " (insufficient or non-numeric data).\n";
                        DivSales::resetCorporateSales();
                        return false;
                    }
                    if (value <= 0.0) {
                        std::cerr << "Error: Non-positive sales value (" << value
                            << ") encountered for Division " << (div + 1)
                            << ", Period " << (period + 1) << ".\n";
                        DivSales::resetCorporateSales();
                        return false;
                    }
                    divisions[div][period] = value;
                }
                divisions[div].addDivisionTotalToCorporate();
            }

            double extraToken = 0.0;
            if (inputFile >> extraToken) {
                std::cerr << "Warning: Extra trailing data detected in '" << filename
                    << "' beyond expected " << (NUM_DIVISIONS * numberOfPeriods)
                    << " values.\n";
            }

            std::cout << "\n========================================\n";
            std::cout << "Sales Report for: " << filename << "\n";
            std::cout << "Periods per Division: " << numberOfPeriods << "\n";
            std::cout << "========================================\n";
            std::cout << std::fixed << std::setprecision(2);

            for (int div = 0; div < NUM_DIVISIONS; ++div) {
                std::cout << "\nDivision " << (div + 1) << " Sales:\n";
                for (int period = 0; period < numberOfPeriods; ++period) {
                    std::cout << "  Period " << (period + 1) << ": $"
                        << divisions[div][period] << "\n";
                }
                std::cout << "  Division " << (div + 1) << " Total: $"
                    << divisions[div].getTotalSales() << "\n";
            }

            std::cout << "\nTotal Corporate Sales: $"
                << DivSales::getCorporateSales() << "\n";
            return true;
        }
        catch (const std::exception& ex) {
            std::cerr << "Error during sales processing: " << ex.what() << "\n";
            DivSales::resetCorporateSales();
            return false;
        }
    }

    void runRuleOfThreeAndBoundsTests() {
        std::cout << "\n--- Running Rule of Three & Bounds Tests ---\n";
        DivSales::resetCorporateSales();

        DivSales original(4);
        original[0] = 10000.0;
        original[1] = 20000.0;
        original[2] = 30000.0;
        original[3] = 40000.0;
        original.addDivisionTotalToCorporate();
        double corpAfterOriginal = DivSales::getCorporateSales();

        // 1. Copy constructor test
        DivSales copied(original);
        copied[0] = 99999.0;
        std::cout << "Copy ctor - original[0]: " << original[0]
            << ", copied[0]: " << copied[0]
            << ", corporate total unchanged: "
            << (DivSales::getCorporateSales() == corpAfterOriginal ? "Yes" : "No") << "\n";

        // 2. Copy assignment from different size + self-assignment
        DivSales target(2);
        target[0] = 500.0;
        target[1] = 600.0;
        target = original;
        target[1] = 77777.0;
        target = target; // Self-assignment check
        std::cout << "Copy assign - original[1]: " << original[1]
            << ", target[1]: " << target[1]
            << ", target periods: " << target.getNumberOfPeriods() << "\n";

        // 3. Out-of-bounds access check
        try {
            double badRead = original[4];
            (void)badRead;
            std::cout << "Bounds check failed: no exception thrown.\n";
        }
        catch (const std::out_of_range& ex) {
            std::cout << "Bounds check passed: caught out_of_range (" << ex.what() << ")\n";
        }
    }
}

int main() {
    processSalesFile("Corporate_Sales_Quarterly_Test_Data.txt");
    processSalesFile("Corporate_Sales_Monthly_Test_Data.txt");
    runRuleOfThreeAndBoundsTests();
    return 0;
}