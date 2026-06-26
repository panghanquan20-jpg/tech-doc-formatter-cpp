#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string trim(const string& text) {
    size_t begin = 0;
    while (begin < text.size() && isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }

    size_t end = text.size();
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return text.substr(begin, end - begin);
}

string collapseSpaces(const string& text) {
    string result;
    bool inSpace = false;

    for (unsigned char ch : text) {
        if (ch == ' ' || ch == '\t') {
            if (!inSpace) {
                result.push_back(' ');
                inSpace = true;
            }
        } else {
            result.push_back(static_cast<char>(ch));
            inSpace = false;
        }
    }

    return result;
}

bool looksLikeHeading(const string& line) {
    if (line.empty()) {
        return false;
    }

    if (line[0] == '#') {
        return true;
    }

    size_t i = 0;
    while (i < line.size() && isdigit(static_cast<unsigned char>(line[i]))) {
        ++i;
    }

    return i > 0 && i + 1 < line.size() && line[i] == '.' && line[i + 1] == ' ';
}

vector<string> formatLines(istream& input) {
    vector<string> output;
    string line;
    bool previousBlank = false;

    while (getline(input, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        string cleaned = collapseSpaces(trim(line));

        if (cleaned.empty()) {
            if (!output.empty() && !previousBlank) {
                output.push_back("");
                previousBlank = true;
            }
            continue;
        }

        if (looksLikeHeading(cleaned) && !output.empty() && !previousBlank) {
            output.push_back("");
        }

        output.push_back(cleaned);
        previousBlank = false;
    }

    while (!output.empty() && output.back().empty()) {
        output.pop_back();
    }

    return output;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: doc_formatter <input_file> <output_file>\n";
        return 1;
    }

    ifstream input(argv[1]);
    if (!input) {
        cerr << "Error: cannot open input file: " << argv[1] << "\n";
        return 2;
    }

    ofstream output(argv[2]);
    if (!output) {
        cerr << "Error: cannot create output file: " << argv[2] << "\n";
        return 3;
    }

    vector<string> lines = formatLines(input);
    for (size_t i = 0; i < lines.size(); ++i) {
        output << lines[i];
        if (i + 1 < lines.size()) {
            output << '\n';
        }
    }

    cout << "Formatted file written to: " << argv[2] << "\n";
    cout << "Total output lines: " << lines.size() << "\n";
    return 0;
}
