#include <iostream>
#include <limits>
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
    std::cout << "Enter book ID: " << std::flush;
    std::cin >> b.id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter title: " << std::flush;
    std::getline(std::cin, b.title);

    std::cout << "Enter author: " << std::flush;
    std::getline(std::cin, b.author);

    b.available = true;
    if (b.id <= 0) {
        std::cout << "Invalid book ID. Please enter a positive number.\n";
        return;
    }
    books.push_back(b);
    std::cout << "Book added.\n" << std::flush;
}

void displayBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "No books in library.\n" << std::flush;
        return;
    }

    for (const auto& b : books) {
        std::cout << "[" << b.id << "] " << b.title
                  << " by " << b.author
                  << " - " << (b.available ? "Available" : "Issued") << "\n";
    }
    std::cout << std::flush;
}

void searchBookById(const std::vector<Book>& books) {
    int targetId;
    std::cout << "Enter book ID to search: " << std::flush;
    std::cin >> targetId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (targetId <= 0) {
        std::cout << "Invalid book ID. Please enter a positive number.\n" << std::flush;
        return;
    }

    for (const auto& b : books) {
        if (b.id == targetId) {
            std::cout << "Found: [" << b.id << "] " << b.title
                      << " by " << b.author
                      << " - " << (b.available ? "Available" : "Issued") << "\n" << std::flush;
            return;
        }
    }

    std::cout << "Book with ID " << targetId << " not found.\n" << std::flush;
}

void issueBook(std::vector<Book>& books) {
    int targetId;
    std::cout << "Enter book ID to issue: " << std::flush;
    std::cin >> targetId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (auto& b : books) {
        if (b.id == targetId) {
            if (!b.available) {
                std::cout << "Book is already issued.\n" << std::flush;
                return;
            }
            b.available = false;
            std::cout << "Book issued successfully.\n" << std::flush;
            return;
        }
    }

    std::cout << "Book with ID " << targetId << " not found.\n" << std::flush;
}

void returnBook(std::vector<Book>& books) {
    int targetId;
    std::cout << "Enter book ID to return: " << std::flush;
    std::cin >> targetId;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (auto& b : books) {
        if (b.id == targetId) {
            if (b.available) {
                std::cout << "Book is already available.\n" << std::flush;
                return;
            }
            b.available = true;
            std::cout << "Book returned successfully.\n" << std::flush;
            return;
        }
    }

    std::cout << "Book with ID " << targetId << " not found.\n" << std::flush;
}

int main() {
    std::vector<Book> books;
    int choice = -1;

    do {
        std::cout << "\n=== Library Manager ===\n"
                  << "1. Add a book\n"
                  << "2. Display all books\n"
                  << "3. Search book by ID\n"
                  << "4. Issue a book\n"
                  << "5. Return a book\n"
                  << "0. Exit\n"
                  << "Enter choice: " << std::flush;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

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
