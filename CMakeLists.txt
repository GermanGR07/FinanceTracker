cmake_minimum_required(VERSION 4.0)
project(FinanceTracker)

set(CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.1/mingw_64")
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(FinanceTracker
        main.cpp
        sqlite3.c
        database.cpp
        database.h
        transactions.cpp
        transactions.h
        utils.cpp
        utils.h
        categories.cpp
        categories.h
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        AddTransactionDialog.cpp
        AddTransactionDialog.h
        AddTransactionDialog.ui
        CategoriesDialog.cpp
        CategoriesDialog.h
        CategoriesDialog.ui
        AddCategoryDialog.cpp
        AddCategoryDialog.h
        AddCategoryDialog.ui
)

target_link_libraries(FinanceTracker PRIVATE Qt6::Widgets)