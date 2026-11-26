#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Node {
    string page;
    Node* prev;
    Node* next;

    Node(const string& value) : page(value), prev(nullptr), next(nullptr) {}
};

class BrowserHistory {
private:
    Node* head;
    Node* tail;
    Node* current;

    void clearForwardHistory() {
        if (current == nullptr) {
            return;
        }

        Node* node = current->next;
        current->next = nullptr;
        tail = current;

        while (node != nullptr) {
            Node* nextNode = node->next;
            delete node;
            node = nextNode;
        }
    }

public:
    BrowserHistory() : head(nullptr), tail(nullptr), current(nullptr) {}

    ~BrowserHistory() {
        clearHistory();
    }

    void visitPage(const string& page) {
        if (page.empty()) {
            cout << "Page name or URL cannot be empty.\n";
            return;
        }

        clearForwardHistory();

        Node* newNode = new Node(page);

        if (current == nullptr) {
            head = tail = current = newNode;
        } else {
            newNode->prev = current;
            current->next = newNode;
            current = tail = newNode;
        }

        cout << "Visited: " << page << '\n';
    }

    void goBack() {
        if (current == nullptr || current->prev == nullptr) {
            cout << "No previous page available.\n";
            return;
        }

        current = current->prev;
        cout << "Current page: " << current->page << '\n';
    }

    void goForward() {
        if (current == nullptr || current->next == nullptr) {
            cout << "No forward page available.\n";
            return;
        }

        current = current->next;
        cout << "Current page: " << current->page << '\n';
    }

    void showCurrentPage() const {
        if (current == nullptr) {
            cout << "No page is currently open.\n";
            return;
        }

        cout << "Current page: " << current->page << '\n';
    }

    void searchHistory(const string& page) const {
        Node* temp = head;
        bool found = false;

        while (temp != nullptr) {
            if (temp->page == page) {
                cout << "Page found in browsing history: " << temp->page;
                if (temp == current) {
                    cout << " (current page)";
                }
                cout << '\n';
                found = true;
            }
            temp = temp->next;
        }

        if (!found) {
            cout << "Page not found in browsing history.\n";
        }
    }

    void displayHistory() const {
        if (head == nullptr) {
            cout << "Browsing history is empty.\n";
            return;
        }

        cout << "\nBrowsing History:\n";
        Node* temp = head;
        int position = 1;

        while (temp != nullptr) {
            cout << position << ". " << temp->page;
            if (temp == current) {
                cout << "  <-- Current Page";
            }
            cout << '\n';
            temp = temp->next;
            ++position;
        }
    }

    void clearHistory() {
        Node* temp = head;

        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }

        head = tail = current = nullptr;
    }
};

int main() {
    BrowserHistory browser;
    int choice;
    string page;

    while (true) {
        cout << "\n===== Browser History Simulator =====\n";
        cout << "1. Visit Page\n";
        cout << "2. Back\n";
        cout << "3. Forward\n";
        cout << "4. Current Page\n";
        cout << "5. Search History\n";
        cout << "6. Display History\n";
        cout << "7. Clear History\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                cout << "Enter webpage URL or name: ";
                getline(cin, page);
                browser.visitPage(page);
                break;
            case 2:
                browser.goBack();
                break;
            case 3:
                browser.goForward();
                break;
            case 4:
                browser.showCurrentPage();
                break;
            case 5:
                cout << "Enter webpage to search: ";
                getline(cin, page);
                browser.searchHistory(page);
                break;
            case 6:
                browser.displayHistory();
                break;
            case 7:
                browser.clearHistory();
                cout << "Browsing history cleared.\n";
                break;
            case 0:
                cout << "Exiting Browser History Simulator.\n";
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
