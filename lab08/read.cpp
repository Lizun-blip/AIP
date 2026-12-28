#include "book.hpp"
#include <cstring>
#include <forward_list>
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    std::ifstream in(argc > 1 ? argv[1] : "MyBook.dat", std::ios::binary);
    std::int32_t count;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof count) || count < 0) {
        std::cerr << "Не удалось прочитать заголовок каталога\n";
        return 1;
    }
    std::forward_list<BookInfo> books;
    auto tail = books.before_begin();
    for (int i = 0; i < count; ++i) {
        BookInfo book;
        if (!in.read(reinterpret_cast<char*>(&book), sizeof book)
            || !std::memchr(book.author, 0, sizeof book.author)
            || !std::memchr(book.title, 0, sizeof book.title)
            || !std::memchr(book.publisher, 0, sizeof book.publisher)) {
            std::cerr << "Повреждена запись книги " << i + 1 << '\n';
            return 1;
        }
        tail = books.insert_after(tail, book);
    }
    for (const auto& book : books)
        std::cout << book.author << ". " << book.title << ". " << book.publisher
                  << ", " << book.year << ". — " << book.pages << " с.\n";
}
