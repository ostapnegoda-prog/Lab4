#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Record {
    std::string name;
    int glasses;
};

using Collection = std::vector<Record>;

const std::string FILE_NAME = "variant16_drinks.txt";
const int MIN_GLASSES = 0;
const int MAX_GLASSES = 25;
const std::size_t MAX_NAME_BYTES = 60;
const std::size_t MAX_RECORDS = 30;

std::string trimSpaces(const std::string& text) {
    const std::size_t first = text.find_first_not_of(' ');
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(' ');
    return text.substr(first, last - first + 1);
}

bool parseInteger(const std::string& text, int& value) {
    std::istringstream input(text);
    int parsed = 0;
    if (!(input >> parsed)) {
        return false;
    }
    input >> std::ws;
    if (!input.eof()) {
        return false;
    }
    value = parsed;
    return true;
}

bool validName(const std::string& name) {
    return !name.empty() && name.size() <= MAX_NAME_BYTES &&
           name.find('\n') == std::string::npos &&
           name.find('\r') == std::string::npos;
}

bool validRecord(const Record& record) {
    return validName(record.name) && record.name == trimSpaces(record.name) &&
           record.glasses >= MIN_GLASSES && record.glasses <= MAX_GLASSES;
}

bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput ended. Program is closing without automatic save.\n";
        return false;
    }
    if (std::cin.eof()) {
        std::cout << "\nInput ended. Program is closing without automatic save.\n";
        return false;
    }
    return true;
}

bool readNewRecord(Record& record) {
    std::string name;
    if (!readLine("Nazva zapysu (1..60 baitiv): ", name)) {
        return false;
    }
    name = trimSpaces(name);
    if (!validName(name)) {
        std::cout << "Nazva mae mistyty 1..60 baitiv pislya trim bez CR/LF.\n";
        return false;
    }

    std::string numberLine;
    if (!readLine("Kilkist sklyanok (0..25): ", numberLine)) {
        return false;
    }
    int glasses = 0;
    if (!parseInteger(numberLine, glasses) || glasses < MIN_GLASSES || glasses > MAX_GLASSES) {
        std::cout << "Vvedit odne tsile chyslo vid 0 do 25. Zapys ne zmineno.\n";
        return false;
    }

    record = {name, glasses};
    return true;
}

void printCollection(const Collection& records) {
    if (records.empty()) {
        std::cout << "Kolektsiya porozhnya.\n";
        return;
    }
    for (std::size_t i = 0; i < records.size(); ++i) {
        std::cout << (i + 1) << ". " << records[i].name
                  << " - glasses: " << records[i].glasses << '\n';
    }
}

void addRecord(Collection& records) {
    if (records.size() >= MAX_RECORDS) {
        std::cout << "Kolektsiya vzhe mae 30 zapysiv.\n";
        return;
    }
    Record candidate;
    if (readNewRecord(candidate)) {
        records.push_back(candidate);
        std::cout << "Zapys dodano.\n";
    }
}

void searchRecords(const Collection& records) {
    std::string query;
    if (!readLine("Poshukovyi zapyt (rehistrozalezhnyi): ", query)) {
        return;
    }
    query = trimSpaces(query);
    if (query.empty()) {
        std::cout << "Poshukovyi zapyt ne mozhe buty porozhnim.\n";
        return;
    }

    bool found = false;
    for (std::size_t i = 0; i < records.size(); ++i) {
        if (records[i].name.find(query) != std::string::npos) {
            std::cout << (i + 1) << ". " << records[i].name
                      << " - glasses: " << records[i].glasses << '\n';
            found = true;
        }
    }
    if (!found) {
        std::cout << "Zbihiv nemae.\n";
    }
}

void editRecord(Collection& records) {
    if (records.empty()) {
        std::cout << "Kolektsiya porozhnya.\n";
        return;
    }
    std::string numberLine;
    if (!readLine("Nomer zapysu (1.." + std::to_string(records.size()) + "): ", numberLine)) {
        return;
    }
    int number = 0;
    if (!parseInteger(numberLine, number) || number < 1 ||
        static_cast<std::size_t>(number) > records.size()) {
        std::cout << "Takoho nomera nemae. Zapys ne zmineno.\n";
        return;
    }

    Record candidate;
    if (!readNewRecord(candidate)) {
        return;
    }
    records[static_cast<std::size_t>(number - 1)] = candidate;
    std::cout << "Zapys " << number << " onovleno.\n";
}

