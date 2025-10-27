#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class Book {
private:
    
    int id;
    string title;
    string author;
    string publisher;
    int year;
    int pages;
    int printCount;
    float price;

public:
   
    Book(); 
    Book(int id, string title, string author, string publisher, 
         int year, int pages, int printCount, float price);
    ~Book();

  
    int getId() const;
    string getTitle() const;
    string getAuthor() const;
    string getPublisher() const;
    int getYear() const;
    int getPages() const;
    int getPrintCount() const;
    float getPrice() const;

    
    void setId(int id);
    void setTitle(string title);
    void setAuthor(string author);
    void setPublisher(string publisher);
    void setYear(int year);
    void setPages(int pages);
    void setPrintCount(int printCount);
    void setPrice(float price);

   
    void display() const;
};


Book::Book() {
    this->id = 0;
    this->title = "Unknown";
    this->author = "Unknown";
    this->publisher = "Unknown";
    this->year = 0;
    this->pages = 0;
    this->printCount = 0;
    this->price = 0.0;
}


Book::Book(int id, string title, string author, string publisher, 
           int year, int pages, int printCount, float price) {
    this->id = id;
    this->title = title;
    this->author = author;
    this->publisher = publisher;
    this->year = year;
    this->pages = pages;
    this->printCount = printCount;
    this->price = price;
}


Book::~Book() {
    
}


int Book::getId() const {
    return id;
}

string Book::getTitle() const {
    return title;
}

string Book::getAuthor() const {
    return author;
}

string Book::getPublisher() const {
    return publisher;
}

int Book::getYear() const {
    return year;
}

int Book::getPages() const {
    return pages;
}

int Book::getPrintCount() const {
    return printCount;
}

float Book::getPrice() const {
    return price;
}


void Book::setId(int id) {
    this->id = id;
}

void Book::setTitle(string title) {
    this->title = title;
}

void Book::setAuthor(string author) {
    this->author = author;
}

void Book::setPublisher(string publisher) {
    this->publisher = publisher;
}

void Book::setYear(int year) {
    this->year = year;
}

void Book::setPages(int pages) {
    this->pages = pages;
}

void Book::setPrintCount(int printCount) {
    this->printCount = printCount;
}

void Book::setPrice(float price) {
    this->price = price;
}

void Book::display() const {
    cout << left << setw(4) << id 
         << setw(20) << (title.length() > 19 ? title.substr(0, 19) + "." : title)
         << setw(15) << (author.length() > 14 ? author.substr(0, 14) + "." : author)
         << setw(15) << (publisher.length() > 14 ? publisher.substr(0, 14) + "." : publisher)
         << setw(6) << year
         << setw(8) << pages
         << setw(8) << printCount
         << setw(10) << fixed << setprecision(2) << price << endl;
}


