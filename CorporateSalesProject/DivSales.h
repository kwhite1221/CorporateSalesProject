#ifndef DIVSALES_H
#define DIVSALES_H

#include <cstddef>

class DivSales {
private:
    double* sales;              // Dynamically allocated array of period sales for one division
    int numberOfPeriods;          // Number of periods stored in sales[]
    static double corporateSales; // Shared total across all divisions for the active dataset

    void validateIndex(int index) const;

public:
    explicit DivSales(int periods);
    ~DivSales();

    DivSales(const DivSales& other);
    DivSales& operator=(const DivSales& other);

    double& operator[](int index);
    const double& operator[](int index) const;

    int getNumberOfPeriods() const;
    double getTotalSales() const;
    void addDivisionTotalToCorporate();

    static double getCorporateSales();
    static void resetCorporateSales();
};

#endif