bool readFileInteger(const std::string& line, int& value) {
    return parseInteger(line, value);
}

bool loadRecords(Collection& records) {
    std::ifstream input(FILE_NAME);
    if (!input) {
        std::cout << "Ne vdalosya vidkryty " << FILE_NAME << ". Kolektsiya bez zmin.\n";
        return false;
    }

    std::string line;
    if (!std::getline(input, line)) {
        std::cout << "Fail porozhniy abo ne chytayetsya. Kolektsiya bez zmin.\n";
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    int count = 0;
    if (!readFileInteger(line, count) || count < 0 ||
        static_cast<std::size_t>(count) > MAX_RECORDS) {
        std::cout << "Nekorektna kilkist zapysiv. Kolektsiya bez zmin.\n";
        return false;
    }

    Collection candidate;
    for (int i = 0; i < count; ++i) {
        std::string nameLine;
        std::string glassesLine;
        if (!std::getline(input, nameLine) || !std::getline(input, glassesLine)) {
            std::cout << "Fail nepovnyi. Kolektsiya bez zmin.\n";
            return false;
        }
        if (!nameLine.empty() && nameLine.back() == '\r') {
            nameLine.pop_back();
        }
        if (!glassesLine.empty() && glassesLine.back() == '\r') {
            glassesLine.pop_back();
        }
        nameLine = trimSpaces(nameLine);
        int glasses = 0;
        Record record{nameLine, 0};
        if (!validName(record.name) || !readFileInteger(glassesLine, glasses) ||
            glasses < MIN_GLASSES || glasses > MAX_GLASSES) {
            std::cout << "Nekorektnyi zapys u faili. Kolektsiya bez zmin.\n";
            return false;
        }
        record.glasses = glasses;
        candidate.push_back(record);
    }

    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            std::cout << "Zayvyi vmisti u faili. Kolektsiya bez zmin.\n";
            return false;
        }
    }
    if (input.bad() || !input.eof()) {
        std::cout << "Pomylka chytannya. Kolektsiya bez zmin.\n";
        return false;
    }

    records = candidate;
    std::cout << "Zavantazheno " << records.size() << " zapysiv.\n";
    return true;
}

bool saveRecords(const Collection& records) {
    if (records.size() > MAX_RECORDS) {
        std::cout << "Zabagato zapysiv; fail ne vidkryto.\n";
        return false;
    }
    for (const Record& record : records) {
        if (!validRecord(record)) {
            std::cout << "Ye nekorektnyi zapys; fail ne vidkryto.\n";
            return false;
        }
    }

    std::ofstream output(FILE_NAME);
    if (!output) {
        std::cout << "Ne vdalosya vidkryty " << FILE_NAME << " dlya zapysu.\n";
        return false;
    }
    output << records.size() << '\n';
    for (const Record& record : records) {
        output << record.name << '\n' << record.glasses << '\n';
    }
    output.close();
    if (!output) {
        std::cout << "Pomylka zapysu. Perevirte fail pered povtornym vykorystannyam.\n";
        return false;
    }
    std::cout << "Zberezheno " << records.size() << " zapysiv u " << FILE_NAME << ".\n";
    return true;
}

void printMenu() {
    std::cout << "\n=== Pytnyi rezhym (LR4, v16) ===\n"
              << "0 - Vykhid\n1 - Dodaty\n2 - Perehlyanuty\n3 - Poshuk vsikh zbihiv\n"
              << "4 - Redaguvaty odyn zapys\n5 - Zavantazhyty\n6 - Zberegty\n";
}

int main() {
    Collection records;
    bool running = true;
    while (running) {
        printMenu();
        std::string commandLine;
        if (!readLine("Vybir: ", commandLine)) {
            break;
        }
        int command = -1;
        if (!parseInteger(commandLine, command) || command < 0 || command > 6) {
            std::cout << "Oberit punkt menyu vid 0 do 6.\n";
            continue;
        }

        switch (command) {
        case 0: running = false; break;
        case 1: addRecord(records); break;
        case 2: printCollection(records); break;
        case 3: searchRecords(records); break;
        case 4: editRecord(records); break;
        case 5: loadRecords(records); break;
        case 6: saveRecords(records); break;
        }
        if (std::cin.eof()) {
            running = false;
        }
    }
    std::cout << "Do pobachennya. Nezberezheni zminy ne zberihayutsya avtomatychno.\n";
    return 0;
}