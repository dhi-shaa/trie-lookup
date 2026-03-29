#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Text_Display.H>
#include <FL/Fl_Text_Buffer.H>
#include <fstream>
#include "Trie.hpp"

Trie trie;
Fl_Input *searchInput, *addInput, *deleteInput;
Fl_Text_Display *outputBox;
Fl_Text_Buffer *textBuffer;
const std::string DATA_FILE = "dataset.txt";

void updateOutput(const std::string &text) {
textBuffer->text(text.c_str());
}

void saveToFile() {
std::ofstream fout(DATA_FILE, std::ios::trunc);
if (!fout) return;
auto words = trie.prefixedWords("");
for (const auto &w : words) fout << w << "\n";
}

void loadFromFile() {
std::ifstream fin(DATA_FILE);
if (!fin) return;
std::string word;
while (std::getline(fin, word))
if (!word.empty()) trie.add(word);
}

void onSearchClicked(Fl_Widget*, void*) {
std::string pattern = searchInput->value();
if (pattern.empty()) {
updateOutput("Please enter a pattern.");
return;
}

auto matches = trie.wildcardMatches(pattern);
if (matches.empty()) {
    updateOutput("No matches found.");
    return;
}

std::string result = "Matches:\n";
for (const auto &word : matches)
    result += word + "\n";
updateOutput(result);

}

void onAddClicked(Fl_Widget*, void*) {
std::string word = addInput->value();
if (word.empty()) {
updateOutput("Please enter a word to add.");
return;
}
trie.add(word);
saveToFile();
updateOutput("Added word: " + word);
addInput->value("");
}

void onDeleteClicked(Fl_Widget*, void*) {
std::string word = deleteInput->value();
if (word.empty()) {
updateOutput("Please enter a word to delete.");
return;
}
if (trie.contains(word)) {
trie.remove(word);
saveToFile();
updateOutput("Deleted word: " + word);
} else {
updateOutput("Word not found: " + word);
}
deleteInput->value("");
}

void onClearClicked(Fl_Widget*, void*) {
trie.clear();
saveToFile();
updateOutput("All words cleared.");
}

int main(int argc, char **argv) {
loadFromFile();

Fl_Window window(500, 430, "Trie Wildcard Search GUI");

searchInput = new Fl_Input(120, 40, 200, 30, "Pattern:");
Fl_Button *searchBtn = new Fl_Button(340, 40, 100, 30, "Search");
searchBtn->callback(onSearchClicked);

addInput = new Fl_Input(120, 90, 200, 30, "Add Word:");
Fl_Button *addBtn = new Fl_Button(340, 90, 100, 30, "Add");
addBtn->callback(onAddClicked);

deleteInput = new Fl_Input(120, 140, 200, 30, "Delete Word:");
Fl_Button *delBtn = new Fl_Button(340, 140, 100, 30, "Delete");
delBtn->callback(onDeleteClicked);

Fl_Button *clearBtn = new Fl_Button(200, 190, 100, 30, "Clear All");
clearBtn->callback(onClearClicked);

// Scrollable output area with proper scrollbar
textBuffer = new Fl_Text_Buffer();
outputBox = new Fl_Text_Display(50, 240, 400, 150);
outputBox->buffer(textBuffer);
outputBox->textfont(FL_COURIER);
outputBox->textsize(13);

window.end();
window.show(argc, argv);
return Fl::run();

}
