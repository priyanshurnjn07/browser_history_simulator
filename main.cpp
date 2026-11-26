#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string url;
    Node* prev;
    Node* next;

    Node(string u) {
        url = u;
        prev = NULL;
        next = NULL;
    }
};

class BrowserHistory {
private:
    Node* head;
    Node* tail;
    Node* current;

public:
    BrowserHistory() {
        head = NULL;
        tail = NULL;
        current = NULL;
    }

    void visitPage(string url) {
        Node* newNode = new Node(url);

        if (current == NULL) {
            head = tail = current = newNode;
        }
        else {
            Node* temp = current->next;

            while (temp != NULL) {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }

            current->next = NULL;
            tail = current;

            newNode->prev = current;
            current->next = newNode;

            current = newNode;
            tail = newNode;
        }

        cout << "Page visited: " << url << endl;
    }

    void goBack() {
        if (current == NULL || current->prev == NULL) {
            cout << "No previous page available." << endl;
        }
        else {
            current = current->prev;
            cout << "Current Page: " << current->url << endl;
        }
    }

    void goForward() {
        if (current == NULL || current->next == NULL) {
            cout << "No forward page available." << endl;
        }
        else {
            current = current->next;
            cout << "Current Page: " << current->url << endl;
        }
    }

    void showCurrentPage() {
        if (current == NULL) {
            cout << "No page is currently open." << endl;
        }
        else {
            cout << "Current Page: " << current->url << endl;
        }
    }

    void searchHistory(string url) {
        Node* temp = head;
        bool found = false;

        while (temp != NULL) {
            if (temp->url.find(url) != string::npos) {
                cout << "Found: " << temp->url << endl;
                found = true;
            }
            temp = temp->next;
        }

        if (!found) {
            cout << "Page not found in history." << endl;
        }
    }

    void displayHistory() {
        if (head == NULL) {
            cout << "History is empty." << endl;
            return;
        }

        Node* temp = head;

        cout << "\nBrowser History:\n";

        while (temp != NULL) {
            cout << temp->url;

            if (temp == current) {
                cout << " <-- Current Page";
            }

            cout << endl;
            temp = temp->next;
        }
    }

    void clearHistory() {
        Node* temp = head;

        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }

        head = NULL;
        tail = NULL;
        current = NULL;

        cout << "Browser history cleared." << endl;
    }

    ~BrowserHistory() {
        clearHistory();
    }
};

int main() {
    BrowserHistory browser;
    int choice;
    string url;

    do {
        cout << "\n===== BROWSER HISTORY SIMULATOR =====\n";
        cout << "1. Visit Page\n";
        cout << "2. Back\n";
        cout << "3. Forward\n";
        cout << "4. Current Page\n";
        cout << "5. Search History\n";
        cout << "6. Display History\n";
        cout << "7. Clear History\n";
        cout << "8. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Enter URL: ";
            getline(cin, url);
            browser.visitPage(url);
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
            cout << "Enter URL to search: ";
            getline(cin, url);
            browser.searchHistory(url);
            break;

        case 6:
            browser.displayHistory();
            break;

        case 7:
            browser.clearHistory();
            break;

        case 8:
            cout << "Exiting Browser History Simulator." << endl;
            break;

        default:
            cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 8);

    return 0;
}
