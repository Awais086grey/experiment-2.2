#include <iostream>
using namespace std;

struct Song
{
    int id;
    char title[50];
    char artist[50];
    int duration;
    Song *prev;
    Song *next;
};

Song *head = NULL;
Song *current = NULL;

void addSong()
{
    Song *newSong = new Song;

    cout << "Enter Song ID: ";
    cin >> newSong->id;

    cout << "Enter Title: ";
    cin.ignore();
    cin.getline(newSong->title, 50);

    cout << "Enter Artist: ";
    cin.getline(newSong->artist, 50);

    cout << "Enter Duration (seconds): ";
    cin >> newSong->duration;

    newSong->prev = NULL;
    newSong->next = head;

    if (head != NULL)
        head->prev = newSong;

    head = newSong;

    if (current == NULL)
        current = head;

    cout << "Song added.\n";
}

Song* findSong()
{
    Song *temp = head;
    int choice;

    cout << "Search by\n";
    cout << "1. Title\n";
    cout << "2. Artist\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        char name[50];
        cout << "Enter Title: ";
        cin.ignore();
        cin.getline(name, 50);

        while (temp != NULL)
        {
            int i = 0;
            while (temp->title[i] == name[i] && name[i] != '\0')
                i++;

            if (temp->title[i] == name[i])
                return temp;

            temp = temp->next;
        }
    }
    else
    {
        char name[50];
        cout << "Enter Artist: ";
        cin.ignore();
        cin.getline(name, 50);

        while (temp != NULL)
        {
            int i = 0;
            while (temp->artist[i] == name[i] && name[i] != '\0')
                i++;

            if (temp->artist[i] == name[i])
                return temp;

            temp = temp->next;
        }
    }

    return NULL;
}

void editSong()
{
    Song *s = findSong();

    if (s == NULL)
    {
        cout << "Song not found.\n";
        return;
    }

    cout << "Enter new Title: ";
    cin.getline(s->title, 50);

    cout << "Enter new Artist: ";
    cin.getline(s->artist, 50);

    cout << "Enter new Duration: ";
    cin >> s->duration;

    cout << "Song updated.\n";
}

void showPlaylist()
{
    Song *temp = head;
    int count = 0;
    int total = 0;

    if (head == NULL)
    {
        cout << "Playlist empty.\n";
        return;
    }

    while (temp != NULL)
    {
        cout << "\nID: " << temp->id;
        cout << "\nTitle: " << temp->title;
        cout << "\nArtist: " << temp->artist;
        cout << "\nDuration: " << temp->duration << " sec\n";

        count++;
        total += temp->duration;
        temp = temp->next;
    }

    cout << "\nTotal Songs: " << count;
    cout << "\nTotal Duration: " << total << " seconds\n";
}

void playNext()
{
    if (current == NULL)
    {
        cout << "No song playing.\n";
        return;
    }

    if (current->next == NULL)
    {
        cout << "Last song reached.\n";
        return;
    }

    current = current->next;

    cout << "Now Playing: ";
    cout << current->title << " - " << current->artist << endl;
}

void playPrevious()
{
    if (current == NULL)
    {
        cout << "No song playing.\n";
        return;
    }

    if (current->prev == NULL)
    {
        cout << "First song reached.\n";
        return;
    }

    current = current->prev;

    cout << "Now Playing: ";
    cout << current->title << " - " << current->artist << endl;
}

int main()
{
    int ch;

    do
    {
        cout << "\n--- Music Playlist ---\n";
        cout << "1. Add Song\n";
        cout << "2. Search Song\n";
        cout << "3. Modify Song\n";
        cout << "4. Display Playlist\n";
        cout << "5. Play Next\n";
        cout << "6. Play Previous\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        if (ch == 1)
            addSong();
        else if (ch == 2)
        {
            if (findSong() != NULL)
                cout << "Song found.\n";
            else
                cout << "Song not found.\n";
        }
        else if (ch == 3)
            editSong();
        else if (ch == 4)
            showPlaylist();
        else if (ch == 5)
            playNext();
        else if (ch == 6)
            playPrevious();
        else if (ch == 7)
            cout << "Exit.\n";
        else
            cout << "Wrong choice.\n";

    } while (ch != 7);

    return 0;
}
