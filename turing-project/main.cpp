#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cmath>
using namespace std;

struct Transition {
    string old_state;
    string old_symbols;
    string new_symbols;
    string directions;
    string new_state;
};

struct TuringMachine {
    set<string> states;
    set<char> input_symbols;
    set<char> tape_symbols;
    string start_state;
    char blank_symbol;
    set<string> final_states;
    int num_tapes;
    vector<Transition> transitions;
};

class Tape {
public:
    map<int, char> cells;
    int head_pos;
    char blank;
    
    Tape(char blank_symbol) : head_pos(0), blank(blank_symbol) {}
    
    char read() {
        if (cells.find(head_pos) == cells.end()) {
            return blank;
        }
        return cells[head_pos];
    }
    
    void write(char symbol) {
        cells[head_pos] = symbol;
    }
    
    void move(char direction) {
        if (direction == 'l') head_pos--;
        else if (direction == 'r') head_pos++;
    }
    
    string get_content() {
        if (cells.empty()) return "";
        
        int left = 0, right = 0;
        bool found = false;
        
        for (auto& p : cells) {
            if (p.second != blank) {
                if (!found) {
                    left = right = p.first;
                    found = true;
                } else {
                    if (p.first < left) left = p.first;
                    if (p.first > right) right = p.first;
                }
            }
        }
        
        if (!found) return "";
        
        string result;
        for (int i = left; i <= right; i++) {
            if (cells.find(i) != cells.end()) {
                result += cells[i];
            } else {
                result += blank;
            }
        }
        return result;
    }
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

vector<string> parse_set(const string& content) {
    vector<string> result;
    string s = content;
    size_t start = s.find('{');
    size_t end = s.find('}');
    if (start != string::npos && end != string::npos) {
        s = s.substr(start + 1, end - start - 1);
    }
    
    stringstream ss(s);
    string item;
    while (getline(ss, item, ',')) {
        item = trim(item);
        if (!item.empty()) {
            result.push_back(item);
        }
    }
    return result;
}

TuringMachine parse_tm_file(const string& filename) {
    TuringMachine tm;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        exit(1);
    }
    
    string line;
    while (getline(file, line)) {
        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }
        line = trim(line);
        
        if (line.empty()) continue;
        
        if (line.substr(0, 4) == "#Q =") {
            vector<string> states = parse_set(line.substr(4));
            tm.states = set<string>(states.begin(), states.end());
        }
        else if (line.substr(0, 4) == "#S =") {
            vector<string> symbols = parse_set(line.substr(4));
            for (const auto& s : symbols) {
                if (s.length() == 1) {
                    tm.input_symbols.insert(s[0]);
                }
            }
        }
        else if (line.substr(0, 4) == "#G =") {
            vector<string> symbols = parse_set(line.substr(4));
            for (const auto& s : symbols) {
                if (s.length() == 1) {
                    tm.tape_symbols.insert(s[0]);
                }
            }
        }
        else if (line.substr(0, 5) == "#q0 =") {
            tm.start_state = trim(line.substr(5));
        }
        else if (line.substr(0, 4) == "#B =") {
            string blank_str = trim(line.substr(4));
            if (!blank_str.empty()) {
                tm.blank_symbol = blank_str[0];
            }
        }
        else if (line.substr(0, 4) == "#F =") {
            vector<string> finals = parse_set(line.substr(4));
            tm.final_states = set<string>(finals.begin(), finals.end());
        }
        else if (line.substr(0, 4) == "#N =") {
            tm.num_tapes = stoi(trim(line.substr(4)));
        }
        else if (line[0] != '#') {
            stringstream ss(line);
            Transition trans;
            ss >> trans.old_state >> trans.old_symbols >> trans.new_symbols 
               >> trans.directions >> trans.new_state;
            tm.transitions.push_back(trans);
        }
    }
    
    file.close();
    return tm;
}

pair<bool, int> check_input(const string& input, const set<char>& input_symbols) {
    for (size_t i = 0; i < input.length(); i++) {
        if (input_symbols.find(input[i]) == input_symbols.end()) {
            return {false, i};
        }
    }
    return {true, -1};
}

Transition* find_transition(const string& current_state, const vector<char>& current_symbols, 
                            vector<Transition>& transitions) {
    for (auto& trans : transitions) {
        if (trans.old_state != current_state) continue;
        if (trans.old_symbols.length() != current_symbols.size()) continue;
        
        bool match = true;
        for (size_t i = 0; i < current_symbols.size(); i++) {
            char old_sym = trans.old_symbols[i];
            char cur_sym = current_symbols[i];
            
            if (old_sym != '*' && old_sym != cur_sym) {
                match = false;
                break;
            }
            if (old_sym == '*' && cur_sym == '_') {
                match = false;
                break;
            }
        }
        
        if (match) return &trans;
    }
    return nullptr;
}

