#include "book.hpp"
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char** argv) {
    std::int32_t count;
    std::cout << "Количество книг: ";
    if (!(std::cin >> count) || count < 0) return 1;
    std::vector<BookInfo> books(count);
    for (auto& book : books) {
        std::cout << "Введите автора, название и издательство, каждое с новой строки:\n";
        std::cin >> std::ws;
        if (!std::cin.getline(book.author, sizeof book.author)
            || !std::cin.getline(book.title, sizeof book.title)
            || !std::cin.getline(book.publisher, sizeof book.publisher)) return 1;
        std::cout << "Год и количество страниц: ";
        if (!(std::cin >> book.year >> book.pages) || book.pages <= 0) return 1;
    }
    std::ofstream out(argc > 1 ? argv[1] : "MyBook.dat", std::ios::binary);
    out.write(reinterpret_cast<const char*>(&count), sizeof count);
    for (const auto& book : books)
        out.write(reinterpret_cast<const char*>(&book), sizeof book);
    out.close();
    if (!out) {
        std::cerr << "Ошибка записи файла\n";
        return 1;
    }
    std::cout << "Записано книг: " << count << '\n';
}
