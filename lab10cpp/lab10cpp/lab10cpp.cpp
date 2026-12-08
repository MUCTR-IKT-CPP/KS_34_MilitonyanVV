// lab10cpp.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>
#include <sstream>
#include <cctype>
#include <cmath>


/**
 * @brief Общий базовый класс ошибок работы с CSV.
 */
class CSVException : public std::runtime_error {
public:
    /**
     * @brief Создаёт исключение с описанием ошибки.
     * @param message Сообщение об ошибке.
     */
    CSVException(const std::string& message)
        : std::runtime_error(message) {
    }
};

/**
 * @brief Ошибка открытия файла, сохраняющая его имя.
 */
class FileOpenError : public CSVException {
private:
    std::string fileName_;

public:
    /**
     * @brief Создаёт ошибку открытия файла.
     * @param fileName Имя или путь к файлу.
     */
    FileOpenError(const std::string& fileName)
        : CSVException("Cannot open file: " + fileName),
        fileName_(fileName) {
    }

    /**
     * @brief Возвращает имя файла.
     * @return Константная ссылка на имя файла.
     */
    const std::string& file_name() const {
        return fileName_;
    }
};

/**
 * @brief Ошибка разбора CSV, сохраняющая сведения о проблемной строке.
 */
class ParsingError : public CSVException {
private:
    int lineNumber_;
    std::string lineContent_;

public:
    /**
     * @brief Создаёт ошибку разбора строки.
     * @param lineNumber Номер строки.
     * @param lineContent Содержимое строки.
     * @param description Описание ошибки.
     */
    ParsingError(int lineNumber, const std::string& lineContent,
        const std::string& description)
        : CSVException(description),
        lineNumber_(lineNumber),
        lineContent_(lineContent) {
    }

    /**
     * @brief Возвращает номер проблемной строки.
     * @return Номер строки.
     */
    int line_number() const {
        return lineNumber_;
    }

    /**
     * @brief Возвращает содержимое проблемной строки.
     * @return Константная ссылка на текст строки.
     */
    const std::string& line_content() const {
        return lineContent_;
    }
};

/**
 * @brief Ошибка выбора колонки, сохраняющая её номер и количество колонок.
 */
class InvalidColumnError : public CSVException {
private:
    int columnNumber_;
    std::size_t actualColumns_;

public:
    /**
     * @brief Создаёт ошибку выбора колонки.
     * @param columnNumber Запрошенный номер колонки.
     * @param actualColumns Реальное количество колонок.
     */
    InvalidColumnError(int columnNumber, std::size_t actualColumns)
        : CSVException(
            "Invalid column: " + std::to_string(columnNumber) +
            ", available columns: " + std::to_string(actualColumns)),
        columnNumber_(columnNumber),
        actualColumns_(actualColumns) {
    }

    /**
     * @brief Возвращает запрошенный номер колонки.
     * @return Номер колонки.
     */
    int column_number() const {
        return columnNumber_;
    }

    /**
     * @brief Возвращает реальное количество колонок.
     * @return Количество колонок.
     */
    std::size_t actual_columns() const {
        return actualColumns_;
    }
};


/**
 * @brief Читает числа выбранной колонки CSV-файла с разделителем ';'.
 * @param fileName Путь к файлу.
 * @param colNum Номер колонки, начиная с 1.
 * @return Вектор чисел выбранной колонки.
 */
