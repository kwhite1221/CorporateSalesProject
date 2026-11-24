#include "DivSales.h"
#include <iostream>
#include <stdexcept>
#include <string>

double DivSales::corporateSales = 0.0;

DivSales::DivSales(int periods) : sales(nullptr), numberOfPeriods(0) {
    if (periods <= 0) {
        throw std::invalid_argument("Number of sales periods must be greater than 0.");
    }

    numberOfPeriods = periods;
    sales = new double[numberOfPeriods];

    for (int i = 0; i < numberOfPeriods; ++i) {
        sales[i] = 0.0;
    }
}

DivSales::~DivSales() {
    delete[] sales;
    sales = nullptr;
    numberOfPeriods = 0;
}

DivSales::DivSales(const DivSales& other)
    : sales(nullptr), numberOfPeriods(other.numberOfPeriods) {
    if (numberOfPeriods > 0 && other.sales != nullptr) {
        sales = new double[numberOfPeriods];
        for (int i = 0; i < numberOfPeriods; ++i) {
            sales[i] = other.sales[i];
        }
    }
}

DivSales& DivSales::operator=(const DivSales& other) {
    if (this == &other) {
        return *this;
    }

    double* newSales = nullptr;
    if (other.numberOfPeriods > 0 && other.sales != nullptr) {
        newSales = new double[other.numberOfPeriods];
        for (int i = 0; i < other.numberOfPeriods; ++i) {
            newSales[i] = other.sales[i];
        }
    }

    delete[] sales;
    sales = newSales;
    numberOfPeriods = other.numberOfPeriods;

    return *this;
}

void DivSales::validateIndex(int index) const {
    if (index < 0 || index >= numberOfPeriods) {
        throw std::out_of_range(
            "Index " + std::to_string(index) +
            " out of bounds for period count " + std::to_string(numberOfPeriods) + "."
        );
    }
}

double& DivSales::operator[](int index) {
    validateIndex(index);
    return sales[index];
}

const double& DivSales::operator[](int index) const {
    validateIndex(index);
    return sales[index];
}

int DivSales::getNumberOfPeriods() const {
    return numberOfPeriods;
}

double DivSales::getTotalSales() const {
    double total = 0.0;
    for (int i = 0; i < numberOfPeriods; ++i) {
        total += sales[i];
    }
    return total;
}

void DivSales::addDivisionTotalToCorporate() {
    corporateSales += getTotalSales();
}

double DivSales::getCorporateSales() {
    return corporateSales;
}

void DivSales::resetCorporateSales() {
    corporateSales = 0.0;
}