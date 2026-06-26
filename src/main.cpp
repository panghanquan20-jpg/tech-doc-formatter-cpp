#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct FormatOptions {
    string bodyFont = "SimSun";
    int bodySize = 12;
    int lineSpacing = 18;
    string headingPrefix = "## ";
};

struct DocumentState {
    vector<string> originalLines;
    vector<string> formattedLines;
    FormatOptions options;
    bool loaded = false;
    bool formatted = false;
    bool changed = false;
};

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

string lowerCopy(string value) {
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });
    return value;
}

bool hasSupportedExtension(const string& path) {
    string lower = lowerCopy(path);
    return lower.size() >= 4 &&
           (lower.rfind(".txt") == lower.size() - 4 ||
            lower.rfind(".md") == lower.size() - 3 ||
            lower.rfind(".text") == lower.size() - 5);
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

vector<string> cleanLines(const vector<string>& inputLines) {
    vector<string> output;
    bool previousBlank = false;

    for (string line : inputLines) {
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

vector<string> applyFormatHeader(const vector<string>& lines, const FormatOptions& options) {
    vector<string> output;
    output.push_back("[Format]");
    output.push_back("Body font: " + options.bodyFont);
    output.push_back("Body size: " + to_string(options.bodySize));
    output.push_back("Fixed line spacing: " + to_string(options.lineSpacing) + " pt");
    output.push_back("");

    for (const string& line : lines) {
        if (looksLikeHeading(line) && !line.empty() && line[0] != '#' &&
            line.rfind(options.headingPrefix, 0) != 0) {
            output.push_back(options.headingPrefix + line);
        } else {
            output.push_back(line);
        }
    }

    return output;
}

bool loadDocument(const string& path, DocumentState& state) {
    if (!hasSupportedExtension(path)) {
        cout << "Error: unsupported file type. Please use .txt or .md files.\n";
        return false;
    }

    ifstream input(path);
    if (!input) {
        cout << "Error: cannot open file: " << path << "\n";
        return false;
    }

    vector<string> lines;
    string line;
    while (getline(input, line)) {
        lines.push_back(line);
    }

    state.originalLines = lines;
    state.formattedLines.clear();
    state.loaded = true;
    state.formatted = false;
    state.changed = false;

    cout << "Loaded " << lines.size() << " lines from " << path << "\n";
    return true;
}

void basicFormat(DocumentState& state) {
    if (!state.loaded) {
        cout << "Error: please read a document first.\n";
        return;
    }

    vector<string> cleaned = cleanLines(state.originalLines);
    state.formattedLines = applyFormatHeader(cleaned, state.options);
    state.formatted = true;
    state.changed = true;

    cout << "Basic formatting completed. Output lines: " << state.formattedLines.size() << "\n";
}

size_t countWords(const vector<string>& lines) {
    size_t count = 0;
    for (const string& line : lines) {
        istringstream iss(line);
        string word;
        while (iss >> word) {
            ++count;
        }
    }
    return count;
}

void configureFormat(DocumentState& state) {
    cout << "Body font [" << state.options.bodyFont << "]: ";
    string font;
    getline(cin, font);
    if (!trim(font).empty()) {
        state.options.bodyFont = trim(font);
    }

    cout << "Body size [" << state.options.bodySize << "]: ";
    string sizeText;
    getline(cin, sizeText);
    if (!trim(sizeText).empty()) {
        int size = stoi(sizeText);
        if (size < 8 || size > 72) {
            cout << "Error: body size must be between 8 and 72.\n";
            return;
        }
        state.options.bodySize = size;
    }

    cout << "Line spacing pt [" << state.options.lineSpacing << "]: ";
    string spacingText;
    getline(cin, spacingText);
    if (!trim(spacingText).empty()) {
        int spacing = stoi(spacingText);
        if (spacing < 10 || spacing > 60) {
            cout << "Error: line spacing must be between 10 and 60.\n";
            return;
        }
        state.options.lineSpacing = spacing;
    }

    cout << "Heading prefix [" << state.options.headingPrefix << "]: ";
    string prefix;
    getline(cin, prefix);
    if (!prefix.empty()) {
        state.options.headingPrefix = prefix;
    }

    if (state.loaded) {
        basicFormat(state);
    }

    cout << "Custom format settings updated.\n";
}

void advancedMenu(DocumentState& state) {
    while (true) {
        cout << "\nAdvanced Custom Operations\n";
        cout << "1. Count words\n";
        cout << "2. Customize body and heading format\n";
        cout << "3. Return to main menu\n";
        cout << "Please select: ";

        string choice;
        getline(cin, choice);

        if (choice == "1") {
            if (!state.loaded) {
                cout << "Error: please read a document first.\n";
                continue;
            }
            const vector<string>& lines = state.formatted ? state.formattedLines : state.originalLines;
            cout << "Word count: " << countWords(lines) << "\n";
        } else if (choice == "2") {
            try {
                configureFormat(state);
            } catch (const exception&) {
                cout << "Error: invalid format parameter.\n";
            }
        } else if (choice == "3") {
            return;
        } else {
            cout << "Error: invalid menu option.\n";
        }
    }
}

bool saveDocument(const string& path, DocumentState& state) {
    if (!state.loaded) {
        cout << "Error: no document loaded.\n";
        return false;
    }

    const vector<string>& lines = state.formatted ? state.formattedLines : state.originalLines;
    ofstream output(path);
    if (!output) {
        cout << "Error: cannot create output file: " << path << "\n";
        return false;
    }

    for (size_t i = 0; i < lines.size(); ++i) {
        output << lines[i];
        if (i + 1 < lines.size()) {
            output << '\n';
        }
    }

    state.changed = false;
    cout << "Saved document to: " << path << "\n";
    return true;
}

void printMainMenu() {
    cout << "\n=================================\n";
    cout << "Welcome to Document Formatter\n";
    cout << "=================================\n";
    cout << "1. Read document file\n";
    cout << "2. Basic format and cleanup\n";
    cout << "3. Advanced custom operations\n";
    cout << "4. Save formatted document\n";
    cout << "5. Exit system\n";
    cout << "Please select: ";
}

int runInteractive() {
    DocumentState state;

    while (true) {
        printMainMenu();
        string choice;
        getline(cin, choice);

        if (choice == "1") {
            cout << "Input file path: ";
            string path;
            getline(cin, path);
            loadDocument(trim(path), state);
        } else if (choice == "2") {
            basicFormat(state);
        } else if (choice == "3") {
            advancedMenu(state);
        } else if (choice == "4") {
            cout << "Output file path: ";
            string path;
            getline(cin, path);
            saveDocument(trim(path), state);
        } else if (choice == "5") {
            if (state.changed) {
                cout << "Unsaved changes exist. Save before exit? (y/n): ";
                string answer;
                getline(cin, answer);
                if (answer == "y" || answer == "Y") {
                    cout << "Output file path: ";
                    string path;
                    getline(cin, path);
                    if (!saveDocument(trim(path), state)) {
                        continue;
                    }
                }
            }
            cout << "System exited.\n";
            return 0;
        } else {
            cout << "Error: invalid menu option.\n";
        }
    }
}

int runCommandLine(char* argv[]) {
    DocumentState state;
    if (!loadDocument(argv[1], state)) {
        return 2;
    }
    basicFormat(state);
    if (!saveDocument(argv[2], state)) {
        return 3;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        return runInteractive();
    }

    if (argc == 3) {
        return runCommandLine(argv);
    }

    cerr << "Usage: doc_formatter [input_file output_file]\n";
    return 1;
}
