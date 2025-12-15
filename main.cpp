#include <iostream>
#include <iomanip>
#include <windows.h>
#include "SearchEngine.h"
using namespace std;

// Function to set console color
void SetColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// Function to clear screen
void ClearScreen() {
    system("cls");
}

// Function to draw header
void DrawHeader() {
    SetColor(11); // Light Cyan
    cout << "==========================================================\n";
    cout << "                 MINI SEARCH ENGINE v2.0\n";
    cout << "           ===============================\n";
    cout << "==========================================================\n";
    SetColor(7); // White
}

// Function to draw menu
void DrawMenu() {
    SetColor(10); // Green
    cout << "\n----------------------------------------\n";
    cout << "             MAIN MENU\n";
    cout << "----------------------------------------\n";
    cout << "  1. Search Database\n";
    cout << "  2. View All Topics\n";
    cout << "  3. Auto-complete Test\n";
    cout << "  4. Search Statistics\n";
    cout << "  5. Exit Program\n";
    cout << "----------------------------------------\n";
    cout << "\nEnter your choice (1-5): ";
    SetColor(15); // Bright White
}

// Function to display search box
void DrawSearchBox() {
    SetColor(14); // Yellow
    cout << "\n----------------------------------------\n";
    cout << "           SEARCH QUERY\n";
    cout << "----------------------------------------\n";
    cout << "  Enter what you want to search:\n";
    cout << "\n  >> ";
    SetColor(15); // Bright White
}

// Function to display results beautifully
void DisplayResults(const vector<SearchResult>& results, const string& query) {
    if(results.empty()) {
        SetColor(12); // Red
        cout << "\n----------------------------------------\n";
        cout << "         NO RESULTS FOUND\n";
        cout << "----------------------------------------\n";
        cout << "  No matches found for: \"" << query << "\"\n";
        cout << "  Try:\n";
        cout << "  • Different keywords\n";
        cout << "  • Broader search terms\n";
        cout << "  • Check spelling\n";
        cout << "----------------------------------------\n";
        SetColor(7);
        return;
    }

    SetColor(13); // Magenta
    cout << "\n----------------------------------------\n";
    cout << "     SEARCH RESULTS (" << results.size() << " found)\n";
    cout << "----------------------------------------\n";
    SetColor(7);

    for(size_t i = 0; i < results.size() && i < 10; i++) {
        // Result header
        SetColor(11); // Light Cyan
        cout << "RESULT #" << (i+1) << " ";
        cout << string(30, '-') << "\n";

        // Title
        SetColor(10); // Green
        cout << "Title:    ";
        SetColor(15); // Bright White
        cout << results[i].title << "\n";

        // Score
        SetColor(10);
        cout << "Score:    ";
        SetColor(14); // Yellow
        cout << fixed << setprecision(2) << results[i].score << " / 10\n";

        // Snippet
        SetColor(10);
        cout << "Preview:  ";
        SetColor(7); // White
        cout << results[i].snippet << "\n\n";
    }

    SetColor(13); // Magenta
    cout << "----------------------------------------\n";

    if(results.size() > 10) {
        SetColor(12); // Red
        cout << "\n  Showing top 10 of " << results.size() << " results\n";
    }
    SetColor(7);
}

// Function to display all topics
void DisplayAllTopics() {
    SetColor(11);
    cout << "\n----------------------------------------\n";
    cout << "      AVAILABLE TOPICS (100+)\n";
    cout << "----------------------------------------\n";
    SetColor(7);

    // Categories
    string categories[8] = {
        "• Artificial Intelligence & Machine Learning",
        "• Web & Mobile Development",
        "• Data Science & Big Data",
        "• Cloud Computing & DevOps",
        "• Cybersecurity & Blockchain",
        "• Programming Languages",
        "• Business & Technology",
        "• Science & Environment"
    };

    for(int i = 0; i < 8; i++) {
        SetColor(10 + (i % 6));
        cout << categories[i] << "\n";
    }

    SetColor(11);
    cout << "\n----------------------------------------\n";
    SetColor(14);
    cout << "Example searches:\n";
    cout << "• artificial intelligence\n";
    cout << "• machine learning algorithms\n";
    cout << "• web development frameworks\n";
    cout << "• cloud computing services\n";
    cout << "• cybersecurity threats\n";
    cout << "----------------------------------------\n";
    SetColor(7);
}

