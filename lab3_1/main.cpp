#include <iostream>
#include <fstream>  
#include <cstring>  
#include <iomanip>  
#include <limits>    
#include <cctype>    
#include <stdexcept> 

using namespace std;

struct book {
    int id;             
    char author[30];    
    char title[50];         
    char publisher[30];  
    int year;           
    int pages;          
    int printcount;     
    float price;        
};

void input(int& n, book*& p);                    
void output(int n, book* p);                     
void edit(int n, book* p);                       
void add(int& n, book*& p);                      
void deletebook(int& n, book* p);                
void statistics(int n, book* p);        
void output_file(int n, book* p);                
void searchbytitle(int n, book* p);              
void searchbyauthor(int n, book* p);             
bool isidunique(int n, book* p, int id, int excludeindex = -1);

int getintinput(const string& prompt, int min = -2147483647, int max = 2147483647) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "invalid input! please enter a valid integer." << endl;
        } else if (value < min || value > max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "error! number must be between " << min << " and " << max << "." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

float getfloatinput(const string& prompt, float min = -3.4e38, float max = 3.4e38) {
    float value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "invalid input! please enter a valid number." << endl;
        } else if (value < min || value > max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "error! number must be between " << min << " and " << max << "." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

bool isidunique(int n, book* p, int id, int excludeindex) {
    for (int i = 0; i < n; i++) {
        if (i == excludeindex) continue;
        if (p[i].id == id) {
            return false;
        }
    }
    return true;
}

int main() {
    int n = 0;
    book* books = NULL;

    input(n, books);

    int choice;

    do {
        cout << "\n=== menu ===" << endl;
        cout << "1. view all data" << endl;
        cout << "2. edit record" << endl;
        cout << "3. add new record" << endl;
        cout << "4. delete record" << endl;
        cout << "5. statistics" << endl;
        cout << "6. search by title" << endl;
        cout << "7. search by author" << endl;
        cout << "8. save data to file" << endl;
        cout << "0. exit" << endl;

        choice = getintinput("choose action: ", 0, 8);

        switch(choice) {
            case 1: output(n, books); break;
            case 2: edit(n, books); break;
            case 3: add(n, books); break;
            case 4: deletebook(n, books); break;
            case 5: statistics(n, books); break;
            case 6: searchbytitle(n, books); break;
            case 7: searchbyauthor(n, books); break;
            case 8: output_file(n, books); break;
            case 0: cout << "exiting program." << endl; break;
        }
    } while(choice != 0);

    delete[] books;
    books = NULL;

    return 0;
}

void statistics(int n, book* p) {
    if (n == 0) {
        cout << "database is empty! no statistics to calculate." << endl;
        return;
    }

    int totalprintrun = 0;
    float totalcost = 0.0;

    for(int i = 0; i < n; i++) {
        totalprintrun += p[i].printcount;
        totalcost += p[i].price * p[i].printcount;
    }

    cout << "\n=== publishing statistics ===" << endl;
    cout << "total number of books: " << n << endl;
    cout << "total print run: " << totalprintrun << " copies" << endl;
    cout << "total cost of all books: " << fixed << setprecision(2) << totalcost << " rub" << endl;
    cout << "==============================" << endl;
}

void input(int& n, book*& p) {
    ifstream fin("books.txt");
    int capacity = 10;
    n = 0;
    p = new book[capacity];
    if (!fin) {
        cout << "file 'books.txt' not found! starting with empty database." << endl;
        return;
    }
    string line;
    int line_number = 0;
    
    while (true) {
        if (n >= capacity) {
            capacity += 10;
            book* newbooks = new book[capacity];
            for (int i = 0; i < n; i++) {
                newbooks[i] = p[i];
            }
            delete[] p;
            p = newbooks;
        }
        
        string idstr, yearstr, pagesstr, printcountstr, pricestr;
        string titlestr, authorstr, publisherstr;
        
        if (!getline(fin, idstr)) break;
        line_number++;
        if (idstr.empty()) continue;
        
        if (!getline(fin, titlestr)) break;
        line_number++;
        if (!getline(fin, authorstr)) break;
        line_number++;
        if (!getline(fin, publisherstr)) break;
        line_number++;
        if (!getline(fin, yearstr)) break;
        line_number++;
        if (!getline(fin, pagesstr)) break;
        line_number++;
        if (!getline(fin, printcountstr)) break;
        line_number++;
        if (!getline(fin, pricestr)) break;
        line_number++;
        
        if (yearstr.empty() || pagesstr.empty() || printcountstr.empty() || pricestr.empty()) {
            cout << "warning: skipping incomplete record at line " << (line_number - 7) << " (empty field)" << endl;
            continue;
        }
        
        try {
            p[n].id = stoi(idstr);
        } catch (const exception& e) {
            cout << "warning: invalid ID format '" << idstr << "' at line " << (line_number - 7) << ", skipping record" << endl;
            continue;
        }
        
        try {
            p[n].year = stoi(yearstr);
        } catch (const exception& e) {
            cout << "warning: invalid year format '" << yearstr << "' at line " << (line_number - 3) << ", skipping record" << endl;
            continue;
        }
        
        try {
            p[n].pages = stoi(pagesstr);
        } catch (const exception& e) {
            cout << "warning: invalid pages format '" << pagesstr << "' at line " << (line_number - 2) << ", skipping record" << endl;
            continue;
        }
        
        try {
            p[n].printcount = stoi(printcountstr);
        } catch (const exception& e) {
            cout << "warning: invalid print count format '" << printcountstr << "' at line " << (line_number - 1) << ", skipping record" << endl;
            continue;
        }
        
        try {
            p[n].price = stof(pricestr);
        } catch (const exception& e) {
            cout << "warning: invalid price format '" << pricestr << "' at line " << line_number << ", skipping record" << endl;
            continue;
        }
        
        // Копирование строковых полей - ИСПРАВЛЕНО (раскомментировано)
        strncpy(p[n].title, titlestr.c_str(), 49);
        p[n].title[49] = '\0';
        
        strncpy(p[n].author, authorstr.c_str(), 29);
        p[n].author[29] = '\0';
        
        strncpy(p[n].publisher, publisherstr.c_str(), 29);
        p[n].publisher[29] = '\0';
        
        n++;
    }
    
    fin.close();
    cout << "loaded " << n << " books from file 'books.txt'" << endl;
}

void output(int n, book* p) {
    if (n == 0) {
        cout << "database is empty!" << endl;
        return;
    }

    cout << "\nbook list:\n==================================================================================================" << endl;
    cout << left << setw(5) << "id" << setw(25) << "title" << setw(25) << "author"
         << setw(20) << "publisher" << setw(8) << "year" << setw(8) << "pages"
         << setw(8) << "print run" << setw(15) << "price" << endl;
    cout << "==================================================================================================" << endl;

    for(int i = 0; i < n; i++) {
        cout << left << setw(5) << p[i].id << setw(25) << p[i].title << setw(25) << p[i].author
             << setw(20) << p[i].publisher << setw(8) << p[i].year << setw(8) << p[i].pages
             << setw(8) << p[i].printcount << setw(15) << p[i].price << endl;
    }
    cout << "total books: " << n << endl;
}

void edit(int n, book* p) {
    if (n == 0) {
        cout << "database is empty!" << endl;
        return;
    }

    output(n, p);
    int i;

    i = getintinput("enter record number to edit (0-" + to_string(n-1) + "): ", 0, n-1);

    cout << "editing book #" << i << ":" << endl;

    int newid;
    while (true) {
        newid = getintinput("id: ", 1, 10000);
        if (isidunique(n, p, newid, i)) {
            p[i].id = newid;
            break;
        } else {
            cout << "error! book with id " << newid << " already exists. please enter a unique id." << endl;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "title: ";
    char titleinput[50];
    cin.getline(titleinput, 50);
    strcpy(p[i].title, titleinput);

    cout << "author: ";
    char authorinput[30];
    cin.getline(authorinput, 30);
    strcpy(p[i].author, authorinput);

    cout << "publisher: ";
    char publisherinput[30];
    cin.getline(publisherinput, 30);
    strcpy(p[i].publisher, publisherinput);

    p[i].year = getintinput("publication year: ", 1000, 2024);
    p[i].pages = getintinput("number of pages: ", 1, 10000);
    p[i].printcount = getintinput("print run: ", 1, 1000000);
    p[i].price = getfloatinput("price: ", 0.01, 100000.0);

    cout << "data updated successfully!" << endl;
}

void add(int& n, book*& p) {
    static int capacity = 10;

    if (n >= capacity) {
        capacity += 10;
        book* newbooks = new book[capacity];
        for(int i = 0; i < n; i++) {
            newbooks[i] = p[i];
        }
        delete[] p;
        p = newbooks;
    }

    cout << "adding new book:" << endl;

    int newid;
    while (true) {
        newid = getintinput("id: ", 1, 10000);
        if (isidunique(n, p, newid)) {
            p[n].id = newid;
            break;
        } else {
            cout << "error! book with id " << newid << " already exists. please enter a unique id." << endl;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "title: ";
    char titleinput[50];
    cin.getline(titleinput, 50);
    strcpy(p[n].title, titleinput);

    cout << "author: ";
    char authorinput[30];
    cin.getline(authorinput, 30);
    strcpy(p[n].author, authorinput);

    cout << "publisher: ";
    char publisherinput[30];
    cin.getline(publisherinput, 30);
    strcpy(p[n].publisher, publisherinput);

    p[n].year = getintinput("publication year: ", 1000, 2024);
    p[n].pages = getintinput("number of pages: ", 1, 10000);
    p[n].printcount = getintinput("print run: ", 1, 1000000);
    p[n].price = getfloatinput("price: ", 0.01, 100000.0);

    n++;
    cout << "book added successfully! total books in database: " << n << endl;
}

void deletebook(int& n, book* p) {
    if (n == 0) {
        cout << "database is empty!" << endl;
        return;
    }

    output(n, p);
    int i;

    i = getintinput("enter record number to delete (0-" + to_string(n-1) + "): ", 0, n-1);

    for(int j = i; j < n - 1; j++) {
        p[j] = p[j + 1];
    }
    n--;
    cout << "book deleted successfully! remaining books: " << n << endl;
}

void searchbytitle(int n, book* p) {
    if (n == 0) {
        cout << "database is empty!" << endl;
        return;
    }

    char searchterm[50];
    cout << "enter title to search for: ";
    cin.getline(searchterm, 50);

    cout << "\nsearch results for title \"" << searchterm << "\":" << endl;
    cout << "==================================================================================================" << endl;
    cout << left << setw(5) << "id" << setw(25) << "title" << setw(25) << "author"
         << setw(20) << "publisher" << setw(8) << "year" << setw(8) << "pages"
         << setw(8) << "print run" << setw(15) << "price" << endl;
    cout << "==================================================================================================" << endl;

    bool found = false;
    for(int i = 0; i < n; i++) {
        if (strstr(p[i].title, searchterm) != NULL) {
            cout << left << setw(5) << p[i].id << setw(25) << p[i].title << setw(25) << p[i].author
                 << setw(20) << p[i].publisher << setw(8) << p[i].year << setw(8) << p[i].pages
                 << setw(8) << p[i].printcount << setw(15) << p[i].price << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "no books found with title containing \"" << searchterm << "\"" << endl;
    }
    cout << "==================================================================================================" << endl;
}

void searchbyauthor(int n, book* p) {
    if (n == 0) {
        cout << "database is empty!" << endl;
        return;
    }

    char searchterm[30];
    cout << "enter author name to search for: ";
    cin.getline(searchterm, 30);

    cout << "\nsearch results for author \"" << searchterm << "\":" << endl;
    cout << "==================================================================================================" << endl;
    cout << left << setw(5) << "id" << setw(25) << "title" << setw(25) << "author"
         << setw(20) << "publisher" << setw(8) << "year" << setw(8) << "pages"
         << setw(8) << "print run" << setw(15) << "price" << endl;
    cout << "==================================================================================================" << endl;

    bool found = false;
    for(int i = 0; i < n; i++) {
        if (strstr(p[i].author, searchterm) != NULL) {
            cout << left << setw(5) << p[i].id << setw(25) << p[i].title << setw(25) << p[i].author
                 << setw(20) << p[i].publisher << setw(8) << p[i].year << setw(8) << p[i].pages
                 << setw(8) << p[i].printcount << setw(15) << p[i].price << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "no books found by author \"" << searchterm << "\"" << endl;
    }
    cout << "==================================================================================================" << endl;
}

void output_file(int n, book* p) {
    if (n == 0) {
        cout << "database is empty! nothing to save." << endl;
        return;
    }

    char filename[50];
    cout << "enter filename to save: ";
    cin.getline(filename, 50);

    ofstream fout(filename);

    if (!fout) {
        cout << "error creating file!" << endl;
        return;
    }

    for(int i = 0; i < n; i++) {
        fout << p[i].id << endl;
        fout << p[i].title << endl;
        fout << p[i].author << endl;
        fout << p[i].publisher << endl;
        fout << p[i].year << endl;
        fout << p[i].pages << endl;
        fout << p[i].printcount << endl;
        fout << p[i].price << endl;
    }

    fout.close();
    cout << "data saved to file: " << filename << endl;
}
