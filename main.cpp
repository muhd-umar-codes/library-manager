#include <iostream>
#include <string>
#include <vector>

struct Book {
    int id;
    std::string title;
    std::string author;
    bool available;
};

void addBook(std::vector<Book>& books) {
    Book b;
    std::cout << "Enter book ID: ";
    std::cin >> b.id;
    std::cin.ignore();

    std::cout << "Enter title: ";
    std::getline(std::cin, b.title);

    std::cout << "Enter author: ";
    std::getline(std::cin, b.author);

    b.available = true;
    books.push_back(b);
    std::cout << "Book added.\n";
}

void displayBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "No books in library.\n";
        return;
    }

    for (const auto& b : books) {
        std::cout << "[" << b.id << "] " << b.title
                  << " by " << b.author
                  << " - " << (b.available ? "Available" : "Issued") << "\n";
    }
}

void searchBookById(const std::vector<Book>& books) {
    int targetId;
    std::cout << "Enter book ID to search: ";
    std::cin >> targetId;

    if (targetId <= 0) {
        std::cout << "Invalid book ID. Please enter a positive number.\n";
        return;
    }

    for (const auto& b : books) {
        if (b.id == targetId) {
            std::cout << "Found: [" << b.id << "] " << b.title
                      << " by " << b.author
                      << " - " << (b.available ? "Available" : "Issued") << "\n";
            return;
        }
    }

    std::cout << "Book with ID " << targetId << " not found.\n";
}

void issueBook(std::vector<Book>& books) {
    int targetId;
    std::cout << "Enter book ID to issue: ";
    std::cin >> targetId;

    for (auto& b : books) {
        if (b.id == targetId) {
            if (!b.available) {
                std::cout << "Book is already issued.\n";
                return;
            }
            b.available = false;
            std::cout << "Book issued successfully.\n";
            return;
        }
    }

    std::cout << "Book with ID " << targetId << " not found.\n";
}

void returnBook(std::vector<Book>& books) {
    int targetId;
    std::cout << "Enter book ID to return: ";
    std::cin >> targetId;

    for (auto& b : books) {
        if (b.id == targetId) {
            if (b.available) {
                std::cout << "Book is already available.\n";
                return;
            }
            b.available = true;
            std::cout << "Book returned successfully.\n";
            return;
        }
    }

    std::cout << "Book with ID " << targetId << " not found.\n";
}

int main() {
    std::vector<Book> books;
    int choice;

    do {
        std::cout << "\n=== Library Manager ===\n";
        std::cout << "1. Add a book\n";
        std::cout << "2. Display all books\n";
        std::cout << "3. Search book by ID\n";
        std::cout << "4. Issue a book\n";
        std::cout << "5. Return a book\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            addBook(books);
        } else if (choice == 2) {
            displayBooks(books);
        } else if (choice == 3) {
            searchBookById(books);
        } else if (choice == 4) {
            issueBook(books);
        } else if (choice == 5) {
            returnBook(books);
        }
    } while (choice != 0);

    return 0;
}