// Function for auto-complete test
void AutoCompleteTest(SearchEngine& engine) {
    string prefix;

    SetColor(14);
    cout << "\n----------------------------------------\n";
    cout << "         AUTO-COMPLETE TEST\n";
    cout << "----------------------------------------\n";
    SetColor(7);

    cout << "Enter prefix (e.g., 'art', 'mac', 'web'):\n\n";
    cout << ">> ";
    SetColor(15);
    getline(cin, prefix);
    SetColor(7);

    if(prefix.empty()) {
        SetColor(12);
        cout << "Error: Prefix cannot be empty!\n";
        SetColor(7);
        cout << "----------------------------------------\n";
        return;
    }

    vector<string> suggestions = engine.autoComplete(prefix);

    SetColor(11);
    cout << "\n----------------------------------------\n";
    cout << "Suggestions for \"" << prefix << "\":\n";
    cout << "----------------------------------------\n";
    SetColor(7);

    if(suggestions.empty()) {
        SetColor(12);
        cout << "No suggestions found.\n";
        SetColor(7);
    } else {
        for(size_t i = 0; i < suggestions.size() && i < 15; i++) {
            cout << "• " << suggestions[i] << "\n";
        }
    }

    SetColor(11);
    cout << "----------------------------------------\n";
    SetColor(7);
}

// Function to show search tips
void ShowSearchTips() {
    SetColor(14);
    cout << "\n----------------------------------------\n";
    cout << "         SEARCH TIPS & TRICKS\n";
    cout << "----------------------------------------\n";
    SetColor(7);

    string tips[5] = {
        "1. Use specific keywords for better results",
        "2. Try related terms if no results found",
        "3. Check spelling of technical terms",
        "4. Use multiple words for precise search",
        "5. Try both singular and plural forms"
    };

    for(int i = 0; i < 5; i++) {
        SetColor(10 + i);
        cout << tips[i] << "\n";
    }

    SetColor(14);
    cout << "----------------------------------------\n";
    SetColor(7);
}

// Main function
int main() {
    SearchEngine engine;

    // Set console title
    SetConsoleTitle("Google-like Search Engine v2.0");

    ClearScreen();
    DrawHeader();

    SetColor(13);
    cout << "\n  Loading knowledge database... ";
    SetColor(7);

    engine.loadFromFile("data.txt");

    SetColor(10);
    cout << "COMPLETE!\n";
    SetColor(7);

    Sleep(1500);

    int choice;
    string query;
    int searchCount = 0;

    while(true) {
        ClearScreen();
        DrawHeader();
        ShowSearchTips();
        DrawMenu();

        cin >> choice;
        cin.ignore(); // Clear newline

        switch(choice) {
            case 1: { // Search Database - ADDED BRACES HERE
                ClearScreen();
                DrawHeader();
                DrawSearchBox();

                getline(cin, query);

                if(query.empty()) {
                    SetColor(12);
                    cout << "\n  Error: Query cannot be empty!\n";
                    SetColor(7);
                    system("pause");
                    break;
                }

                searchCount++;

                SetColor(13);
                cout << "\n  Searching for: \"" << query << "\"\n";
                cout << "  Please wait...\n\n";
                SetColor(7);

                // Perform search
                vector<SearchResult> results = engine.search(query);

                // Display results
                DisplayResults(results, query);

                cout << "\n  ";
                SetColor(8);
                system("pause");
                break;
            }

            case 2: { // View All Topics - ADDED BRACES HERE
                ClearScreen();
                DrawHeader();
                DisplayAllTopics();

                cout << "\n  ";
                SetColor(8);
                system("pause");
                break;
            }

            case 3: { // Auto-complete Test - ADDED BRACES HERE
                ClearScreen();
                DrawHeader();
                AutoCompleteTest(engine);

                cout << "\n  ";
                SetColor(8);
                system("pause");
                break;
            }

            case 4: { // Search Statistics - ADDED BRACES HERE
                ClearScreen();
                DrawHeader();

                SetColor(11);
                cout << "\n----------------------------------------\n";
                cout << "         SEARCH STATISTICS\n";
                cout << "----------------------------------------\n";
                SetColor(7);

                cout << "Total searches performed: " << searchCount << "\n";
                cout << "Database size: 100+ topics\n";
                cout << "Features available:\n";
                cout << "• Smart relevance scoring\n";
                cout << "• Auto-complete suggestions\n";
                cout << "• Phrase matching\n";
                cout << "• Snippet generation\n";

                SetColor(11);
                cout << "----------------------------------------\n";
                SetColor(7);

                cout << "\n  ";
                SetColor(8);
                system("pause");
                break;
            }

            case 5: { // Exit - ADDED BRACES HERE
                ClearScreen();
                DrawHeader();

                SetColor(10);
                cout << "\n----------------------------------------\n";
                cout << "          THANK YOU!\n";
                cout << "----------------------------------------\n";
                cout << "Thank you for using My Search Engine!\n\n";
                cout << "Total searches performed: " << searchCount << "\n\n";
                cout << "Goodbye! See you next time.\n";
                cout << "----------------------------------------\n";
                SetColor(7);

                Sleep(2000);
                return 0;
            }

            default: {
                SetColor(12);
                cout << "\n  Invalid choice! Please enter 1-5.\n";
                SetColor(7);
                system("pause");
            }
        }
    }

    return 0;
}