int getIntInput(const string& prompt, int min = -2147483647, int max = 2147483647) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid integer." << endl;
        } else if (value < min || value > max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Number must be between " << min << " and " << max << "." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}


float getFloatInput(const string& prompt, float min = -3.4e38, float max = 3.4e38) {
    float value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid number." << endl;
        } else if (value < min || value > max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error! Number must be between " << min << " and " << max << "." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}


bool isIdUnique(Book books[], int n, int id, int excludeIndex = -1) {
    for (int i = 0; i < n; i++) {
        if (i == excludeIndex) continue;
        if (books[i].getId() == id) {
            return false;
        }
    }
    return true;
}


void inputBookArray(Book books[], int size) {
    cout << "\n=== Ввод данных о книгах ===" << endl;
    for (int i = 0; i < size; i++) {
        cout << "\nКнига #" << (i + 1) << ":" << endl;
        
        int id;
        while (true) {
            id = getIntInput("ID: ", 1, 10000);
            if (isIdUnique(books, i, id)) {
                break;
            } else {
                cout << "Error! Book with ID " << id << " already exists. Please enter a unique ID." << endl;
            }
        }
        
        string title, author, publisher;
        cout << "Title: ";
        getline(cin, title);
        
        cout << "Author: ";
        getline(cin, author);
        
        cout << "Publisher: ";
        getline(cin, publisher);
        
        int year = getIntInput("Publication year: ", 1000, 2024);
        int pages = getIntInput("Number of pages: ", 1, 10000);
        int printCount = getIntInput("Print run: ", 1, 1000000);
        float price = getFloatInput("Price: ", 0.01, 100000.0);
        
        
        books[i] = Book(id, title, author, publisher, year, pages, printCount, price);
    }
}
void displayBookArray(Book books[], int size) {
    if (size == 0) {
        cout << "Массив книг пуст." << endl;
        return;
    }
    
    cout << "\nBook List:\n==================================================================================================" << endl;
    cout << left << setw(4) << "ID" << setw(20) << "Title" << setw(15) << "Author"
         << setw(15) << "Publisher" << setw(6) << "Year" << setw(8) << "Pages"
         << setw(8) << "Print Run" << setw(10) << "Price" << endl;
    cout << "==================================================================================================" << endl;
    
    for (int i = 0; i < size; i++) {
        books[i].display();
    }
    cout << "Total books: " << size << endl;
}


void editBookInArray(Book books[], int size) {
    if (size == 0) {
        cout << "Массив книг пуст." << endl;
        return;
    }
    
    displayBookArray(books, size);
    int index = getIntInput("Enter record number to edit (0-" + to_string(size-1) + "): ", 0, size-1);
    
    cout << "Editing book #" << index << ":" << endl;
    
    int newId;
    while (true) {
        newId = getIntInput("ID: ", 1, 10000);
        if (isIdUnique(books, size, newId, index)) {
            books[index].setId(newId);
            break;
        } else {
            cout << "Error! Book with ID " << newId << " already exists. Please enter a unique ID." << endl;
        }
    }
    
    string title, author, publisher;
    cout << "Title: ";
    getline(cin, title);
    books[index].setTitle(title);
    
    cout << "Author: ";
    getline(cin, author);
    books[index].setAuthor(author);
    
    cout << "Publisher: ";
    getline(cin, publisher);
    books[index].setPublisher(publisher);
    
    books[index].setYear(getIntInput("Publication year: ", 1000, 2024));
    books[index].setPages(getIntInput("Number of pages: ", 1, 10000));
    books[index].setPrintCount(getIntInput("Print run: ", 1, 1000000));
    books[index].setPrice(getFloatInput("Price: ", 0.01, 100000.0));
    
    cout << "Data updated successfully!" << endl;
}


void calculateStatistics(Book books[], int size) {
    if (size == 0) {
        cout << "Database is empty! No statistics to calculate." << endl;
        return;
    }

    int totalPrintRun = 0;
    float totalCost = 0.0;

    for(int i = 0; i < size; i++) {
        totalPrintRun += books[i].getPrintCount();
        totalCost += books[i].getPrice() * books[i].getPrintCount();
    }

    cout << "\n=== PUBLISHING STATISTICS ===" << endl;
    cout << "Total number of books: " << size << endl;
    cout << "Total print run: " << totalPrintRun << " copies" << endl;
    cout << "Total cost of all books: " << fixed << setprecision(2) << totalCost << " RUB" << endl;
    cout << "==============================" << endl;
}


void showMenu() {
    cout << "\n=== МЕНЮ ===" << endl;
    cout << "1. Редактировать запись" << endl;
    cout << "2. Завершить работу" << endl;
    cout << "Выберите действие: ";
}

int main() {
    
    Book book1;
    cout << "1. Объект создан конструктором по умолчанию:" << endl;
    cout << "ID: " << book1.getId() << ", Title: " << book1.getTitle() << endl;
    
   
    book1.setId(1);
    book1.setTitle("Sample Book");
    book1.setAuthor("Sample Author");
    book1.setPublisher("Sample Publisher");
    book1.setYear(2023);
    book1.setPages(300);
    book1.setPrintCount(1000);
    book1.setPrice(29.99f);
    
    cout << "После редактирования через сеттеры:" << endl;
    cout << "ID: " << book1.getId() << ", Title: " << book1.getTitle() 
         << ", Author: " << book1.getAuthor() << ", Price: " << book1.getPrice() << endl;
    
    // 2. Создание объекта с помощью конструктора с параметрами
    Book book2(2, "Advanced C++", "John Doe", "Tech Press", 2024, 500, 2000, 49.99f);
    cout << "\n2. Объект создан конструктором с параметрами:" << endl;
    cout << "ID: " << book2.getId() << ", Title: " << book2.getTitle() 
         << ", Author: " << book2.getAuthor() << ", Price: " << book2.getPrice() << endl;
    
    // 3. Создание массива объектов
    const int ARRAY_SIZE = 3;
    Book books[ARRAY_SIZE];
    
    // 4. Редактирование и просмотр свойств каждого объекта
    inputBookArray(books, ARRAY_SIZE);
    
    // Просмотр массива
    cout << "\n=== Все книги в массиве ===" << endl;
    displayBookArray(books, ARRAY_SIZE);
    
    // Основной цикл программы с меню
    int choice;
    do {
        showMenu();
        choice = getIntInput("", 1, 2);
        
        switch(choice) {
            case 1:
                editBookInArray(books, ARRAY_SIZE);
                // Пок
                cout << "\n=== Обновленный список книг ===" << endl;
                displayBookArray(books, ARRAY_SIZE);
                break;
            case 2:
                cout << "Завершение работы программы." << endl;
                break;
            default:
                cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 2);
    
    
    calculateStatistics(books, ARRAY_SIZE);
    
    
    cout << "\n=== Демонстрация работы геттеров ===" << endl;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        cout << "Книга #" << (i + 1) << ": " << books[i].getTitle() 
             << " (" << books[i].getAuthor() << "), Цена: " << books[i].getPrice() << " руб." << endl;
    }
    
    return 0;
}
