cmake_minimum_required(VERSION 4.0)
project(group10_project_EE2010)

set(CMAKE_CXX_STANDARD 20)

add_executable(group10_project_EE2010 source/main.cpp
        source/Date.cpp
        source/Date.h
        source/Product.cpp
        source/Product.h
        source/Inventory.cpp
        source/Inventory.h
        source/VendingMachine.cpp
        source/VendingMachine.h
        source/Payment.cpp
        source/Payment.h
        source/CardPayment.cpp
        source/CardPayment.h
        source/CashPayment.cpp
        source/CashPayment.h
        source/ApplePayPayment.cpp
        source/ApplePayPayment.h
        source/DietaryFilter.cpp
        source/DietaryFilter.h
        source/AllergenChecker.cpp
        source/AllergenChecker.h
        source/Maintenance.cpp
        source/Maintenance.h
        source/Admin.cpp
        source/Admin.h)