std::vector<double> readCSV(const std::string& fileName, int colNum) {
    std::ifstream file;
    if (colNum < 1) {
        throw std::invalid_argument(
            "Column number must be at least 1 in " + fileName
        );
    }

    file.exceptions(std::ifstream::failbit | std::ifstream::badbit); 
    try {
        file.open(fileName);
    }
    catch (const std::ios_base::failure& error) {
        throw FileOpenError(fileName);
    }

    file.exceptions(std::ifstream::badbit);
    std::vector<double> result;
    std::string line;
    int lineNumber = 0;
    std::size_t expectedColumns = 0;

    try {
        while (std::getline(file, line)) {
            lineNumber++;

            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            if (line.empty()) {
                throw ParsingError(lineNumber, line, "Empty line in " + fileName);
            }

            std::istringstream rowStream(line);
            std::string field;
            std::vector<std::string> fields;

            while (std::getline(rowStream, field, ';')) {
                fields.push_back(field);
            }

            if (!line.empty() && line.back() == ';') {
                fields.push_back("");
            }

            if (lineNumber == 1) {
                expectedColumns = fields.size();
            }
            else if (fields.size() != expectedColumns) {
                throw ParsingError(lineNumber, line, "Wrong number of columns in " + fileName);
            }

            if (static_cast<std::size_t>(colNum) > fields.size()) {
                throw InvalidColumnError(colNum, fields.size());
            }

            const std::string& text = fields[colNum - 1];

            try {
                std::size_t position = 0;
                double value = std::stod(text, &position);

                while (position < text.size() &&
                    std::isspace(static_cast<unsigned char>(text[position]))) {
                    position++;
                }

                if (position != text.size() || !std::isfinite(value)) {
                    throw std::invalid_argument("Invalid numeric value");
                }

                result.push_back(value);
            }
            catch (const std::invalid_argument& error) {
                throw ParsingError(lineNumber, line,
                    "Invalid number in " + fileName +
                    ", column " + std::to_string(colNum) + ": " + text);
            }
            catch (const std::out_of_range& error) {
                throw ParsingError(lineNumber, line,
                    "Number is out of range in " + fileName +
                    ", column " + std::to_string(colNum) + ": " + text
                );
            }
        }
    }
    catch (const std::ios_base::failure& error) {
        throw CSVException("Cannot read file: " + fileName +
            " near line " + std::to_string(lineNumber + 1));
    }

    return result;
}

/**
 * @brief Вычисляет и выводит количество значений и их сумму.
 * @param fileName Путь к CSV-файлу.
 * @param colNum Номер колонки, начиная с 1.
 * @return Ничего.
 */
void generateReport(const std::string& fileName, int colNum) {
    std::vector<double> values = readCSV(fileName, colNum);

    if (values.empty()) {
        std::cout << "No data in file: " << fileName << '\n';
        return;
    }

    double sum = 0;

    for (double value : values) {
        double nextSum = sum + value;

        if (!std::isfinite(nextSum)) {
            throw CSVException("Sum is out of range in file: " + fileName);
        }

        sum = nextSum;
    }

    std::cout << "File: " << fileName << '\n';
    std::cout << "Column: " << colNum << '\n';
    std::cout << "Values count: " << values.size() << '\n';
    std::cout << "Sum: " << sum << '\n';
}

int main()
{
    std::string fileName = R"(C:\Users\User\OneDrive\Desktop\data.csv)";
    int colNum = 2;

    try {
        generateReport(fileName, colNum);
    }
    catch (const FileOpenError& error) {
        std::cout << "File error: " << error.what() << '\n';
        std::cout << "File: " << error.file_name() << '\n';
        return 1;
    }
    catch (const ParsingError& error) {
        std::cout << "Parsing error: " << error.what() << '\n';
        std::cout << "Line number: " << error.line_number() << '\n';
        std::cout << "Line content: [" << error.line_content() << "]\n";
        return 1;
    }
    catch (const InvalidColumnError& error) {
        std::cout << "Column error: " << error.what() << '\n';
        std::cout << "Requested column: " << error.column_number() << '\n';
        std::cout << "Available columns: " << error.actual_columns() << '\n';
        return 1;
    }
    catch (const CSVException& error) {
        std::cout << "CSV error: " << error.what() << '\n';
        return 1;
    }
    catch (const std::invalid_argument& error) {
        std::cout << "Argument error: " << error.what() << '\n';
        return 1;
    }
    catch (const std::exception& error) {
        std::cout << "Unexpected error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}