void print_step(int step, const string& state, vector<Tape>& tapes, char blank) {
    cout << "Step   : " << step << endl;
    cout << "State  : " << state << endl;
    
    for (size_t i = 0; i < tapes.size(); i++) {
        Tape& tape = tapes[i];
        
        int left_pos = tape.head_pos, right_pos = tape.head_pos;
        
        for (auto& p : tape.cells) {
            if (p.second != blank) {
                if (p.first < left_pos) left_pos = p.first;
                if (p.first > right_pos) right_pos = p.first;
            }
        }
        
        if (tape.head_pos < left_pos) left_pos = tape.head_pos;
        if (tape.head_pos > right_pos) right_pos = tape.head_pos;
        
        cout << "Index" << i << " :";
        for (int pos = left_pos; pos <= right_pos; pos++) {
            cout << " " << abs(pos);
        }
        cout << endl;
        
        cout << "Tape" << i << "  :";
        for (int pos = left_pos; pos <= right_pos; pos++) {
            char c = (tape.cells.find(pos) != tape.cells.end()) ? tape.cells[pos] : blank;
            if (c == blank) c = '_';
            cout << " " << c;
        }
        cout << endl;
        
        cout << "Head" << i << "  :";
        for (int pos = left_pos; pos <= right_pos; pos++) {
            if (pos == tape.head_pos) {
                cout << " ^";
            } else {
                int spaces = to_string(abs(pos)).length();
                for (int j = 0; j < spaces; j++) cout << " ";
            }
        }
        cout << endl;
    }
    
    cout << "---------------------------------------------" << endl;
}

string run_tm(TuringMachine& tm, const string& input, bool verbose) {
    vector<Tape> tapes;
    for (int i = 0; i < tm.num_tapes; i++) {
        tapes.push_back(Tape(tm.blank_symbol));
    }
    
    for (size_t i = 0; i < input.length(); i++) {
        tapes[0].cells[i] = input[i];
    }
    
    string current_state = tm.start_state;
    int step = 0;
    
    if (verbose) {
        print_step(step, current_state, tapes, tm.blank_symbol);
    }
    
    while (true) {
        vector<char> current_symbols;
        for (auto& tape : tapes) {
            current_symbols.push_back(tape.read());
        }
        
        Transition* trans = find_transition(current_state, current_symbols, tm.transitions);
        
        if (trans == nullptr) {
            break;
        }
        
        for (size_t i = 0; i < tapes.size(); i++) {
            char new_sym = trans->new_symbols[i];
            if (new_sym != '*') {
                tapes[i].write(new_sym);
            }
            tapes[i].move(trans->directions[i]);
        }
        
        current_state = trans->new_state;
        step++;
        
        if (verbose) {
            print_step(step, current_state, tapes, tm.blank_symbol);
        }
    }
    
    return tapes[0].get_content();
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        return 1;
    }
    
    bool verbose = false;
    string tm_file;
    string input;
    
    int arg_idx = 1;
    if (string(argv[1]) == "-v" || string(argv[1]) == "--verbose") {
        verbose = true;
        arg_idx = 2;
    }
    
    if (argc <= arg_idx + 1) {
        return 1;
    }
    
    tm_file = argv[arg_idx];
    input = argv[arg_idx + 1];
    
    TuringMachine tm = parse_tm_file(tm_file);
    
    auto check_result = check_input(input, tm.input_symbols);
    
    if (!check_result.first) {
        if (verbose) {
            cout << "Input: " << input << endl;
            cout << "==================== ERR ====================" << endl;
            cout << "error: '" << input[check_result.second] 
                 << "' was not declared in the set of input symbols" << endl;
            cout << "Input: " << input << endl;
            cout << "       ";
            for (int i = 0; i < check_result.second; i++) cout << " ";
            cout << "^" << endl;
            cout << "==================== END ====================" << endl;
        } else {
            cout << "illegal_input" << endl;
        }
        return 0;
    }
    
    if (verbose) {
        cout << "Input: " << input << endl;
        cout << "==================== RUN ====================" << endl;
    }
    
    string result = run_tm(tm, input, verbose);
    
    if (verbose) {
        cout << "Result: " << result << endl;
        cout << "==================== END ====================" << endl;
    } else {
        cout << result << endl;
    }
    
    return 0;
}
